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

#include <stddef.h>

#include "config.h"

#include "mars/dma.h"
#include "mars/error.h"
#include "mars/module.h"
#include "mars/mutex.h"

#include "kernel_internal_types.h"
#include "workload_internal_types.h"

static struct mars_kernel_syscalls *kernel_syscalls;
static struct mars_workload_queue_header *queue_header;
static struct mars_workload_queue_block *queue_block;
static struct mars_workload_context schedule_workload;
static uint16_t schedule_workload_id;
static uint64_t schedule_workload_ea;

void mars_module_entry(struct mars_kernel_syscalls *syscalls)
{
	kernel_syscalls = syscalls;

	queue_header = (*kernel_syscalls->get_workload_queue_header)();
	queue_block = (*kernel_syscalls->get_workload_queue_block)();

	asm volatile (
		/* switch to module stack */
		"ila	$sp, __stack;"

		/* set module link register to NULL */
		"il	$lr, 0;"

		/* initialize back chain to NULL */
		"stqd	$lr, 0($sp);"

		/* initialize module stack frame */
		"stqd	$sp, -32($sp);"
		"ai	$sp, $sp, -32;"

		/* save link register in link register save area */
		"stqd	$lr, 16($sp);"

		/* call _init function */
		"brsl	$lr, _init;"
	);

	mars_module_main();

	(*kernel_syscalls->module_exit)(MARS_WORKLOAD_STATE_FINISHED);
}

uint32_t mars_module_get_ticks(void)
{
	return (*kernel_syscalls->get_ticks)();
}

uint64_t mars_module_get_mars_context_ea(void)
{
	return (*kernel_syscalls->get_mars_context_ea)();
}

uint32_t mars_module_get_kernel_id(void)
{
	return (*kernel_syscalls->get_kernel_id)();
}

uint16_t mars_module_get_workload_id(void)
{
	return (*kernel_syscalls->get_workload_id)();
}

struct mars_workload_context *mars_module_get_workload(void)
{
	return (*kernel_syscalls->get_workload)();
}

struct mars_workload_context *mars_module_get_workload_by_id(uint16_t id)
{
	static struct mars_workload_context workload;
	uint64_t workload_ea;

	/* id is caller workload's id so return current workload */
	if (id == mars_module_get_workload_id())
		return mars_module_get_workload();

	/* calculate workload ea */
	workload_ea = queue_header->context_ea +
		id * sizeof(struct mars_workload_context);

	/* get the workload context from workload queue */
	mars_dma_get_and_wait((void *)&workload, workload_ea,
		sizeof(struct mars_workload_context), MARS_DMA_TAG);

	return &workload;
}

static inline uint64_t get_block_ea(int block)
{
	return queue_header->queue_ea +
	       offsetof(struct mars_workload_queue, block) +
	       sizeof(struct mars_workload_queue_block) * block;
}

static uint64_t get_block_bits(uint16_t id)
{
	int block;
	int index;
	uint64_t block_ea;
	uint64_t block_bits;

	/* check function params */
	if (id >= MARS_WORKLOAD_MAX)
		return 0;

	/* calculate block/index from id */
	block = id / MARS_WORKLOAD_PER_BLOCK;
	index = id % MARS_WORKLOAD_PER_BLOCK;

	/* calculate block ea */
	block_ea = get_block_ea(block);

	/* lock the queue block */
	mars_mutex_lock_get(block_ea, (struct mars_mutex *)queue_block);

	block_bits = queue_block->bits[index];

	/* unlock the queue block */
	mars_mutex_unlock_put(block_ea, (struct mars_mutex *)queue_block);

	return block_bits;
}

int mars_module_workload_is_initialized(uint16_t id)
{
	uint64_t bits = get_block_bits(id);

	return (MARS_BITS_GET(&bits, STATE) != MARS_WORKLOAD_STATE_NONE);
}

