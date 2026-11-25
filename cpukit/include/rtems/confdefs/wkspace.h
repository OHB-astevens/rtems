/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSImplApplConfig
 *
 * @brief This header file evaluates configuration options related to the RTEMS
 *   Workspace configuration.
 */

/*
 * Copyright (C) 2020, 2026 embedded brains GmbH & Co. KG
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

#ifndef _RTEMS_CONFDEFS_WKSPACE_H
#define _RTEMS_CONFDEFS_WKSPACE_H

#ifndef __CONFIGURATION_TEMPLATE_h
#error "Do not include this file directly, use <rtems/confdefs.h> instead"
#endif

#ifdef CONFIGURE_INIT

#include <rtems/confdefs/bdbuf.h>
#include <rtems/confdefs/extensions.h>
#include <rtems/confdefs/inittask.h>
#include <rtems/confdefs/initthread.h>
#include <rtems/confdefs/objectsposix.h>
#include <rtems/confdefs/percpu.h>
#include <rtems/confdefs/threads.h>
#include <rtems/confdefs/wkspacesupport.h>
#include <rtems/score/coremsg.h>
#include <rtems/score/apimutex.h>
#include <rtems/score/assert.h>
#include <rtems/score/context.h>
#include <rtems/score/heapfirstfitimpl.h>
#include <rtems/score/heapimpl.h>
#include <rtems/score/memory.h>
#include <rtems/score/stack.h>
#include <rtems/score/sysstate.h>
#include <rtems/score/wkspace.h>
#include <rtems/score/wkspacedata.h>
#include <rtems/malloc.h>
#include <rtems/sysinit.h>

#include <stdlib.h>

#if CPU_STACK_ALIGNMENT > CPU_HEAP_ALIGNMENT
  #define _CONFIGURE_TASK_STACK_ALLOC_SIZE( _stack_size ) \
  ( RTEMS_ALIGN_UP(                                       \
      ( _stack_size ) + CONTEXT_FP_SIZE,                  \
      CPU_STACK_ALIGNMENT                                 \
    ) +                                                   \
    CPU_STACK_ALIGNMENT - CPU_HEAP_ALIGNMENT )
#else
  #define _CONFIGURE_TASK_STACK_ALLOC_SIZE( _stack_size ) \
  RTEMS_ALIGN_UP( ( _stack_size ) + CONTEXT_FP_SIZE, CPU_STACK_ALIGNMENT )
#endif

#ifdef CONFIGURE_TASK_STACK_FROM_ALLOCATOR
  #define _Configure_From_stackspace( _stack_size ) \
  CONFIGURE_TASK_STACK_FROM_ALLOCATOR(              \
    _CONFIGURE_TASK_STACK_ALLOC_SIZE( _stack_size ) \
  )
#else
  #define _Configure_From_stackspace( _stack_size ) \
  _Configure_From_workspace( _CONFIGURE_TASK_STACK_ALLOC_SIZE( _stack_size ) )
#endif

#ifndef CONFIGURE_EXTRA_TASK_STACKS
  #define CONFIGURE_EXTRA_TASK_STACKS 0
#endif

#ifndef CONFIGURE_EXECUTIVE_RAM_SIZE

#define CONFIGURE_MESSAGE_BUFFERS_FOR_QUEUE( _messages, _size )           \
  _Configure_From_workspace(                                              \
    ( _messages ) * ( _Configure_Align_up( _size, sizeof( uintptr_t ) ) + \
                      sizeof( CORE_message_queue_Buffer ) )               \
  )

#ifndef CONFIGURE_MESSAGE_BUFFER_MEMORY
  #define CONFIGURE_MESSAGE_BUFFER_MEMORY 0
#endif

#ifndef CONFIGURE_MEMORY_OVERHEAD
  #define CONFIGURE_MEMORY_OVERHEAD 0
#endif

#if CONFIGURE_WORKSPACE_ALLOCATOR == RTEMS_WORKSPACE_ALLOCATOR_RED_BLACK_TREE
/*
 * The last allocation may need a slab of descriptors for the free block which
 * it leaves.
 */
