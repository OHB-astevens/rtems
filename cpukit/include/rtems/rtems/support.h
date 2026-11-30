/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSImplClassic
 *
 * @brief This header file defines the workspace directives, the object name
 *   directives and the clock tick conversion macros of the Classic API.
 */

/*
 * Copyright (C) 2020, 2026 embedded brains GmbH & Co. KG
 * Copyright (C) 1988, 2008 On-Line Applications Research Corporation (OAR)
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

/*
 * The spec:/... comments allow you to identify content which is
 * duplicated in the rtems and rtems-docs repositories.
 */

/* Find related documentation with spec:/rtems/support/if/header */

#ifndef _RTEMS_RTEMS_SUPPORT_H
#define _RTEMS_RTEMS_SUPPORT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <rtems/config.h>
#include <rtems/rtems/types.h>
#include <rtems/score/basedefs.h>
#include <rtems/score/heapinfo.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Find related documentation with spec:/rtems/workspace/if/group */

/**
 * @defgroup RTEMSAPIClassicWorkspace Workspace Services
 *
 * @ingroup RTEMSAPIClassic
 *
 * @brief The Workspace Services provide directives to allocate and free memory
 *   areas of the RTEMS Workspace and to get information about it.
 */

/* Find related documentation with spec:/rtems/clock/if/microseconds-to-ticks */

/**
 * @ingroup RTEMSAPIClassicClock
 *
 * @brief Gets the number of clock ticks for the microseconds value.
 *
 * @param _us is the microseconds value to convert to clock ticks.
 *
 * @return Returns the number of clock ticks for the specified microseconds
 *   value.
 *
 * @par Notes
 * The number of clock ticks per second is defined by the @ref
 * CONFIGURE_MICROSECONDS_PER_TICK application configuration option.
 *
 * @par Constraints
 * @parblock
 * The following constraints apply to this directive:
 *
 * - The directive is not included in the pre-qualified feature set of RTEMS.
 *   Applications which are restricted to only use interfaces of the
 *   pre-qualified feature set of RTEMS shall not use the directive.
 *
 * - The directive may be called from within any runtime context.
 *
 * - The directive will not cause the calling task to be preempted.
 * @endparblock
 */
#define RTEMS_MICROSECONDS_TO_TICKS( _us ) \
  ( ( _us ) / rtems_configuration_get_microseconds_per_tick() )

/* Find related documentation with spec:/rtems/clock/if/milliseconds-to-microseconds */

/**
 * @ingroup RTEMSAPIClassicClock
 *
 * @brief Gets the number of microseconds for the milliseconds value.
 *
 * @param _ms is the milliseconds value to convert to microseconds.
 *
 * @return Returns the number of microseconds for the milliseconds value.
 *
 * @par Constraints
 * @parblock
 * The following constraints apply to this directive:
 *
 * - The directive is not included in the pre-qualified feature set of RTEMS.
 *   Applications which are restricted to only use interfaces of the
 *   pre-qualified feature set of RTEMS shall not use the directive.
 *
 * - The directive is implemented by a macro and may be called from within
 *   C/C++ constant expressions. In addition, a function implementation of the
 *   directive exists for bindings to other programming languages.
 *
 * - The directive will not cause the calling task to be preempted.
 * @endparblock
 */
#define RTEMS_MILLISECONDS_TO_MICROSECONDS( _ms ) ( ( _ms ) * 1000UL )

/* Find related documentation with spec:/rtems/clock/if/milliseconds-to-ticks */