int mars_module_workload_is_ready(uint16_t id)
{
	uint64_t bits = get_block_bits(id);

	return (MARS_BITS_GET(&bits, STATE) == MARS_WORKLOAD_STATE_READY);
}

int mars_module_workload_is_waiting(uint16_t id)
{
	uint64_t bits = get_block_bits(id);

	return (MARS_BITS_GET(&bits, STATE) == MARS_WORKLOAD_STATE_WAITING);
}

int mars_module_workload_is_running(uint16_t id)
{
	uint64_t bits = get_block_bits(id);

	return (MARS_BITS_GET(&bits, STATE) == MARS_WORKLOAD_STATE_RUNNING);
}

int mars_module_workload_is_finished(uint16_t id)
{
	uint64_t bits = get_block_bits(id);

	return (MARS_BITS_GET(&bits, STATE) == MARS_WORKLOAD_STATE_FINISHED);
}

int mars_module_workload_is_signal_set(uint16_t id)
{
	uint64_t bits = get_block_bits(id);

	return (MARS_BITS_GET(&bits, SIGNAL) == MARS_WORKLOAD_SIGNAL_ON);
}

static int change_bits(uint16_t id,
		       int (*check_bits)(uint64_t bits, uint64_t param),
		       uint64_t check_bits_param,
		       uint64_t (*set_bits)(uint64_t bits, uint64_t param),
		       uint64_t set_bits_param,
		       void (*callback)(uint16_t id))
{
	int block;
	int index;
	uint64_t block_ea;
	uint64_t bits;

	/* check function params */
	if (id >= MARS_WORKLOAD_MAX)
		return MARS_ERROR_PARAMS;

	/* calculate block/index from id */
	block = id / MARS_WORKLOAD_PER_BLOCK;
	index = id % MARS_WORKLOAD_PER_BLOCK;

	/* calculate block ea */
	block_ea = get_block_ea(block);

	/* lock the queue block */
	mars_mutex_lock_get(block_ea, (struct mars_mutex *)queue_block);

	/* check for valid state */
	if (check_bits &&
	    !(*check_bits)(queue_block->bits[index], check_bits_param)) {
		mars_mutex_unlock_put(block_ea,
				      (struct mars_mutex *)queue_block);
		return MARS_ERROR_STATE;
	}

	/* reset workload queue bits and set state to new state */
	bits = (*set_bits)(queue_block->bits[index], set_bits_param);

	/* store new bits into queue block */
	queue_block->bits[index] = bits;

	/* if callback requested call it */
	if (callback)
		(*callback)(id);

	/* unlock the queue block */
	mars_mutex_unlock_put(block_ea, (struct mars_mutex *)queue_block);

	return MARS_SUCCESS;
}

static int check_state_bits(uint64_t bits, uint64_t state)
{
	return (MARS_BITS_GET(&bits, STATE) == state);
}

static uint64_t set_state_bits(uint64_t bits, uint64_t state)
{
	MARS_BITS_SET(&bits, STATE, state);

	return bits;
}

static int change_state(uint16_t id,
			unsigned int old_state,
			unsigned int new_state,
			void (*callback)(uint16_t id))
{
	return change_bits(id,
			   check_state_bits, old_state,
			   set_state_bits, new_state,
		           callback);
}

static uint64_t set_wait_id_bits(uint64_t bits, uint64_t id)
{
	MARS_BITS_SET(&bits, WAIT_ID, id);

	return bits;
}

int mars_module_workload_wait_set(uint16_t id)
{
	if (id == mars_module_get_workload_id())
		return MARS_ERROR_PARAMS;

	return change_bits(mars_module_get_workload_id(),
			   NULL, 0,
			   set_wait_id_bits, id,
			   NULL);
}

int mars_module_workload_wait_reset(void)
{
	return change_bits(mars_module_get_workload_id(),
			   NULL, 0,
			   set_wait_id_bits, MARS_WORKLOAD_ID_NONE,
			   NULL);
}

