/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup DevIrqReqInterruptHandlerDispatchUnchecked
 */

/*
 * Copyright (C) 2021, 2026 embedded brains GmbH & Co. KG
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

#include <setjmp.h>
#include <bsp/irq-generic.h>

#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup DevIrqReqInterruptHandlerDispatchUnchecked \
 *   spec:/dev/irq/req/interrupt-handler-dispatch-unchecked
 *
 * @ingroup TestsuitesValidationIntr
 *
 * @brief Tests the action requirement of
 *   bsp_interrupt_handler_dispatch_unchecked().
 *
 * The test sets the pointer to the first interrupt entry in the dispatch table
 * slot of the interrupt vector before it raises the interrupt. In SMP
 * configurations, the wrapper of the spurious interrupt handler sets the slot
 * to the value of the second load before the handler loads it again.
 *
 * @{
 */

typedef enum {
  DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirst_Null,
  DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirst_Entry,
  DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirst_NA
} DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirst;

typedef enum {
  DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirstAgain_Null,
  DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirstAgain_Entry,
  DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirstAgain_NA
} DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirstAgain;

typedef enum {
  DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result_FatalError,
  DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result_Dispatch,
  DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result_NA
} DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result;

typedef enum {
  DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalSource_SpuriousInterrupt,
  DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalSource_NA
} DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalSource;

typedef enum {
  DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalCode_Vector,
  DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalCode_NA
} DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalCode;

typedef struct {
  uint8_t Skip : 1;
  uint8_t Pre_LoadFirst_NA : 1;
  uint8_t Pre_LoadFirstAgain_NA : 1;
  uint8_t Post_Result : 2;
  uint8_t Post_FatalSource : 1;
  uint8_t Post_FatalCode : 1;
} DevIrqReqInterruptHandlerDispatchUnchecked_Entry;

/**
 * @brief Test context for
 *   spec:/dev/irq/req/interrupt-handler-dispatch-unchecked test case.
 */
typedef struct {
  /**
   * @brief This member references the interrupt entry to restore during test
   *   case teardown.
   */
  rtems_interrupt_entry *entry_to_restore;

  /**
   * @brief This member provides a jump buffer to return from the fatal error.
   */
  jmp_buf before_call;

  /**
   * @brief This member provides an interrupt entry to be dispatched.
   */
  rtems_interrupt_entry entry;

  /**
   * @brief This member is true, then an interrupt occurred.
   */
  volatile bool interrupt_occurred;

  /**
   * @brief This member provides an entry dispatch counter.
   */
  uint32_t entry_counter;

  /**
   * @brief This member provides a fatal error counter.
   */
  uint32_t fatal_counter;

  /**
   * @brief This member contains the fatal source.
   */
  rtems_fatal_source fatal_source;

  /**
   * @brief This member contains a fatal code.
   */
  rtems_fatal_code fatal_code;

  /**
   * @brief This member contains the vector number of a testable interrupt.
   */
  rtems_vector_number test_vector;

  /**
   * @brief This member references the pointer to the first entry of the
   *   interrupt vector.
   */
  rtems_interrupt_entry **first;

  /**
   * @brief This member references an interrupt entry for the first entry of
   *   the interrupt vector or is NULL.
   */
  rtems_interrupt_entry *first_again;

  struct {
    /**
     * @brief This member defines the pre-condition indices for the next
     *   action.
     */
    size_t pci[ 2 ];

    /**
     * @brief This member defines the pre-condition states for the next action.
     */
    size_t pcs[ 2 ];

    /**
     * @brief If this member is true, then the test action loop is executed.
     */
    bool in_action_loop;

    /**
     * @brief This member contains the next transition map index.
     */
    size_t index;

    /**
     * @brief This member contains the current transition map entry.
     */
    DevIrqReqInterruptHandlerDispatchUnchecked_Entry entry;

    /**
     * @brief If this member is true, then the current transition variant
     *   should be skipped.
     */
    bool skip;
  } Map;
} DevIrqReqInterruptHandlerDispatchUnchecked_Context;

static DevIrqReqInterruptHandlerDispatchUnchecked_Context
  DevIrqReqInterruptHandlerDispatchUnchecked_Instance;

static const char *const
  DevIrqReqInterruptHandlerDispatchUnchecked_PreDesc_LoadFirst[] =
    { "Null", "Entry", "NA" };

static const char *const
  DevIrqReqInterruptHandlerDispatchUnchecked_PreDesc_LoadFirstAgain[] =
    { "Null", "Entry", "NA" };