/**
 * @ingroup RTEMSAPIClassicClock
 *
 * @brief Gets the number of clock ticks for the milliseconds value.
 *
 * @param _ms is the milliseconds value to convert to clock ticks.
 *
 * @return Returns the number of clock ticks for the milliseconds value.
 *
 * @par Notes
 * The number of clock ticks per second is defined by the @ref
 * CONFIGURE_MICROSECONDS_PER_TICK application configuration option.
 *
 * @par Constraints
 * @parblock
 * The following constraints apply to this directive:
 *
 * - The directive is not included in the pre-qualified feature set of RTEMS.
 *   Applications which are restricted to only use interfaces of the
 *   pre-qualified feature set of RTEMS shall not use the directive.
 *
 * - The directive may be called from within any runtime context.
 *
 * - The directive will not cause the calling task to be preempted.
 * @endparblock
 */
#define RTEMS_MILLISECONDS_TO_TICKS( _ms ) \
  RTEMS_MICROSECONDS_TO_TICKS( RTEMS_MILLISECONDS_TO_MICROSECONDS( _ms ) )

/* Find related documentation with spec:/rtems/object/if/is-name-valid */

/**
 * @ingroup RTEMSAPIClassicObject
 *
 * @brief Checks if the object name is valid.
 *
 * @param name is the object name to check.
 *
 * @return Returns true, if the object name is valid, otherwise false.
 *
 * @par Constraints
 * @parblock
 * The following constraints apply to this directive:
 *
 * - The directive may be called from within any runtime context.
 *
 * - The directive will not cause the calling task to be preempted.
 * @endparblock
 */
static inline bool rtems_is_name_valid( rtems_name name )
{
  return name != 0;
}

/* Find related documentation with spec:/rtems/object/if/name-to-characters */

/**
 * @ingroup RTEMSAPIClassicObject
 *
 * @brief Breaks the object name into the four component characters.
 *
 * @param name is the object name to break into four component characters.
 *
 * @param[out] c1 is the first character of the object name.
 *
 * @param[out] c2 is the second character of the object name.
 *
 * @param[out] c3 is the third character of the object name.
 *
 * @param[out] c4 is the fourth character of the object name.
 *
 * @par Constraints
 * @parblock
 * The following constraints apply to this directive:
 *
 * - The directive may be called from within any runtime context.
 *
 * - The directive will not cause the calling task to be preempted.
 * @endparblock
 */
static inline void rtems_name_to_characters(
  rtems_name name,
  char      *c1,
  char      *c2,
  char      *c3,
  char      *c4
)
{
  *c1 = (char) ( ( ( name ) >> 24 ) & 0xff );
  *c2 = (char) ( ( ( name ) >> 16 ) & 0xff );
  *c3 = (char) ( ( ( name ) >> 8 ) & 0xff );
  *c4 = (char) ( ( name ) & 0xff );
}

/* Find related documentation with spec:/rtems/workspace/if/allocate */

/**
 * @ingroup RTEMSAPIClassicWorkspace
 *
 * @brief Allocates a memory area from the RTEMS Workspace.
 *
 * @param bytes is the number of bytes to allocated.
 *
 * @param[out] pointer is the pointer to a `void` pointer object. When the
 *   directive call is successful, the begin address of the allocated memory
 *   area will be stored in this object.
 *
 * @return Returns true, if the allocation was successful, otherwise false.
 *
 * @par Notes
 * @parblock
 * This directive is intended to be used by tests of the RTEMS test suites.
 *
 * If the RTEMS Workspace allocates from the C Program Heap when its storage
 * area is exhausted, then the directive also allocates from the C Program
 * Heap.
 * @endparblock
 *
 * @par Constraints
 * @parblock
 * The following constraints apply to this directive:
 *
 * - The directive is not included in the pre-qualified feature set of RTEMS.
 *   Applications which are restricted to only use interfaces of the
 *   pre-qualified feature set of RTEMS shall not use the directive.
 *
 * - The directive may be called from within device driver initialization
 *   context.
 *
 * - The directive may be called from within task context.
 *
 * - The directive may obtain and release the object allocator mutex. This may
 *   cause the calling task to be preempted.
 * @endparblock
 */
bool rtems_workspace_allocate( size_t bytes, void **pointer );

/* Find related documentation with spec:/rtems/workspace/if/allocator-first-fit */

