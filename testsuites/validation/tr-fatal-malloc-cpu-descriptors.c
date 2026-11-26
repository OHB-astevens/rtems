/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup AcfgValFatalMallocCpuDescriptors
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
#include <rtems/malloc.h>
#include <rtems/score/rbheap.h>

#include "tr-fatal-malloc-cpu-descriptors.h"

#include <rtems/test.h>

/**
 * @defgroup AcfgValFatalMallocCpuDescriptors \
 *   spec:/acfg/val/fatal-malloc-cpu-descriptors
 *
 * @ingroup TestsuitesFatalMallocCpuDescriptors
 *
 * @brief Tests a fatal error.
 *
 * This test case performs the following actions:
 *
 * - The test action is carried out by configuring more descriptors of the
 *   processor blocks than the C Program Heap can store.
 *
 *   - Check that the expected fatal source is present.
 *
 *   - Check that the expected fatal code is present.
 *
 *   - Check that the C Program Heap has no processor blocks.
 *
 * @{
 */

/**
 * @brief Test context for spec:/acfg/val/fatal-malloc-cpu-descriptors test
 *   case.
 */
typedef struct {
  /**
   * @brief This member contains a copy of the corresponding
   *   AcfgValFatalMallocCpuDescriptors_Run() parameter.
   */
  rtems_fatal_source source;

  /**
   * @brief This member contains a copy of the corresponding
   *   AcfgValFatalMallocCpuDescriptors_Run() parameter.
   */
  rtems_fatal_code code;
} AcfgValFatalMallocCpuDescriptors_Context;

static AcfgValFatalMallocCpuDescriptors_Context
  AcfgValFatalMallocCpuDescriptors_Instance;

static T_fixture AcfgValFatalMallocCpuDescriptors_Fixture = {
  .setup = NULL,
  .stop = NULL,
  .teardown = NULL,
  .scope = NULL,
  .initial_context = &AcfgValFatalMallocCpuDescriptors_Instance
};

/**
 * @brief The test action is carried out by configuring more descriptors of the
 *   processor blocks than the C Program Heap can store.
 */
static void AcfgValFatalMallocCpuDescriptors_Action_0(
  AcfgValFatalMallocCpuDescriptors_Context *ctx
)
{
  /* Nothing to do */

  /*
   * Check that the expected fatal source is present.
   */
  T_step_eq_int( 0, ctx->source, INTERNAL_ERROR_CORE );

  /*
   * Check that the expected fatal code is present.
   */
  T_step_eq_ulong( 1, ctx->code, INTERNAL_ERROR_NO_MEMORY_FOR_HEAP );

  /*
   * Check that the C Program Heap has no processor blocks.
   */
  T_step_null( 2, _Malloc_Heap.processors );
}

void AcfgValFatalMallocCpuDescriptors_Run(
  rtems_fatal_source source,
  rtems_fatal_code   code
)
{
  AcfgValFatalMallocCpuDescriptors_Context *ctx;

  ctx = &AcfgValFatalMallocCpuDescriptors_Instance;
  ctx->source = source;
  ctx->code = code;

  ctx = T_case_begin(
    "AcfgValFatalMallocCpuDescriptors",
    &AcfgValFatalMallocCpuDescriptors_Fixture
  );

  T_plan( 3 );

  AcfgValFatalMallocCpuDescriptors_Action_0( ctx );

  T_case_end();
}

/** @} */
