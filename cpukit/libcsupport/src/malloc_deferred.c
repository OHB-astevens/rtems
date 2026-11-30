/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup libcsupport
 *
 * @brief This source file contains the implementation of
 *   rtems_heap_allocate_aligned_with_boundary() and rtems_malloc().
 */

/*
 *  Process free requests deferred because they were from ISR
 *  or other critical section.
 *
 *  COPYRIGHT (c) 1989-2007.
 *  On-Line Applications Research Corporation (OAR).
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

#ifdef RTEMS_NEWLIB
#include <stdlib.h>
#include <string.h>

#include "malloc_p.h"

static void *_Malloc_Dirty( void *p, size_t size )
{
  if ( rtems_malloc_dirty_helper != NULL ) {
    ( *rtems_malloc_dirty_helper )( p, size );
  }

  return p;
}

static void *_Malloc_Allocate(
  size_t    size,
  uintptr_t alignment,
  uintptr_t boundary,
  bool      bound
)
{
  RBHeap_Control *heap;
  void           *p;
  size_t          heap_size;

  heap = &_Malloc_Heap;
  heap_size = size;

#if defined( RTEMS_SMP )
  if ( bound && alignment == 0 && boundary == 0 ) {
    p = _RBHeap_Allocate_from_processor( heap, size );

    if ( p != NULL ) {
      return _Malloc_Dirty( p, size );
    }

    heap_size = _RBHeap_Round_for_processor( heap, size );
  }
#else
  (void) bound;
#endif

  p = _RBHeap_Allocate_aligned_with_boundary(
    heap,
    heap_size,
    alignment,
    boundary
  );

  if ( p != NULL ) {
    return _Malloc_Dirty( p, size );
  }

  if ( alignment != 0 || boundary != 0 ) {
    return NULL;
  }

  p = ( *rtems_malloc_extend_handler )( heap, size );

  if ( p == NULL ) {
    return NULL;
  }

  return _Malloc_Dirty( p, size );
}

void *rtems_heap_allocate_aligned_with_boundary(
  size_t    size,
  uintptr_t alignment,
  uintptr_t boundary
)
{
  return _Malloc_Allocate( size, alignment, boundary, true );
}

void *_Malloc_Allocate_unbound( size_t size )
{
  if ( size == 0 ) {
    return NULL;
  }

  return _Malloc_Allocate( size, 0, 0, false );
}

void *rtems_malloc( size_t size )
{
  if ( size == 0 ) {
    return NULL;
  }

  return rtems_heap_allocate_aligned_with_boundary( size, 0, 0 );
}
#endif