/**
 * @ingroup RTEMSAPIClassicWorkspace
 *
 * @brief This constant selects the first-fit heap as the allocator of the
 *   RTEMS Workspace.
 *
 * @par Notes
 * See @ref CONFIGURE_WORKSPACE_ALLOCATOR.
 */
#define RTEMS_WORKSPACE_ALLOCATOR_FIRST_FIT 0

/* Find related documentation with spec:/rtems/workspace/if/allocator-red-black-tree */

/**
 * @ingroup RTEMSAPIClassicWorkspace
 *
 * @brief This constant selects the red-black tree heap as the allocator of the
 *   RTEMS Workspace.
 *
 * @par Notes
 * See @ref CONFIGURE_WORKSPACE_ALLOCATOR.
 */
#define RTEMS_WORKSPACE_ALLOCATOR_RED_BLACK_TREE 1

/* Find related documentation with spec:/rtems/workspace/if/free */

/**
 * @ingroup RTEMSAPIClassicWorkspace
 *
 * @brief Frees the memory area allocated from the RTEMS Workspace.
 *
 * @param pointer is the begin address of the memory area to free.
 *
 * @return Returns true.
 *
 * @par Notes
 * The directive does not check that the memory area was allocated from the
 * RTEMS Workspace.
 *
 * @par Constraints
 * @parblock
 * The following constraints apply to this directive:
 *
 * - The directive is not included in the pre-qualified feature set of RTEMS.
 *   Applications which are restricted to only use interfaces of the
 *   pre-qualified feature set of RTEMS shall not use the directive.
 *
 * - The directive may be called from within device driver initialization
 *   context.
 *
 * - The directive may be called from within task context.
 *
 * - The directive may obtain and release the object allocator mutex. This may
 *   cause the calling task to be preempted.
 * @endparblock
 */
bool rtems_workspace_free( void *pointer );

/* Find related documentation with spec:/rtems/workspace/if/get-information */

/**
 * @ingroup RTEMSAPIClassicWorkspace
 *
 * @brief Gets information about the RTEMS Workspace.
 *
 * @param[out] the_info is the pointer to a Heap_Information_block object. When
 *   the directive call is successful, the heap information will be stored in
 *   this object.
 *
 * @return Returns true, if getting the information was successful, otherwise
 *   false.
 *
 * @par Notes
 * @parblock
 * The directive is deprecated. Use rtems_workspace_get_statistics() instead.
 * The directive will be removed after the RTEMS 7 release.
 *
 * If @ref CONFIGURE_WORKSPACE_ALLOCATOR is
 * #RTEMS_WORKSPACE_ALLOCATOR_RED_BLACK_TREE, then the size of the largest used
 * block is zero.
 * @endparblock
 *
 * @par Constraints
 * @parblock
 * The following constraints apply to this directive:
 *
 * - The directive is not included in the pre-qualified feature set of RTEMS.
 *   Applications which are restricted to only use interfaces of the
 *   pre-qualified feature set of RTEMS shall not use the directive.
 *
 * - The directive may be called from within device driver initialization
 *   context.
 *
 * - The directive may be called from within task context.
 *
 * - The directive may obtain and release the object allocator mutex. This may
 *   cause the calling task to be preempted.
 * @endparblock
 */
RTEMS_DEPRECATED bool rtems_workspace_get_information(
  Heap_Information_block *the_info
);

/* Find related documentation with spec:/rtems/workspace/if/greedy-allocate */

