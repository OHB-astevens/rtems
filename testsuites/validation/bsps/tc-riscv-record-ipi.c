/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup BspRiscvValRecordIpi
 */

/*
 * Copyright (C) 2026 embedded brains GmbH & Co. KG
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <rtems.h>
#include <bsp/irq.h>
#include <rtems/record.h>
#include <rtems/score/percpu.h>
#include <rtems/score/smpimpl.h>

#include <rtems/test.h>

/**
 * @defgroup BspRiscvValRecordIpi spec:/bsp/riscv/val/record-ipi
 *
 * @ingroup TestsuitesValidationRecordSmp0
 *
 * @brief Tests the interrupt items of the event recording for an
 *   inter-processor interrupt.
 *
 * This test case performs the following actions:
 *
 * - Clear the items of all processors. Perform an action on the second
 *   processor through an inter-processor interrupt. The action produces an
 *   item. Perform a second action on the second processor, which ends after
 *   the interrupt of the first action returned. Fetch the items of the second
 *   processor.
 *
 *   - Check that the system produced an interrupt entry item and an interrupt
 *     exit item with the software interrupt vector number after the item of
 *     the action.
 *
 * @{
 */

/**
 * @brief Test context for spec:/bsp/riscv/val/record-ipi test case.
 */
typedef struct {
  /**
   * @brief This member contains the record fetch control.
   */
  rtems_record_fetch_control fetch;

  /**
   * @brief This member provides the storage of the record fetch control.
   */
  rtems_record_item fetch_storage[ 64 ];

  /**
   * @brief This member contains the items fetched from the target processor.
   */
  rtems_record_item items[ 256 ];

  /**
   * @brief This member contains the count of fetched items.
   */
  size_t item_count;

  /**
   * @brief This member contains the count of lost items.
   */
  rtems_record_data overflow;
} BspRiscvValRecordIpi_Context;

static BspRiscvValRecordIpi_Context BspRiscvValRecordIpi_Instance;

typedef BspRiscvValRecordIpi_Context Context;

#define TARGET 1

static void ClearRecords( void )
{
  uint32_t cpu_index;

  for (
    cpu_index = 0; cpu_index < rtems_scheduler_get_processor_maximum();
    ++cpu_index
  ) {
    Record_Control *control;

    control = _Per_CPU_Get_by_index( cpu_index )->record;
    control->tail = _Record_Head( control );
  }
}

static void CollectProcessorRecords( Context *ctx, uint32_t cpu_index )
{
  rtems_record_fetch_status status;
  bool                      keep;

  ctx->item_count = 0;
  ctx->overflow = 0;
  keep = false;
  rtems_record_fetch_initialize(
    &ctx->fetch,
    ctx->fetch_storage,
    RTEMS_ARRAY_SIZE( ctx->fetch_storage )
  );

  do {
    size_t i;

    status = rtems_record_fetch( &ctx->fetch );

    for ( i = 0; i < ctx->fetch.fetched_count; ++i ) {
      const rtems_record_item *item;
      uint32_t                 event;

      item = &ctx->fetch.fetched_items[ i ];
      event = RTEMS_RECORD_GET_EVENT( item->event );

      if ( event == RTEMS_RECORD_PROCESSOR ) {
        keep = ( item->data == cpu_index );
        continue;
      }

      if ( event == RTEMS_RECORD_PER_CPU_OVERFLOW ) {
        ctx->overflow += item->data;
        continue;
      }

      if ( keep && ctx->item_count < RTEMS_ARRAY_SIZE( ctx->items ) ) {
        ctx->items[ ctx->item_count ] = *item;
        ++ctx->item_count;
      }
    }
  } while ( status == RTEMS_RECORD_FETCH_CONTINUE );
}

/*
 * Keep only the items of the action and the interrupt items of the software
 * interrupt vector.
 */