#define _CONFIGURE_HEAP_HANDLER_OVERHEAD RBHEAP_SLAB_SIZE
#else
/*
 * We must be able to split the free block used for the second last allocation
 * into two parts so that we have a free block for the last allocation.  See
 * _Heap_Block_split().
 */
#define _CONFIGURE_HEAP_HANDLER_OVERHEAD \
  _Configure_Align_up( HEAP_BLOCK_HEADER_SIZE, CPU_HEAP_ALIGNMENT )
#endif

#define CONFIGURE_EXECUTIVE_RAM_SIZE                                        \
  ( _CONFIGURE_MEMORY_FOR_POSIX_OBJECTS + CONFIGURE_MESSAGE_BUFFER_MEMORY + \
    1024 * CONFIGURE_MEMORY_OVERHEAD + _CONFIGURE_HEAP_HANDLER_OVERHEAD )

#if defined( CONFIGURE_IDLE_TASK_STORAGE_SIZE ) || \
  defined( CONFIGURE_TASK_STACK_ALLOCATOR_FOR_IDLE )
  #define _CONFIGURE_IDLE_TASK_STACKS 0
#else
  #define _CONFIGURE_IDLE_TASK_STACKS \
  ( _CONFIGURE_MAXIMUM_PROCESSORS *   \
    _Configure_From_stackspace( CONFIGURE_IDLE_TASK_STACK_SIZE ) )
#endif

#define _CONFIGURE_STACK_SPACE_SIZE                                         \
  ( _CONFIGURE_INIT_TASK_STACK_EXTRA + _CONFIGURE_IDLE_TASK_STACKS +        \
    _CONFIGURE_POSIX_INIT_THREAD_STACK_EXTRA +                              \
    _CONFIGURE_LIBBLOCK_TASKS_STACK_EXTRA + CONFIGURE_EXTRA_TASK_STACKS +   \
    rtems_resource_maximum_per_allocation(                                  \
      _CONFIGURE_TASKS - CONFIGURE_MINIMUM_TASKS_WITH_USER_PROVIDED_STORAGE \
    ) *                                                                     \
      _Configure_From_stackspace( CONFIGURE_MINIMUM_TASK_STACK_SIZE ) +     \
    rtems_resource_maximum_per_allocation(                                  \
      CONFIGURE_MAXIMUM_POSIX_THREADS                                       \
    ) *                                                                     \
      _Configure_From_stackspace(                                           \
        CONFIGURE_MINIMUM_POSIX_THREAD_STACK_SIZE                           \
      ) +                                                                   \
    _CONFIGURE_HEAP_HANDLER_OVERHEAD )

#if CONFIGURE_WORKSPACE_ALLOCATOR == RTEMS_WORKSPACE_ALLOCATOR_RED_BLACK_TREE
/*
 * The executive RAM size and the stack space size each include the handler
 * overhead.  The workspace holds both in one red-black tree heap, so it needs
 * the overhead once.
 */
#define _CONFIGURE_WORKSPACE_HANDLER_OVERHEAD _CONFIGURE_HEAP_HANDLER_OVERHEAD
#else
#define _CONFIGURE_WORKSPACE_HANDLER_OVERHEAD 0
#endif

#else /* CONFIGURE_EXECUTIVE_RAM_SIZE */

#if CONFIGURE_EXTRA_TASK_STACKS != 0
  #error \
    "CONFIGURE_EXECUTIVE_RAM_SIZE defined with request for CONFIGURE_EXTRA_TASK_STACKS"
#endif

#define _CONFIGURE_STACK_SPACE_SIZE 0

#define _CONFIGURE_WORKSPACE_HANDLER_OVERHEAD 0

#endif /* CONFIGURE_EXECUTIVE_RAM_SIZE */