/**
 * @ingroup RTEMSAPIClassicWorkspace
 *
 * @brief Greedy allocates that empties the RTEMS Workspace.
 *
 * @param block_sizes is the array of block sizes.
 *
 * @param block_count is the block count.
 *
 * Afterwards the heap has at most `block_count` allocatable blocks of sizes
 * specified by `block_sizes`. The `block_sizes` must point to an array with
 * `block_count` members. All other blocks are used.
 *
 * @return The returned pointer value may be used to free the greedy allocation
 *   by calling rtems_workspace_greedy_free().
 *
 * @par Notes
 * If the RTEMS Workspace allocates from the C Program Heap when its storage
 * area is exhausted, then the directive also uses all blocks of the C Program
 * Heap.
 *
 * @par Constraints
 * @parblock
 * The following constraints apply to this directive:
 *
 * - The directive is not included in the pre-qualified feature set of RTEMS.
 *   Applications which are restricted to only use interfaces of the
 *   pre-qualified feature set of RTEMS shall not use the directive.
 * @endparblock
 */
void *rtems_workspace_greedy_allocate(
  const uintptr_t *block_sizes,
  size_t           block_count
);

/* Find related documentation with spec:/rtems/workspace/if/greedy-allocate-all-except-largest */

/**
 * @ingroup RTEMSAPIClassicWorkspace
 *
 * @brief Greedy allocates all blocks of the RTEMS Workspace except the largest
 *   free block.
 *
 * @param allocatable_size is the remaining allocatable size.
 *
 * Afterwards the heap has at most one allocatable block. This block is the
 * largest free block if it exists. The allocatable size of this block is
 * stored in `allocatable_size`. All other blocks are used.
 *
 * @return The returned pointer value may be used to free the greedy allocation
 *   by calling rtems_workspace_greedy_free().
 *
 * @par Notes
 * @parblock
 * This directive is intended to be used by tests of the RTEMS test suites.
 *
 * If the RTEMS Workspace allocates from the C Program Heap when its storage
 * area is exhausted, then the directive also uses all blocks of the C Program
 * Heap.
 * @endparblock
 *
 * @par Constraints
 * @parblock
 * The following constraints apply to this directive:
 *
 * - The directive is not included in the pre-qualified feature set of RTEMS.
 *   Applications which are restricted to only use interfaces of the
 *   pre-qualified feature set of RTEMS shall not use the directive.
 *
 * - The directive may be called from within device driver initialization
 *   context.
 *
 * - The directive may be called from within task context.
 *
 * - The directive may obtain and release the object allocator mutex. This may
 *   cause the calling task to be preempted.
 * @endparblock
 */
void *rtems_workspace_greedy_allocate_all_except_largest(
  uintptr_t *allocatable_size
);

/* Find related documentation with spec:/rtems/workspace/if/greedy-free */

/**
 * @ingroup RTEMSAPIClassicWorkspace
 *
 * @brief Frees space of a greedy allocation to the RTEMS Workspace.
 *
 * @param opaque is the pointer value returned by
 *   rtems_workspace_greedy_allocate() or
 *   rtems_workspace_greedy_allocate_all_except_largest().
 *
 * @par Notes
 * @parblock
 * This directive is intended to be used by tests of the RTEMS test suites.
 *
 * The directive frees the blocks of the RTEMS Workspace and the blocks of the
 * C Program Heap which the greedy allocation used.
 * @endparblock
 *
 * @par Constraints
 * @parblock
 * The following constraints apply to this directive:
 *
 * - The directive is not included in the pre-qualified feature set of RTEMS.
 *   Applications which are restricted to only use interfaces of the
 *   pre-qualified feature set of RTEMS shall not use the directive.
 *
 * - The directive may be called from within device driver initialization
 *   context.
 *
 * - The directive may be called from within task context.
 *
 * - The directive may obtain and release the object allocator mutex. This may
 *   cause the calling task to be preempted.
 * @endparblock
 */
void rtems_workspace_greedy_free( void *opaque );

/* Find related documentation with spec:/rtems/workspace/if/heap-statistics */

/**
 * @ingroup RTEMSAPIClassicWorkspace
 *
 * @brief This structure contains the statistics of a heap.
 *
 * The heap which serves malloc(), the RTEMS Workspace and each region provide
 * these statistics.
 */