static void KeepTestItems( Context *ctx )
{
  size_t i;
  size_t n;

  n = 0;

  for ( i = 0; i < ctx->item_count; ++i ) {
    const rtems_record_item *item;
    uint32_t                 event;

    item = &ctx->items[ i ];
    event = RTEMS_RECORD_GET_EVENT( item->event );

    if (
      ( ( event == RTEMS_RECORD_INTERRUPT_ENTRY ||
          event == RTEMS_RECORD_INTERRUPT_EXIT ) &&
        item->data == RISCV_INTERRUPT_VECTOR_SOFTWARE ) ||
      event == RTEMS_RECORD_USER( 1 )
    ) {
      ctx->items[ n ] = *item;
      ++n;
    }
  }

  ctx->item_count = n;
}

static size_t FindItem(
  const Context     *ctx,
  rtems_record_event event,
  rtems_record_data  data
)
{
  size_t i;

  for ( i = 0; i < ctx->item_count; ++i ) {
    const rtems_record_item *item;

    item = &ctx->items[ i ];

    if (
      RTEMS_RECORD_GET_EVENT( item->event ) == event && item->data == data
    ) {
      return i;
    }
  }

  return SIZE_MAX;
}

static bool IsItem(
  const Context     *ctx,
  size_t             index,
  rtems_record_event event,
  rtems_record_data  data
)
{
  const rtems_record_item *item;

  if ( index >= ctx->item_count ) {
    return false;
  }

  item = &ctx->items[ index ];

  return RTEMS_RECORD_GET_EVENT( item->event ) == event && item->data == data;
}

static void Nop( void *arg )
{
  (void) arg;
}

static void Action( void *arg )
{
  (void) arg;
  rtems_record_produce(
    RTEMS_RECORD_USER( 1 ),
    rtems_scheduler_get_processor()
  );
}

static void BspRiscvValRecordIpi_Setup( void )
{
  T_assert_gt_u32( rtems_scheduler_get_processor_maximum(), TARGET );
}

static void BspRiscvValRecordIpi_Setup_Wrap( void *arg )
{
  (void) arg;
  BspRiscvValRecordIpi_Setup();
}

static T_fixture BspRiscvValRecordIpi_Fixture = {
  .setup = BspRiscvValRecordIpi_Setup_Wrap,
  .stop = NULL,
  .teardown = NULL,
  .scope = NULL,
  .initial_context = &BspRiscvValRecordIpi_Instance
};

/**
 * @brief Clear the items of all processors. Perform an action on the second
 *   processor through an inter-processor interrupt. The action produces an
 *   item. Perform a second action on the second processor, which ends after
 *   the interrupt of the first action returned. Fetch the items of the second
 *   processor.
 */
static void BspRiscvValRecordIpi_Action_0( BspRiscvValRecordIpi_Context *ctx )
{
  ClearRecords();
  _SMP_Unicast_action( TARGET, Action, NULL );

  /*
   * The first action runs before the software interrupt vector is
   * dispatched.  The processor carries out the second action in a later
   * interrupt, so the first interrupt produced its exit item.
   */
  _SMP_Unicast_action( TARGET, Nop, NULL );
  CollectProcessorRecords( ctx, TARGET );
  KeepTestItems( ctx );

  /*
   * Check that the system produced an interrupt entry item and an interrupt
   * exit item with the software interrupt vector number after the item of the
   * action.
   */
  size_t i;

  T_eq_ulong( ctx->overflow, 0 );
  i = FindItem( ctx, RTEMS_RECORD_USER( 1 ), TARGET );
  T_ne_sz( i, SIZE_MAX );
  T_true( IsItem(
    ctx,
    i + 1,
    RTEMS_RECORD_INTERRUPT_ENTRY,
    RISCV_INTERRUPT_VECTOR_SOFTWARE
  ) );
  T_true( IsItem(
    ctx,
    i + 2,
    RTEMS_RECORD_INTERRUPT_EXIT,
    RISCV_INTERRUPT_VECTOR_SOFTWARE
  ) );
}

/**
 * @fn void T_case_body_BspRiscvValRecordIpi( void )
 */
T_TEST_CASE_FIXTURE( BspRiscvValRecordIpi, &BspRiscvValRecordIpi_Fixture )
{
  BspRiscvValRecordIpi_Context *ctx;

  ctx = T_fixture_context();

  BspRiscvValRecordIpi_Action_0( ctx );
}

/** @} */
