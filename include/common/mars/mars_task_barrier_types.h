/*
 * Copyright 2008 Sony Corporation of America
 *
 *
 * Permission is hereby granted, free of charge, to any person obtaining
 * a copy of this Library and associated documentation files (the
 * "Library"), to deal in the Library without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Library, and to
 * permit persons to whom the Library is furnished to do so, subject to
 * the following conditions:
 *
 *  The above copyright notice and this permission notice shall be
 *  included in all copies or substantial portions of the Library.
 *
 *  If you modify the Library, you may copy and distribute your modified
 *  version of the Library in object code or as an executable provided
 *  that you also do one of the following:
 *
 *   Accompany the modified version of the Library with the complete
 *   corresponding machine-readable source code for the modified version
 *   of the Library; or,
 *
 *   Accompany the modified version of the Library with a written offer
 *   for a complete machine-readable copy of the corresponding source
 *   code of the modified version of the Library.
 *
 *
 * THE LIBRARY IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
 * IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
 * CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
 * TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
 * LIBRARY OR THE USE OR OTHER DEALINGS IN THE LIBRARY.
 */

#ifndef MARS_TASK_BARRIER_TYPES_H
#define MARS_TASK_BARRIER_TYPES_H

/**
 * \file
 * \ingroup group_mars_task_barrier
 * \brief MARS Task Barrier Types
 */

#if defined(__cplusplus)
extern "C" {
#endif

#include <stdint.h>

/**
 * \ingroup group_mars_task_barrier
 * \brief Size of task barrier structure
 */
#define MARS_TASK_BARRIER_SIZE			128

/**
 * \ingroup group_mars_task_barrier
 * \brief Alignment of task barrier structure
 */
#define MARS_TASK_BARRIER_ALIGN			128

/**
 * \ingroup group_mars_task_barrier
 * \brief Alignment mask of task barrier structure
 */
#define MARS_TASK_BARRIER_ALIGN_MASK		0x7f

/**
 * \ingroup group_mars_task_barrier
 * \brief Maximum tasks allowed for single barrier
 */
#define MARS_TASK_BARRIER_WAIT_MAX		25

/**
 * \ingroup group_mars_task_barrier
 * \brief MARS task barrier structure
 *
 * An instance of this structure must be created when using any of the
 * MARS task barrier API.
 *
 * If allocating a memory area for this structure, make sure to allocate
 * a memory area that is aligned to \ref MARS_TASK_BARRIER_ALIGN bytes
 * and of size \ref MARS_TASK_BARRIER_SIZE bytes.
 */
struct mars_task_barrier {
	uint32_t lock;
	uint32_t total;
	uint32_t notified_count;
	uint32_t waited_count;
	uint16_t notify_wait_count;
	uint16_t notify_wait_id[MARS_TASK_BARRIER_WAIT_MAX];
	uint16_t wait_count;
	uint16_t wait_id[MARS_TASK_BARRIER_WAIT_MAX];
	uint64_t mars_context_ea;
} __attribute__((aligned(MARS_TASK_BARRIER_ALIGN)));

#if defined(__cplusplus)
}
#endif

#endif