static const char *const *const
  DevIrqReqInterruptHandlerDispatchUnchecked_PreDesc[] = {
    DevIrqReqInterruptHandlerDispatchUnchecked_PreDesc_LoadFirst,
    DevIrqReqInterruptHandlerDispatchUnchecked_PreDesc_LoadFirstAgain,
    NULL
};

typedef DevIrqReqInterruptHandlerDispatchUnchecked_Context Context;

static bool test_case_active;

static void Disable( const Context *ctx )
{
  (void) rtems_interrupt_vector_disable( ctx->test_vector );
}

static void ProcessInterrupt( Context *ctx )
{
  ctx->interrupt_occurred = true;
  CallWithinISRClear();
  Disable( ctx );
}

static void EntryRoutine( void *arg )
{
  Context *ctx;

  ctx = arg;
  ++ctx->entry_counter;
  ProcessInterrupt( ctx );
}

static void Fatal(
  rtems_fatal_source source,
  rtems_fatal_code   code,
  void              *arg
)
{
  Context *ctx;

  ctx = arg;
  ctx->fatal_source = source;
  ctx->fatal_code = code;
  ++ctx->fatal_counter;
  longjmp( ctx->before_call, 1 );
}

void __real_bsp_interrupt_handler_default( rtems_vector_number vector );

static void DefaultHandler( void *arg, rtems_vector_number vector )
{
  Context              *ctx;
  rtems_interrupt_level level;

  ctx = arg;
  ProcessInterrupt( ctx );
  rtems_interrupt_local_disable( level );
  rtems_interrupt_local_enable( level );

  if ( setjmp( ctx->before_call ) == 0 ) {
    __real_bsp_interrupt_handler_default( vector );
  } else {
    /*
     * _Terminate() disabled interrupts before it called the fatal
     * handler.  On ARMv7-M, the exception return does not restore
     * BASEPRI.
     */
    rtems_interrupt_local_enable( level );
  }
}

#if defined( RTEMS_SMP )
void __real_bsp_interrupt_spurious( rtems_vector_number vector );

void __wrap_bsp_interrupt_spurious( rtems_vector_number vector );

void __wrap_bsp_interrupt_spurious( rtems_vector_number vector )
{
  if ( test_case_active ) {
    Context *ctx;

    ctx = T_fixture_context();
    *ctx->first = ctx->first_again;
  }

  __real_bsp_interrupt_spurious( vector );
}
#endif

static void DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirst_Prepare(
  DevIrqReqInterruptHandlerDispatchUnchecked_Context      *ctx,
  DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirst state
)
{
  switch ( state ) {
    case DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirst_Null: {
      /*
       * While the first loaded value of the pointer to the first interrupt
       * entry of the interrupt vector specified by the `vector` parameter is
       * equal to NULL.
       */
      *ctx->first = NULL;
      break;
    }

    case DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirst_Entry: {
      /*
       * While the first loaded value of the pointer to the first interrupt
       * entry of the interrupt vector specified by the `vector` parameter
       * references an object of type rtems_interrupt_entry.
       */
      *ctx->first = &ctx->entry;
      break;
    }

    case DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirst_NA:
      break;
  }
}

static void
DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirstAgain_Prepare(
  DevIrqReqInterruptHandlerDispatchUnchecked_Context           *ctx,
  DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirstAgain state
)
{
  switch ( state ) {
    case DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirstAgain_Null: {
      /*
       * While the second loaded value of the pointer to the first interrupt
       * entry of the interrupt vector specified by the `vector` parameter is
       * equal to NULL.
       */
      ctx->first_again = NULL;
      break;
    }

    case DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirstAgain_Entry: {
      /*
       * While the second loaded value of the pointer to the first interrupt
       * entry of the interrupt vector specified by the `vector` parameter
       * references an object of type rtems_interrupt_entry.
       */
      ctx->first_again = &ctx->entry;
      break;
    }

    case DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirstAgain_NA:
      break;
  }
}

static void DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result_Check(
  DevIrqReqInterruptHandlerDispatchUnchecked_Context    *ctx,
  DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result state
)
{
  switch ( state ) {
    case DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result_FatalError: {
      /*
       * The system shall terminate with a fatal error.
       */
      T_eq_u32( ctx->entry_counter, 0 );
      T_eq_u32( ctx->fatal_counter, 1 );
      break;
    }

    case DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result_Dispatch: {
      /*
       * The interrupt entries installed at the interrupt vector specified by
       * the `vector` parameter shall be dispatched.
       */
      T_eq_u32( ctx->entry_counter, 1 );
      T_eq_u32( ctx->fatal_counter, 0 );
      break;
    }

    case DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result_NA:
      break;
  }
}