#define _CONFIGURE_TLS_ALLOCATION_SIZE_LIMIT                    \
  ( CONFIGURE_MAXIMUM_THREAD_LOCAL_STORAGE_SIZE != 0            \
      ? (uintptr_t) CONFIGURE_MAXIMUM_THREAD_LOCAL_STORAGE_SIZE \
      : (uintptr_t) THREAD_DEFAULT_MAXIMUM_TLS_SIZE )

#if defined( CONFIGURE_TASK_STACK_ALLOCATOR ) && \
  defined( CONFIGURE_TASK_STACK_DEALLOCATOR ) && \
  defined( CONFIGURE_TASK_STACK_ALLOCATOR_AVOIDS_WORK_SPACE )
  #define _CONFIGURE_WORKSPACE_TLS_AREA_COUNT 0
  #define _CONFIGURE_WORKSPACE_STACK_SPACE_SIZE 0
#else
  /*
   * The link step determines the allocation size of the thread-local storage
   * area.  The storage area reserves the limit of this size for each
   * configured thread which allocates its stack from the workspace.
   */
  #define _CONFIGURE_WORKSPACE_TLS_AREA_COUNT                         \
  ( _CONFIGURE_IDLE_THREAD_COUNT +                                  \
    rtems_resource_maximum_per_allocation(                          \
      _CONFIGURE_TASKS - CONFIGURE_MINIMUM_TASKS_WITH_USER_PROVIDED_STORAGE \
    ) +                                                             \
    rtems_resource_maximum_per_allocation( CONFIGURE_MAXIMUM_POSIX_THREADS ) )

  #define _CONFIGURE_WORKSPACE_STACK_SPACE_SIZE                            \
  ( _CONFIGURE_STACK_SPACE_SIZE - _CONFIGURE_WORKSPACE_HANDLER_OVERHEAD + \
    _CONFIGURE_WORKSPACE_TLS_AREA_COUNT * _CONFIGURE_TLS_ALLOCATION_SIZE_LIMIT )
#endif

#if CONFIGURE_WORKSPACE_ALLOCATOR == RTEMS_WORKSPACE_ALLOCATOR_RED_BLACK_TREE
#define _CONFIGURE_WORKSPACE_AREA_OVERHEAD RBHEAP_AREA_OVERHEAD
#else
#define _CONFIGURE_WORKSPACE_PAGE_SIZE \
  RTEMS_ALIGN_UP( CPU_HEAP_ALIGNMENT, CPU_ALIGNMENT )

/* The value equals _Heap_Area_overhead( CPU_HEAP_ALIGNMENT ) */
#define _CONFIGURE_WORKSPACE_AREA_OVERHEAD                                   \
  ( _CONFIGURE_WORKSPACE_PAGE_SIZE - 1 +                                     \
    RTEMS_ALIGN_UP( sizeof( Heap_Block ), _CONFIGURE_WORKSPACE_PAGE_SIZE ) + \
    HEAP_BLOCK_HEADER_SIZE )
#endif

#define _CONFIGURE_WORKSPACE_STORAGE_SIZE                                  \
  ( CONFIGURE_EXECUTIVE_RAM_SIZE + _CONFIGURE_WORKSPACE_STACK_SPACE_SIZE + \
    _CONFIGURE_WORKSPACE_AREA_OVERHEAD )

