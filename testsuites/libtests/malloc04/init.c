/* SPDX-License-Identifier: BSD-2-Clause */

/*
 *  COPYRIGHT (c) 1989-2011.
 *  On-Line Applications Research Corporation (OAR).
 *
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

#include <tmacros.h>
#include "test_support.h"
#include <rtems/libcsupport.h>
#include <rtems/malloc.h>
#include <rtems/sysinit.h>
#include <rtems/score/threaddispatch.h>
#include <errno.h>

const char rtems_test_name[] = "MALLOC 4";

/* configuration information */
/* At top of file to have access to configuration variables */

#define CONFIGURE_APPLICATION_NEEDS_SIMPLE_CONSOLE_DRIVER
#define CONFIGURE_APPLICATION_NEEDS_CLOCK_DRIVER

#define CONFIGURE_MAXIMUM_TASKS      1
#define CONFIGURE_INITIAL_EXTENSIONS RTEMS_TEST_INITIAL_EXTENSION

#define CONFIGURE_RTEMS_INIT_TASKS_TABLE

#define CONFIGURE_INIT
#include <rtems/confdefs.h>
/* end of configuration */

#ifndef CONFIGURE_MALLOC_BSP_SUPPORTS_SBRK
void *rtems_heap_null_extend( Heap_Control *heap, size_t alloc_size )
{
  return rtems_heap_extend_via_sbrk( heap, alloc_size );
}
#endif

/*
 * A slab of the red-black tree heap has at most 4 KiB and begins at a multiple
 * of its size.  A unit holds two slabs of this size.  The heap of a test case
 * begins with an area of one unit.
 */
#define UNIT 8192

static char Malloc_Heap[ 5 * UNIT ] RTEMS_ALIGNED( 4096 );

/*
 * Use volatile to prevent compiler optimizations due to the malloc() builtin.
 */
volatile int sbrk_count;

Heap_Control TempHeap;

size_t offset;

void *sbrk( ptrdiff_t incr )
{
  void *p = (void *) -1;

  rtems_test_assert( incr % (ptrdiff_t) UNIT == 0 );
  printf( "sbrk(%td * UNIT)\n", incr / (ptrdiff_t) UNIT );
  if ( sbrk_count == -1 ) {
    p = (void *) -2;
    sbrk_count = 0;
  } else if ( offset + incr <= sizeof( Malloc_Heap ) ) {
    p = &Malloc_Heap[ offset ];
    offset += incr;
  }

  ++sbrk_count;

  return p;
}

static char Early_extend_area[ 1024 ] CPU_STRUCTURE_ALIGNMENT;

static rtems_status_code early_extend_status;

static size_t early_extend_size_before;

static size_t early_extend_size_after;

/*
 * The BSPs lpc176x, lpc24xx and amd64 extend the C Program Heap in
 * bsp_start().  No thread exists at this point.
 */
static void early_extend( void )
{
  rtems_heap_statistics stats;

  (void) malloc_get_statistics( &stats );
  early_extend_size_before = stats.size;

  early_extend_status = rtems_heap_extend(
    Early_extend_area,
    sizeof( Early_extend_area )
  );

  (void) malloc_get_statistics( &stats );
  early_extend_size_after = stats.size;
}

RTEMS_SYSINIT_ITEM(
  early_extend,
  RTEMS_SYSINIT_BSP_START,
  RTEMS_SYSINIT_ORDER_LAST
);

rtems_task Init( rtems_task_argument argument )
{
  (void) argument;

  Heap_Control             *real_heap;
  const Memory_Information *mem;
  Memory_Area              *area;
  size_t                    i;
  rtems_status_code         sc;

  void *p;

  TEST_BEGIN();

  puts( "Heap extend before multitasking" );
  rtems_test_assert( early_extend_status == RTEMS_SUCCESSFUL );
  rtems_test_assert( early_extend_size_after > early_extend_size_before );

  puts( "Heap extend with thread dispatching disabled" );
  _Thread_Dispatch_disable();
  sc = rtems_heap_extend( Early_extend_area, sizeof( Early_extend_area ) );
  _Thread_Dispatch_enable( _Per_CPU_Get() );
  rtems_test_assert( sc == RTEMS_INCORRECT_STATE );

  mem = _Memory_Get();

  for ( i = 0; i < _Memory_Get_count( mem ); ++i ) {
    area = _Memory_Get_area( mem, i );
    _Memory_Initialize( area, NULL, NULL );
  }

  area = _Memory_Get_area( mem, 0 );

  /* Safe information on real heap */
  real_heap = malloc_get_heap_pointer();
  malloc_set_heap_pointer( &TempHeap );

  rtems_heap_set_sbrk_amount( 0 );

  puts( "No sbrk() amount" );

  sbrk_count = 0;
  offset = UNIT;
  _Memory_Initialize_by_size( area, &Malloc_Heap[ 0 ], offset );

  /* Some BSPs provide multiple memory areas.  Make them empty. */
  for ( i = 1; i < _Memory_Get_count( mem ); ++i ) {
    _Memory_Initialize_by_size( _Memory_Get_area( mem, i ), NULL, 0 );
  }

  _Malloc_Initialize();

  errno = 0;
  p = malloc( UNIT );
  rtems_test_assert( p == NULL );
  rtems_test_assert( errno == ENOMEM );
  rtems_test_assert( sbrk_count == 0 );

  rtems_heap_set_sbrk_amount( UNIT );

  puts( "Misaligned extend" );

  sbrk_count = 0;
  offset = UNIT;
  _Memory_Initialize_by_size( area, &Malloc_Heap[ 0 ], offset );
  _Malloc_Initialize();

  p = malloc( 1 );
  rtems_test_assert( p != NULL );
  rtems_test_assert( sbrk_count == 0 );

  p = malloc( UNIT + 1 );
  rtems_test_assert( p != NULL );
  rtems_test_assert( sbrk_count == 1 );

  puts( "Not enough sbrk() space" );

  sbrk_count = 0;
  offset = UNIT;
  _Memory_Initialize_by_size( area, &Malloc_Heap[ 0 ], offset );
  _Malloc_Initialize();

  errno = 0;
  p = malloc( sizeof( Malloc_Heap ) );
  rtems_test_assert( p == NULL );
  rtems_test_assert( errno == ENOMEM );
  rtems_test_assert( sbrk_count == 1 );

  puts( "Valid heap extend" );

  sbrk_count = 0;
  offset = UNIT;
  _Memory_Initialize_by_size( area, &Malloc_Heap[ 0 ], offset );
  _Malloc_Initialize();

  p = malloc( UNIT / 2 );
  rtems_test_assert( p != NULL );
  rtems_test_assert( sbrk_count == 0 );

  p = malloc( UNIT / 2 );
  rtems_test_assert( p != NULL );
  rtems_test_assert( sbrk_count == 1 );

  puts( "Invalid heap extend" );

  sbrk_count = -1;
  offset = UNIT;
  _Memory_Initialize_by_size( area, &Malloc_Heap[ 0 ], offset );
  _Malloc_Initialize();

  errno = 0;
  p = malloc( UNIT );
  rtems_test_assert( p == NULL );
  rtems_test_assert( errno == ENOMEM );
  rtems_test_assert( sbrk_count == 2 );

  /* Restore information on real heap */
  malloc_set_heap_pointer( real_heap );

  TEST_END();

  rtems_test_exit( 0 );
}

/* end of file */