static void DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalSource_Check(
  DevIrqReqInterruptHandlerDispatchUnchecked_Context         *ctx,
  DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalSource state
)
{
  switch ( state ) {
    case DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalSource_SpuriousInterrupt: {
      /*
       * The fatal source shall be equal to
       * RTEMS_FATAL_SOURCE_SPURIOUS_INTERRUPT.
       */
      T_eq_int( ctx->fatal_source, RTEMS_FATAL_SOURCE_SPURIOUS_INTERRUPT );
      break;
    }

    case DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalSource_NA:
      break;
  }
}

static void DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalCode_Check(
  DevIrqReqInterruptHandlerDispatchUnchecked_Context       *ctx,
  DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalCode state
)
{
  switch ( state ) {
    case DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalCode_Vector: {
      /*
       * The fatal code shall be equal to the `vector` parameter.
       */
      T_eq_ulong( ctx->fatal_code, ctx->test_vector );
      break;
    }

    case DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalCode_NA:
      break;
  }
}

static void DevIrqReqInterruptHandlerDispatchUnchecked_Setup(
  DevIrqReqInterruptHandlerDispatchUnchecked_Context *ctx
)
{
  ctx->first = NULL;
  ctx->test_vector = CallWithinISRGetVector();
  T_assert_lt_u32( ctx->test_vector, BSP_INTERRUPT_VECTOR_COUNT );
  ctx->first = &bsp_interrupt_dispatch_table[ bsp_interrupt_dispatch_index(
    ctx->test_vector
  ) ];
  ctx->entry_to_restore = *ctx->first;

  rtems_interrupt_entry_initialize( &ctx->entry, EntryRoutine, ctx, "Info" );
  test_case_active = true;
  SetDefaultInterruptHandler( DefaultHandler, ctx );
  SetFatalHandler( Fatal, ctx );
}

static void DevIrqReqInterruptHandlerDispatchUnchecked_Setup_Wrap( void *arg )
{
  DevIrqReqInterruptHandlerDispatchUnchecked_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  DevIrqReqInterruptHandlerDispatchUnchecked_Setup( ctx );
}

static void DevIrqReqInterruptHandlerDispatchUnchecked_Teardown(
  DevIrqReqInterruptHandlerDispatchUnchecked_Context *ctx
)
{
  SetFatalHandler( NULL, NULL );
  SetDefaultInterruptHandler( NULL, NULL );
  test_case_active = false;

  if ( ctx->first != NULL ) {
    *ctx->first = ctx->entry_to_restore;
  }
}

static void DevIrqReqInterruptHandlerDispatchUnchecked_Teardown_Wrap(
  void *arg
)
{
  DevIrqReqInterruptHandlerDispatchUnchecked_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  DevIrqReqInterruptHandlerDispatchUnchecked_Teardown( ctx );
}

static void DevIrqReqInterruptHandlerDispatchUnchecked_Action(
  DevIrqReqInterruptHandlerDispatchUnchecked_Context *ctx
)
{
  ctx->interrupt_occurred = false;
  ctx->entry_counter = 0;
  ctx->fatal_counter = 0;
  ctx->fatal_source = RTEMS_FATAL_SOURCE_LAST;
  ctx->fatal_code = UINT32_MAX;

  (void) rtems_interrupt_vector_enable( ctx->test_vector );

  CallWithinISRRaise();

  while ( !ctx->interrupt_occurred ) {
    /* Wait */
  }

  Disable( ctx );
}

/* clang-format off */

static const DevIrqReqInterruptHandlerDispatchUnchecked_Entry
DevIrqReqInterruptHandlerDispatchUnchecked_Entries[] = {
#if defined(RTEMS_SMP)
  { 0, 0, 0, DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result_FatalError,
    DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalSource_SpuriousInterrupt,
    DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalCode_Vector },
#else
  { 0, 0, 1, DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result_FatalError,
    DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalSource_SpuriousInterrupt,
    DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalCode_Vector },
#endif
#if defined(RTEMS_SMP)
  { 0, 0, 0, DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result_Dispatch,
    DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalSource_NA,
    DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalCode_NA },
#else
  { 0, 0, 1, DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result_FatalError,
    DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalSource_SpuriousInterrupt,
    DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalCode_Vector },
#endif
  { 0, 0, 1, DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result_Dispatch,
    DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalSource_NA,
    DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalCode_NA },
  { 1, 0, 0, DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result_NA,
    DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalSource_NA,
    DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalCode_NA }
};

static const uint8_t
DevIrqReqInterruptHandlerDispatchUnchecked_Map[] = {
  0, 1, 2, 3
};