static uint64_t set_signal_bits(uint64_t bits, uint64_t signal)
{
	MARS_BITS_SET(&bits, SIGNAL, signal);

	return bits;
}

int mars_module_workload_signal_set(uint16_t id)
{
	if (id == mars_module_get_workload_id())
		return MARS_ERROR_PARAMS;

	return change_bits(id,
			   NULL, 0,
			   set_signal_bits, MARS_WORKLOAD_SIGNAL_ON,
			   NULL);
}

int mars_module_workload_signal_reset(void)
{
	return change_bits(mars_module_get_workload_id(),
			   NULL, 0,
			   set_signal_bits, MARS_WORKLOAD_SIGNAL_OFF,
			   NULL);
}

static uint64_t set_schedule_bits(uint64_t bits, uint64_t priority)
{
	MARS_BITS_SET(&bits, STATE, MARS_WORKLOAD_STATE_SCHEDULING);
	MARS_BITS_SET(&bits, PRIORITY, priority);
	MARS_BITS_SET(&bits, COUNTER, MARS_WORKLOAD_COUNTER_MIN);
	MARS_BITS_SET(&bits, SIGNAL, MARS_WORKLOAD_SIGNAL_OFF);
	MARS_BITS_SET(&bits, WAIT_ID, MARS_WORKLOAD_ID_NONE);

	return bits;
}

static void schedule_begin_callback(uint16_t id)
{
	/* get information of workload to schedule */
	schedule_workload_id = id;
	schedule_workload_ea = queue_header->context_ea +
		id * sizeof(struct mars_workload_context);

	/* get the workload context from workload queue */
	mars_dma_get_and_wait((void *)&schedule_workload, schedule_workload_ea,
		sizeof(struct mars_workload_context), MARS_DMA_TAG);
}

int mars_module_workload_schedule_begin(uint16_t id, uint8_t priority,
					struct mars_workload_context **workload)
{
	int ret;

	/* check function params */
	if (id == mars_module_get_workload_id())
		return MARS_ERROR_PARAMS;

	/* change bits necessary to begin scheduling */
	ret = change_bits(id,
			  check_state_bits, MARS_WORKLOAD_STATE_FINISHED,
			  set_schedule_bits, priority,
			  schedule_begin_callback);
	if (ret != MARS_SUCCESS)
		return ret;

	/* if requested set workload context pointer to return */
	if (workload)
		*workload = &schedule_workload;

	return MARS_SUCCESS;
}

static void schedule_end_callback(uint16_t id)
{
	/* get information of workload to schedule */
	schedule_workload_id = MARS_WORKLOAD_ID_NONE;
	schedule_workload_ea = queue_header->context_ea +
		id * sizeof(struct mars_workload_context);

	/* put the workload context into workload queue */
	mars_dma_put_and_wait((void *)&schedule_workload, schedule_workload_ea,
		sizeof(struct mars_workload_context), MARS_DMA_TAG);
}

int mars_module_workload_schedule_end(uint16_t id)
{
	if (id != schedule_workload_id)
		return MARS_ERROR_PARAMS;

	return change_state(id,
			    MARS_WORKLOAD_STATE_SCHEDULING,
			    MARS_WORKLOAD_STATE_READY,
			    schedule_end_callback);
}

int mars_module_workload_schedule_cancel(uint16_t id)
{
	if (id != schedule_workload_id)
		return MARS_ERROR_PARAMS;

	return change_state(id,
			    MARS_WORKLOAD_STATE_SCHEDULING,
			    MARS_WORKLOAD_STATE_FINISHED,
			    NULL);
}

void mars_module_workload_wait(void)
{
	(*kernel_syscalls->module_exit)(MARS_WORKLOAD_STATE_WAITING);
}

void mars_module_workload_yield(void)
{
	(*kernel_syscalls->module_exit)(MARS_WORKLOAD_STATE_READY);
}

void mars_module_workload_finish(void)
{
	(*kernel_syscalls->module_exit)(MARS_WORKLOAD_STATE_FINISHED);
}