#if defined( CONFIGURE_UNIFIED_WORK_AREAS ) ||                             \
  ( ( CONFIGURE_MAXIMUM_BARRIERS | CONFIGURE_MAXIMUM_MESSAGE_QUEUES |      \
      CONFIGURE_MAXIMUM_PARTITIONS | CONFIGURE_MAXIMUM_PERIODS |           \
      CONFIGURE_MAXIMUM_PORTS | CONFIGURE_MAXIMUM_REGIONS |                \
      CONFIGURE_MAXIMUM_SEMAPHORES | CONFIGURE_MAXIMUM_TASKS |             \
      CONFIGURE_MAXIMUM_TIMERS | CONFIGURE_MAXIMUM_USER_EXTENSIONS |       \
      CONFIGURE_MAXIMUM_POSIX_KEYS |                                       \
      CONFIGURE_MAXIMUM_POSIX_KEY_VALUE_PAIRS |                            \
      CONFIGURE_MAXIMUM_POSIX_MESSAGE_QUEUES |                             \
      CONFIGURE_MAXIMUM_POSIX_SEMAPHORES | CONFIGURE_MAXIMUM_POSIX_SHMS |  \
      CONFIGURE_MAXIMUM_POSIX_THREADS | CONFIGURE_MAXIMUM_POSIX_TIMERS ) & \
    RTEMS_UNLIMITED_OBJECTS ) != 0
  #define _CONFIGURE_WORKSPACE_FALLBACK
#endif