/* clang-format on */

static size_t DevIrqReqInterruptHandlerDispatchUnchecked_Scope(
  void  *arg,
  char  *buf,
  size_t n
)
{
  DevIrqReqInterruptHandlerDispatchUnchecked_Context *ctx;

  ctx = arg;

  if ( ctx->Map.in_action_loop ) {
    return T_get_scope(
      DevIrqReqInterruptHandlerDispatchUnchecked_PreDesc,
      buf,
      n,
      ctx->Map.pcs
    );
  }

  return 0;
}

static T_fixture DevIrqReqInterruptHandlerDispatchUnchecked_Fixture = {
  .setup = DevIrqReqInterruptHandlerDispatchUnchecked_Setup_Wrap,
  .stop = NULL,
  .teardown = DevIrqReqInterruptHandlerDispatchUnchecked_Teardown_Wrap,
  .scope = DevIrqReqInterruptHandlerDispatchUnchecked_Scope,
  .initial_context = &DevIrqReqInterruptHandlerDispatchUnchecked_Instance
};

static inline DevIrqReqInterruptHandlerDispatchUnchecked_Entry
DevIrqReqInterruptHandlerDispatchUnchecked_PopEntry(
  DevIrqReqInterruptHandlerDispatchUnchecked_Context *ctx
)
{
  size_t index;

  index = ctx->Map.index;
  ctx->Map.index = index + 1;
  return DevIrqReqInterruptHandlerDispatchUnchecked_Entries
    [ DevIrqReqInterruptHandlerDispatchUnchecked_Map[ index ] ];
}

static void DevIrqReqInterruptHandlerDispatchUnchecked_SetPreConditionStates(
  DevIrqReqInterruptHandlerDispatchUnchecked_Context *ctx
)
{
  ctx->Map.pcs[ 0 ] = ctx->Map.pci[ 0 ];

  if ( ctx->Map.entry.Pre_LoadFirstAgain_NA ) {
    ctx->Map.pcs[ 1 ] =
      DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirstAgain_NA;
  } else {
    ctx->Map.pcs[ 1 ] = ctx->Map.pci[ 1 ];
  }
}

static void DevIrqReqInterruptHandlerDispatchUnchecked_TestVariant(
  DevIrqReqInterruptHandlerDispatchUnchecked_Context *ctx
)
{
  DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirst_Prepare(
    ctx,
    ctx->Map.pcs[ 0 ]
  );
  DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirstAgain_Prepare(
    ctx,
    ctx->Map.pcs[ 1 ]
  );
  DevIrqReqInterruptHandlerDispatchUnchecked_Action( ctx );
  DevIrqReqInterruptHandlerDispatchUnchecked_Post_Result_Check(
    ctx,
    ctx->Map.entry.Post_Result
  );
  DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalSource_Check(
    ctx,
    ctx->Map.entry.Post_FatalSource
  );
  DevIrqReqInterruptHandlerDispatchUnchecked_Post_FatalCode_Check(
    ctx,
    ctx->Map.entry.Post_FatalCode
  );
}

/**
 * @fn void T_case_body_DevIrqReqInterruptHandlerDispatchUnchecked( void )
 */
T_TEST_CASE_FIXTURE(
  DevIrqReqInterruptHandlerDispatchUnchecked,
  &DevIrqReqInterruptHandlerDispatchUnchecked_Fixture
)
{
  DevIrqReqInterruptHandlerDispatchUnchecked_Context *ctx;

  ctx = T_fixture_context();
  ctx->Map.in_action_loop = true;
  ctx->Map.index = 0;

  for (
    ctx->Map.pci[ 0 ] =
      DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirst_Null;
    ctx->Map.pci[ 0 ] <
    DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirst_NA;
    ++ctx->Map.pci[ 0 ]
  ) {
    for (
      ctx->Map.pci[ 1 ] =
        DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirstAgain_Null;
      ctx->Map.pci[ 1 ] <
      DevIrqReqInterruptHandlerDispatchUnchecked_Pre_LoadFirstAgain_NA;
      ++ctx->Map.pci[ 1 ]
    ) {
      ctx->Map.entry = DevIrqReqInterruptHandlerDispatchUnchecked_PopEntry(
        ctx
      );

      if ( ctx->Map.entry.Skip ) {
        continue;
      }

      DevIrqReqInterruptHandlerDispatchUnchecked_SetPreConditionStates( ctx );
      DevIrqReqInterruptHandlerDispatchUnchecked_TestVariant( ctx );
    }
  }
}

/** @} */