typedef struct {
  /**
   * @brief This member contains the number of bytes which the heap allocated
   *   since its initialization.
   */
  uint64_t lifetime_allocated;

  /**
   * @brief This member contains the number of bytes which the heap freed since
   *   its initialization.
   */
  uint64_t lifetime_freed;

  /**
   * @brief This member contains the size in bytes of the memory areas which the
   *   heap manages.
   */
  size_t size;

  /**
   * @brief This member contains the number of free bytes of the heap.
   *
   * The red-black tree heap keeps the descriptors of up to one more slab than it
   * needs. An allocation and a free at the bound of its reserve therefore do not
   * carve and free a slab each time. After the free of all blocks of a load, the
   * free size of this heap may stay below the free size before the load. The
   * difference is at most the size of one slab of descriptors. A slab which the
   * heap drains stays used until later frees complete the drain. Until then, the
   * difference is at most the size of two slabs.
   */
  size_t free_size;

  /**
   * @brief This member contains the size in bytes of the largest free block of
   *   the heap.
   *
   * The size of a block in the processor bins of the C Program Heap does not
   * count for this member.
   */
  size_t largest_free_size;

  /**
   * @brief This member contains the least number of free bytes of the heap since
   *   its initialization.
   */
  size_t min_free_size;

  /**
   * @brief This member contains the number of free blocks of the heap.
   */
  uint32_t free_blocks;

  /**
   * @brief This member contains the largest number of free blocks of the heap
   *   since its initialization.
   */
  uint32_t max_free_blocks;

  /**
   * @brief This member contains the number of used blocks of the heap.
   */
  uint32_t used_blocks;

  /**
   * @brief This member contains the number of successful allocations since the
   *   initialization of the heap.
   *
   * An allocation from a bin of a processor block of the red-black tree heap is
   * not in the count.
   */
  uint32_t allocs;

  /**
   * @brief This member contains the number of failed allocations since the
   *   initialization of the heap.
   */
  uint32_t failed_allocs;

  /**
   * @brief This member contains the number of successful frees since the
   *   initialization of the heap.
   *
   * A free to a bin of a processor block of the red-black tree heap is not in
   * the count.
   */
  uint32_t frees;

  /**
   * @brief This member contains the number of successful resizes since the
   *   initialization of the heap.
   */
  uint32_t resizes;
} rtems_heap_statistics;

/* Find related documentation with spec:/rtems/workspace/if/get-statistics */

/**
 * @ingroup RTEMSAPIClassicWorkspace
 *
 * @brief Gets the statistics of the RTEMS Workspace.
 *
 * @param[out] stats is the pointer to an rtems_heap_statistics object. When
 *   the directive call is successful, the statistics of the RTEMS Workspace
 *   will be stored in this object.
 *
 * @return Returns true, if getting the statistics was successful, otherwise
 *   false.
 *
 * @par Notes
 * @parblock
 * With the first-fit heap, the directive visits the free blocks of the RTEMS
 * Workspace to get the size of the largest free block, so its execution time
 * depends on the number of free blocks. With the red-black tree heap, the
 * directive visits no block.
 *
 * The RTEMS Workspace provides no resize operation, so the directive sets the
 * `resizes` member to zero.
 * @endparblock
 *
 * @par Constraints
 * @parblock
 * The following constraints apply to this directive:
 *
 * - The directive is not included in the pre-qualified feature set of RTEMS.
 *   Applications which are restricted to only use interfaces of the
 *   pre-qualified feature set of RTEMS shall not use the directive.
 *
 * - The directive may be called from within device driver initialization
 *   context.
 *
 * - The directive may be called from within task context.
 *
 * - The directive may obtain and release the object allocator mutex. This may
 *   cause the calling task to be preempted.
 * @endparblock
 */
bool rtems_workspace_get_statistics( rtems_heap_statistics *stats );

#ifdef __cplusplus
}
#endif

#endif /* _RTEMS_RTEMS_SUPPORT_H */