#ifdef __cplusplus
extern "C" {
#endif

const uintptr_t _Workspace_Size = CONFIGURE_EXECUTIVE_RAM_SIZE;

char _Workspace_Storage_area
  [ _CONFIGURE_WORKSPACE_STORAGE_SIZE ] RTEMS_ALIGNED(
    CPU_HEAP_ALIGNMENT
  ) RTEMS_NOINIT;

const uintptr_t _Workspace_Storage_size = sizeof( _Workspace_Storage_area );

/*
 * With the fallback, the C Program Heap provides a thread-local storage area
 * which exceeds the reserved size.
 */
#ifdef _CONFIGURE_WORKSPACE_FALLBACK
const size_t _Workspace_TLS_area_count = 0;
#else
const size_t _Workspace_TLS_area_count = _CONFIGURE_WORKSPACE_TLS_AREA_COUNT;
#endif

#ifdef CONFIGURE_UNIFIED_WORK_AREAS
const bool _Workspace_Is_unified = true;
#endif


#if CONFIGURE_WORKSPACE_ALLOCATOR == RTEMS_WORKSPACE_ALLOCATOR_RED_BLACK_TREE
RTEMS_SYSINIT_ITEM(
  _Workspace_RBHeap_initialize,
  RTEMS_SYSINIT_WORKSPACE,
  RTEMS_SYSINIT_ORDER_MIDDLE
);

/* The heap protects itself by its ISR lock */

static inline void *_Configure_Workspace_storage_allocate( size_t size )
{
  return _RBHeap_Allocate( &_Workspace_RBHeap, size );
}

static inline void _Configure_Workspace_storage_free( void *ptr )
{
  bool ok;

  ok = _RBHeap_Free( &_Workspace_RBHeap, ptr );
  _Assert( ok );
  (void) ok;
}

void _Workspace_Get_statistics(
  Heap_Statistics *stats,
  uintptr_t       *largest_free_size
)
{
  _RBHeap_Get_statistics( &_Workspace_RBHeap, stats );
  *largest_free_size = _RBHeap_Get_largest_free_size( &_Workspace_RBHeap );
}

void _Workspace_Get_information( Heap_Information_block *info )
{
  _RBHeap_Get_information( &_Workspace_RBHeap, info );
}
#else
/*
 * The allocator mutex protects the first-fit heap.  It is recursive, so the
 * callers which own it may call these functions.  Before multitasking, only
 * the system initialization accesses the heap, and no thread can own the
 * mutex.
 */

static inline bool _Configure_Workspace_lock( void )
{
  bool locked;

  locked = _System_state_Is_up( _System_state_Get() );

  if ( locked ) {
    _RTEMS_Lock_allocator();
  }

  return locked;
}

static inline void _Configure_Workspace_unlock( bool locked )
{
  if ( locked ) {
    _RTEMS_Unlock_allocator();
  }
}

static inline void *_Configure_Workspace_storage_allocate( size_t size )
{
  void *ptr;
  bool  locked;

  locked = _Configure_Workspace_lock();
  ptr = _Heap_Allocate( &_Workspace_Area, size );
  _Configure_Workspace_unlock( locked );

  return ptr;
}

static inline void _Configure_Workspace_storage_free( void *ptr )
{
  bool ok;
  bool locked;

  locked = _Configure_Workspace_lock();
  ok = _Heap_Free( &_Workspace_Area, ptr );
  _Configure_Workspace_unlock( locked );
  _Assert( ok );
  (void) ok;
}

void _Workspace_Get_statistics(
  Heap_Statistics *stats,
  uintptr_t       *largest_free_size
)
{
  Heap_Information info;
  bool             locked;

  locked = _Configure_Workspace_lock();
  _Heap_Protection_free_all_delayed_blocks( &_Workspace_Area );
  *stats = _Workspace_Area.stats;
  _Heap_Get_free_information( &_Workspace_Area, &info );
  _Configure_Workspace_unlock( locked );
  *largest_free_size = info.largest;
}

void _Workspace_Get_information( Heap_Information_block *info )
{
  bool locked;

  locked = _Configure_Workspace_lock();
  _Heap_Get_information( &_Workspace_Area, info );
  _Configure_Workspace_unlock( locked );
}
#endif

#ifdef _CONFIGURE_WORKSPACE_FALLBACK
const bool _Workspace_Has_fallback = true;

void *_Workspace_Allocate( size_t size )
{
  void *ptr;

  ptr = _Configure_Workspace_storage_allocate( size );

  if ( ptr == NULL ) {
    ptr = rtems_malloc( size );
  }

  return ptr;
}

void _Workspace_Free( void *ptr )
{
  if ( _Workspace_Is_in_storage_area( ptr ) ) {
    _Configure_Workspace_storage_free( ptr );
  } else {
    free( ptr );
  }
}
#else
void *_Workspace_Allocate( size_t size )
{
  return _Configure_Workspace_storage_allocate( size );
}

void _Workspace_Free( void *ptr )
{
  _Configure_Workspace_storage_free( ptr );
}
#endif

uint32_t rtems_minimum_stack_size = CONFIGURE_MINIMUM_TASK_STACK_SIZE;

const uintptr_t _Stack_Space_size = _CONFIGURE_STACK_SPACE_SIZE;

#if defined( CONFIGURE_TASK_STACK_ALLOCATOR ) && \
  defined( CONFIGURE_TASK_STACK_DEALLOCATOR )
  /*
   * Ignore the following warnings from g++ and clang in the uses of
   * _CONFIGURE_ASSERT_NOT_NULL() because they are a by-product of the
   * assertion and not a real defect. See examples below:
   *
   * warning: the address of 'f()' will never be NULL [-Waddress]
   *
   * warning: comparison of function 'f' not equal to a null pointer is always
   * true [-Wtautological-pointer-compare]
   *
   * Additionally, -Wpragmas is suppressed since some compilers may not support
   * every warning option named below, which maintains compatibility across
   * different compilers without causing unnecessary warnings.
   */
  #pragma GCC diagnostic push
  #pragma GCC diagnostic ignored "-Waddress"
  #pragma GCC diagnostic ignored "-Wpragmas"
  #pragma GCC diagnostic ignored "-Wtautological-pointer-compare"

  /* Custom allocator may or may not use the work space. */
  #ifdef CONFIGURE_TASK_STACK_ALLOCATOR_AVOIDS_WORK_SPACE
const bool _Stack_Allocator_avoids_workspace = true;
  #else
const bool _Stack_Allocator_avoids_workspace = false;
  #endif

  /* Custom allocator may or may not need initialization. */
  #ifdef CONFIGURE_TASK_STACK_ALLOCATOR_INIT
const Stack_Allocator_initialize
  _Stack_Allocator_initialize = _CONFIGURE_ASSERT_NOT_NULL(
    Stack_Allocator_initialize,
    CONFIGURE_TASK_STACK_ALLOCATOR_INIT
  );

RTEMS_SYSINIT_ITEM(
  _Stack_Allocator_do_initialize,
  RTEMS_SYSINIT_STACK_ALLOCATOR,
  RTEMS_SYSINIT_ORDER_MIDDLE
);
  #endif

/* Custom allocator must include allocate and free */
const Stack_Allocator_allocate
  _Stack_Allocator_allocate = _CONFIGURE_ASSERT_NOT_NULL(
    Stack_Allocator_allocate,
    CONFIGURE_TASK_STACK_ALLOCATOR
  );

const Stack_Allocator_free _Stack_Allocator_free = _CONFIGURE_ASSERT_NOT_NULL(
  Stack_Allocator_free,
  CONFIGURE_TASK_STACK_DEALLOCATOR
);

  #pragma GCC diagnostic pop

/*
 * Must provide both a custom stack allocator and deallocator
 */
#elif defined( CONFIGURE_TASK_STACK_ALLOCATOR ) || \
  defined( CONFIGURE_TASK_STACK_DEALLOCATOR )
  #error \
    "CONFIGURE_TASK_STACK_ALLOCATOR and CONFIGURE_TASK_STACK_DEALLOCATOR must be both defined or both undefined"
#endif

#ifdef CONFIGURE_IDLE_TASK_STORAGE_SIZE
  #ifdef CONFIGURE_TASK_STACK_ALLOCATOR_FOR_IDLE
    #error \
      "CONFIGURE_IDLE_TASK_STORAGE_SIZE and CONFIGURE_TASK_STACK_ALLOCATOR_FOR_IDLE are mutually exclusive"
  #endif

  #define _CONFIGURE_IDLE_TASK_STORAGE_SIZE \
  RTEMS_ALIGN_UP(                           \
    RTEMS_TASK_STORAGE_SIZE(                \
      CONFIGURE_IDLE_TASK_STORAGE_SIZE,     \
      RTEMS_DEFAULT_ATTRIBUTES              \
    ),                                      \
    CPU_INTERRUPT_STACK_ALIGNMENT           \
  )

const size_t _Stack_Allocator_allocate_for_idle_storage_size =
  _CONFIGURE_IDLE_TASK_STORAGE_SIZE;

char _Stack_Allocator_allocate_for_idle_storage_areas
  [ _CONFIGURE_MAXIMUM_PROCESSORS * _CONFIGURE_IDLE_TASK_STORAGE_SIZE ] RTEMS_ALIGNED(
    CPU_INTERRUPT_STACK_ALIGNMENT
  ) RTEMS_SECTION( ".rtemsstack.idle" );

  #define CONFIGURE_TASK_STACK_ALLOCATOR_FOR_IDLE \
  _Stack_Allocator_allocate_for_idle_static
#endif

#ifndef CONFIGURE_TASK_STACK_ALLOCATOR_FOR_IDLE
  #define CONFIGURE_TASK_STACK_ALLOCATOR_FOR_IDLE \
  _Stack_Allocator_allocate_for_idle_workspace
#endif

const Stack_Allocator_allocate_for_idle
  _Stack_Allocator_allocate_for_idle = CONFIGURE_TASK_STACK_ALLOCATOR_FOR_IDLE;

#ifdef CONFIGURE_DIRTY_MEMORY
RTEMS_SYSINIT_ITEM(
  _Memory_Dirty_free_areas,
  RTEMS_SYSINIT_DIRTY_MEMORY,
  RTEMS_SYSINIT_ORDER_MIDDLE
);
#endif

#ifdef CONFIGURE_ZERO_WORKSPACE_AUTOMATICALLY
const bool _Memory_Zero_before_use = true;

RTEMS_SYSINIT_ITEM(
  _Memory_Zero_free_areas,
  RTEMS_SYSINIT_ZERO_MEMORY,
  RTEMS_SYSINIT_ORDER_MIDDLE
);
#endif

#ifdef __cplusplus
}
#endif

#endif /* CONFIGURE_INIT */

#endif /* _RTEMS_CONFDEFS_WKSPACE_H */
