/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RtemsMallocValFatalNoArea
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

#include "tr-fatal-malloc-no-area.h"

#include <rtems/test.h>

/**
 * @defgroup RtemsMallocValFatalNoArea spec:/rtems/malloc/val/fatal-no-area
 *
 * @ingroup TestsuitesFatalMallocNoArea
 *
 * @brief Tests a fatal error.
 *
 * This test case performs the following actions:
 *
 * - The test action is carried out by consuming the free memory of each memory
 *   area before the C Program Heap is initialized.
 *
 *   - Check that the expected fatal source is present.
 *
 *   - Check that the expected fatal code is present.
 *
 * @{
 */

/**
 * @brief Test context for spec:/rtems/malloc/val/fatal-no-area test case.
 */
typedef struct {
  /**
   * @brief This member contains a copy of the corresponding
   *   RtemsMallocValFatalNoArea_Run() parameter.
   */
  rtems_fatal_source source;

  /**
   * @brief This member contains a copy of the corresponding
   *   RtemsMallocValFatalNoArea_Run() parameter.
   */
  rtems_fatal_code code;
} RtemsMallocValFatalNoArea_Context;

static RtemsMallocValFatalNoArea_Context RtemsMallocValFatalNoArea_Instance;

static T_fixture RtemsMallocValFatalNoArea_Fixture = {
  .setup = NULL,
  .stop = NULL,
  .teardown = NULL,
  .scope = NULL,
  .initial_context = &RtemsMallocValFatalNoArea_Instance
};

/**
 * @brief The test action is carried out by consuming the free memory of each
 *   memory area before the C Program Heap is initialized.
 */
static void RtemsMallocValFatalNoArea_Action_0(
  RtemsMallocValFatalNoArea_Context *ctx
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
}

void RtemsMallocValFatalNoArea_Run(
  rtems_fatal_source source,
  rtems_fatal_code   code
)
{
  RtemsMallocValFatalNoArea_Context *ctx;

  ctx = &RtemsMallocValFatalNoArea_Instance;
  ctx->source = source;
  ctx->code = code;

  ctx = T_case_begin(
    "RtemsMallocValFatalNoArea",
    &RtemsMallocValFatalNoArea_Fixture
  );

  T_plan( 2 );

  RtemsMallocValFatalNoArea_Action_0( ctx );

  T_case_end();
}

/** @} */
