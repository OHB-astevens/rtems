/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSScoreWorkspace
 *
 * @brief This header file provides data structures used by the implementation
 *   and the @ref RTEMSImplApplConfig to define ::_Workspace_Size,
 *   ::_Workspace_Is_unified, ::_Workspace_Storage_area,
 *   ::_Workspace_Storage_size, ::_Workspace_TLS_area_count, and
 *   ::_Workspace_Has_fallback.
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

#ifndef _RTEMS_SCORE_WKSPACEDATA_H
#define _RTEMS_SCORE_WKSPACEDATA_H

#include <rtems/score/basedefs.h>
#include <rtems/score/heapinfo.h>

#ifdef __cplusplus
extern "C" {
#endif

struct RBHeap_Control;

/**
 * @defgroup RTEMSScoreWorkspace Workspace Handler
 *
 * @ingroup RTEMSScore
 *
 * @brief This group contains the Workspace Handler implementation.
 *
 * This handler encapsulates functionality related to the management of the
 * RTEMS Workspace.  It provides mechanisms which can be used to define,
 * initialize and manipulate the RTEMS Workspace.
 *
 * @{
 */

/**
 * @brief The workspace size in bytes.
 *
 * This constant is defined by the application configuration via
 * <rtems/confdefs.h>.
 */
extern const uintptr_t _Workspace_Size;

/**
 * @brief Indicates if the application configuration defines
 *   #CONFIGURE_UNIFIED_WORK_AREAS.
 *
 * This constant is defined by the application configuration via
 * <rtems/confdefs.h> or a default configuration.
 */
extern const bool _Workspace_Is_unified;

/**
 * @brief This array provides the storage area of the RTEMS Workspace.
 *
 * This array is defined by the application configuration via
 * <rtems/confdefs.h>.
 */
extern char _Workspace_Storage_area[];

/**
 * @brief This constant provides the size of ::_Workspace_Storage_area in
 *   bytes.
 *
 * This constant is defined by the application configuration via
 * <rtems/confdefs.h>.
 */
extern const uintptr_t _Workspace_Storage_size;

/**
 * @brief This constant provides the count of thread-local storage areas
 *   which ::_Workspace_Storage_area shall hold.
 *
 * The count is zero if the RTEMS Workspace allocates from the C Program Heap
 * when its storage area has no fitting block.
 *
 * This constant is defined by the application configuration via
 * <rtems/confdefs.h>.
 */
extern const size_t _Workspace_TLS_area_count;

/**
 * @brief This constant is true, if the RTEMS Workspace allocates from the C
 *   Program Heap when its storage area is exhausted, otherwise it is false.
 *
 * This constant is defined by the application configuration via
 * <rtems/confdefs.h> or a default configuration.
 */
extern const bool _Workspace_Has_fallback;

/**
 * @brief Allocates a memory block of the specified size from the workspace.
 *
 * The application configuration defines this function.
 *
 * @param size The size of the memory block.
 *
 * @retval pointer The pointer to the memory block.  The pointer is at least
 *   aligned by CPU_HEAP_ALIGNMENT.
 * @retval NULL No memory block with the requested size is available in the
 *   workspace.
 */
void *_Workspace_Allocate( size_t size );

/**
 * @brief Frees memory to the workspace.
 *
 * This function frees the specified block of memory.  The application
 * configuration defines this function.
 *
 * @param block The memory to free.
 *
 * @note If @a block is equal to NULL, then the request is ignored.
 *        This allows the caller to not worry about whether or not
 *        a pointer is NULL.
 */
void _Workspace_Free( void *block );

/**
 * @brief This object is the heap control of the C Program Heap.
 */
extern struct RBHeap_Control _Malloc_Heap;

/**
 * @brief Allocates a block of the size from the C Program Heap and bypasses
 *   the processor blocks.
 *
 * The fallback of the RTEMS Workspace uses this function, so that a block of
 * the workspace never enters a bin.
 *
 * @param size is the size in bytes of the block.
 *
 * @return Returns the begin of the block, else NULL.
 */
void *_Malloc_Allocate_unbound( size_t size );

/**
 * @brief Initializes the C Program Heap separated from the RTEMS Workspace.
 */
void _Workspace_Malloc_initialize_separate( void );

/**
 * @brief This constant is defined by the heap of the RTEMS Workspace which the
 *   application configuration selects.
 *
 * The first-fit heap and the red-black tree heap define it, so that a link of
 * both heaps fails.
 */
extern const bool _Workspace_Heap_selected;

/**
 * @brief This object is the red-black tree heap of the RTEMS Workspace.
 *
 * The application configuration uses this heap if it selects
 * #RTEMS_WORKSPACE_ALLOCATOR_RED_BLACK_TREE.
 */
extern struct RBHeap_Control _Workspace_RBHeap;

/**
 * @brief Initializes ::_Workspace_RBHeap with the storage area of the RTEMS
 *   Workspace.
 */
void _Workspace_RBHeap_initialize( void );

/**
 * @brief Stops the system initialization if the allocation size of the
 *   thread-local storage exceeds the size which the storage area of the RTEMS
 *   Workspace reserves for it.
 */
void _Workspace_Check_TLS_allocation_size( void );

/**
 * @brief Gets the statistics of the storage area of the RTEMS Workspace.
 *
 * The application configuration defines this function.
 *
 * @param[out] stats is the statistics.
 *
 * @param[out] largest_free_size is the size of the largest free block.
 */
void _Workspace_Get_statistics(
  Heap_Statistics *stats,
  uintptr_t       *largest_free_size
);

/**
 * @brief Gets the information of the storage area of the RTEMS Workspace.
 *
 * The application configuration defines this function.
 *
 * @param[out] info is the information.
 */
void _Workspace_Get_information( Heap_Information_block *info );

/**
 * @brief The begin of the static descriptor area of the RTEMS Workspace.
 *
 * This constant is defined by the application configuration option
 * #CONFIGURE_WORKSPACE_DESCRIPTOR_COUNT via <rtems/confdefs.h> if
 * #CONFIGURE_WORKSPACE_ALLOCATOR selects the red-black tree heap.
 */
extern void *const _Workspace_Descriptor_begin;

/**
 * @brief The size in bytes of the static descriptor area of the RTEMS
 *   Workspace.
 *
 * This constant is defined by the application configuration option
 * #CONFIGURE_WORKSPACE_DESCRIPTOR_COUNT via <rtems/confdefs.h> if
 * #CONFIGURE_WORKSPACE_ALLOCATOR selects the red-black tree heap.
 */
extern const uintptr_t _Workspace_Descriptor_size;

/**
 * @brief The begin of the static descriptor area of the C Program Heap.
 *
 * This constant is defined by the application configuration option
 * #CONFIGURE_MALLOC_DESCRIPTOR_COUNT via <rtems/confdefs.h> or a default
 * configuration.
 */
extern void *const _Malloc_Descriptor_begin;

/**
 * @brief The size in bytes of the static descriptor area of the C
 *   Program Heap.
 *
 * This constant is defined by the application configuration option
 * #CONFIGURE_MALLOC_DESCRIPTOR_COUNT via <rtems/confdefs.h> or a default
 * configuration.
 */
extern const uintptr_t _Malloc_Descriptor_size;

/** @} */

#ifdef __cplusplus
}
#endif

#endif /* _RTEMS_SCORE_WKSPACEDATA_H */
