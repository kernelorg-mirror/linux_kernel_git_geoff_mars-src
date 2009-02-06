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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <spu_mfcio.h>

#include <mars/dma.h>
#include <mars/error.h>
#include <mars/module.h>

#include "config.h"

#include "task_module.h"

#define MARS_TASK_MODULE_DMA_TAG	31
#define MARS_TASK_MODULE_DMA_SIZE_MAX	16384

/* stack pointer storage */
void *__module_stack;
void *__task_stack;

/* global task structs */
static struct mars_task_context *task;
static struct mars_task_context_save_unit list[MARS_TASK_CONTEXT_SAVE_UNIT_MAX];

/* task entry */
typedef void (*mars_task_entry)(struct mars_task_args *args,
	struct mars_task_module_syscalls *task_module_syscalls);

static void dma_large(void *ls, uint64_t ea, uint32_t size, int put)
{
	while (size) {
		unsigned int block_size;

		block_size = (size < MARS_TASK_MODULE_DMA_SIZE_MAX) ?
			size : MARS_TASK_MODULE_DMA_SIZE_MAX;

		if (put)
			mfc_put((volatile void *)ls, ea, block_size,
				MARS_TASK_MODULE_DMA_TAG, 0, 0);
		else
			mfc_get((volatile void *)ls, ea, block_size,
				MARS_TASK_MODULE_DMA_TAG, 0, 0);

		ls += block_size;
		ea += block_size;
		size -= block_size;
	}
}

static void dma_wait(void)
{
	mfc_write_tag_mask(1 << MARS_TASK_MODULE_DMA_TAG);
	mfc_write_tag_update_all();
	mfc_read_tag_status();
}

static uint32_t get_ticks(void)
{
	return mars_module_get_ticks();
}

static uint32_t get_kernel_id(void)
{
	return mars_module_get_kernel_id();
}

static struct mars_task_context *get_task(void)
{
	return (struct mars_task_context *)mars_module_get_workload();
}

static struct mars_task_context *get_task_by_id(struct mars_task_id *task_id)
{
	return (struct mars_task_context *)
		mars_module_get_workload_by_id(task_id->workload_id);
}

static void registers_save(void)
{
	/* push non-volatile registers on to the workload stack */
	asm volatile (
		"stqd	$80, -16(%[ptr]);"
		"stqd	$81, -32(%[ptr]);"
		"stqd	$82, -48(%[ptr]);"
		"stqd	$83, -64(%[ptr]);"
		"stqd	$84, -80(%[ptr]);"
		"stqd	$85, -96(%[ptr]);"
		"stqd	$86, -112(%[ptr]);"
		"stqd	$87, -128(%[ptr]);"
		"stqd	$88, -144(%[ptr]);"
		"stqd	$89, -160(%[ptr]);"
		"stqd	$90, -176(%[ptr]);"
		"stqd	$91, -192(%[ptr]);"
		"stqd	$92, -208(%[ptr]);"
		"stqd	$93, -224(%[ptr]);"
		"stqd	$94, -240(%[ptr]);"
		"stqd	$95, -256(%[ptr]);"
		"stqd	$96, -272(%[ptr]);"
		"stqd	$97, -288(%[ptr]);"
		"stqd	$98, -304(%[ptr]);"
		"stqd	$99, -320(%[ptr]);"
		"stqd	$100, -336(%[ptr]);"
		"stqd	$101, -352(%[ptr]);"
		"stqd	$102, -368(%[ptr]);"
		"stqd	$103, -384(%[ptr]);"
		"stqd	$104, -400(%[ptr]);"
		"stqd	$105, -416(%[ptr]);"
		"stqd	$106, -432(%[ptr]);"
		"stqd	$107, -448(%[ptr]);"
		"stqd	$108, -464(%[ptr]);"
		"stqd	$109, -480(%[ptr]);"
		"stqd	$110, -496(%[ptr]);"
		"stqd	$111, -512(%[ptr]);"
		"stqd	$112, -528(%[ptr]);"
		"stqd	$113, -544(%[ptr]);"
		"stqd	$114, -560(%[ptr]);"
		"stqd	$115, -576(%[ptr]);"
		"stqd	$116, -592(%[ptr]);"
		"stqd	$117, -608(%[ptr]);"
		"stqd	$118, -624(%[ptr]);"
		"stqd	$119, -640(%[ptr]);"
		"stqd	$120, -656(%[ptr]);"
		"stqd	$121, -672(%[ptr]);"
		"stqd	$122, -688(%[ptr]);"
		"stqd	$123, -704(%[ptr]);"
		"stqd	$124, -720(%[ptr]);"
		"stqd	$125, -736(%[ptr]);"
		"stqd	$126, -752(%[ptr]);"
		"stqd	$127, -768(%[ptr]);"
		: : [ptr] "r" (__task_stack));
}

static void registers_restore(void)
{
	/* pop non-volatile registers from saved workload stack */
	asm volatile (
		"lqd	$80, -16(%[ptr]);"
		"lqd	$81, -32(%[ptr]);"
		"lqd	$82, -48(%[ptr]);"
		"lqd	$83, -64(%[ptr]);"
		"lqd	$84, -80(%[ptr]);"
		"lqd	$85, -96(%[ptr]);"
		"lqd	$86, -112(%[ptr]);"
		"lqd	$87, -128(%[ptr]);"
		"lqd	$88, -144(%[ptr]);"
		"lqd	$89, -160(%[ptr]);"
		"lqd	$90, -176(%[ptr]);"
		"lqd	$91, -192(%[ptr]);"
		"lqd	$92, -208(%[ptr]);"
		"lqd	$93, -224(%[ptr]);"
		"lqd	$94, -240(%[ptr]);"
		"lqd	$95, -256(%[ptr]);"
		"lqd	$96, -272(%[ptr]);"
		"lqd	$97, -288(%[ptr]);"
		"lqd	$98, -304(%[ptr]);"
		"lqd	$99, -320(%[ptr]);"
		"lqd	$100, -336(%[ptr]);"
		"lqd	$101, -352(%[ptr]);"
		"lqd	$102, -368(%[ptr]);"
		"lqd	$103, -384(%[ptr]);"
		"lqd	$104, -400(%[ptr]);"
		"lqd	$105, -416(%[ptr]);"
		"lqd	$106, -432(%[ptr]);"
		"lqd	$107, -448(%[ptr]);"
		"lqd	$108, -464(%[ptr]);"
		"lqd	$109, -480(%[ptr]);"
		"lqd	$110, -496(%[ptr]);"
		"lqd	$111, -512(%[ptr]);"
		"lqd	$112, -528(%[ptr]);"
		"lqd	$113, -544(%[ptr]);"
		"lqd	$114, -560(%[ptr]);"
		"lqd	$115, -576(%[ptr]);"
		"lqd	$116, -592(%[ptr]);"
		"lqd	$117, -608(%[ptr]);"
		"lqd	$118, -624(%[ptr]);"
		"lqd	$119, -640(%[ptr]);"
		"lqd	$120, -656(%[ptr]);"
		"lqd	$121, -672(%[ptr]);"
		"lqd	$122, -688(%[ptr]);"
		"lqd	$123, -704(%[ptr]);"
		"lqd	$124, -720(%[ptr]);"
		"lqd	$125, -736(%[ptr]);"
		"lqd	$126, -752(%[ptr]);"
		"lqd	$127, -768(%[ptr]);"
		: : [ptr] "r" (__task_stack));
}

static void process_context_save_list(int save)
{
	int i, offset = 0;

	mfc_get(list, task->context_save_unit_ea,
		MARS_TASK_CONTEXT_SAVE_UNIT_SIZE *
		MARS_TASK_CONTEXT_SAVE_UNIT_MAX,
		MARS_TASK_MODULE_DMA_TAG, 0, 0);
	dma_wait();

	/* loop through save unit list */
	for (i = 0; i < MARS_TASK_CONTEXT_SAVE_UNIT_MAX; i++) {
		/* list terminator so exit loop */
		if (!list[i].size)
			break;

		/* save or restore context save unit specified */
		dma_large((void *)(MARS_TASK_BASE_ADDR + list[i].addr),
			  task->context_save_area_ea + offset,
			  list[i].size, save);

		offset += list[i].size;
	}

	/* wait for all dmas to complete */
	dma_wait();
}

static void __attribute__((noinline)) context_save(void)
{
	/* save registers state */
	registers_save();

	/* save workload stack pointer */
	task->stack = (uint32_t)__task_stack;

	process_context_save_list(1);
}

static void __attribute__((noinline)) context_restore(void)
{
	process_context_save_list(0);

	/* restore workload stack pointer */
	__task_stack = (void *)task->stack;

	/* restore registers state */
	registers_restore();
}

static void __attribute__((noinline)) context_wait(void)
{
	register void *sp asm("$sp");

	/* save task stack pointer */
	__task_stack = sp;

	/* restore module stack pointer */
	sp = __module_stack;

	/* save task context */
	context_save();

	/* put workload into waiting state */
	mars_module_workload_wait();
}

static void __attribute__((noinline)) context_resume(void)
{
	register void *sp asm("$sp");

	/* restore task context */
	context_restore();

	/* restore task stack pointer */
	sp = __task_stack;

	/* sync before executing loaded code */
	spu_sync();
}

static void task_yield(void *task_heap)
{
	register void *sp asm("$sp");

	/* save task stack pointer and restore module stack pointer */
	__task_stack = sp;
	sp = __module_stack;

	/* save task context */
	context_save(task_heap);

	/* yield workload and put into ready state */
	mars_module_workload_yield();
}

static void task_exit(void)
{
	/* restore module stack pointer */
	register void *sp asm("$sp");

	sp = __module_stack;

	/* put workload into finished state */
	mars_module_workload_finish();
}

static int task_schedule(uint16_t workload_id, struct mars_task_args *args,
			 uint8_t priority)
{
	int ret;
	struct mars_task_context *schedule_task;
	struct mars_workload_context *schedule_workload;

	ret = mars_module_workload_schedule_begin(workload_id, priority,
						  &schedule_workload);
	if (ret != MARS_SUCCESS)
		return ret;

	/* cast workload context to task context */
	schedule_task = (struct mars_task_context *)schedule_workload;

	/* initialize task specific context variables */
	schedule_task->stack = 0;
	if (args)
		memcpy(&schedule_task->args, args,
		       sizeof(struct mars_task_args));

	/* end process to schedule the workload in the workload queue */
	ret = mars_module_workload_schedule_end(workload_id);
	if (ret != MARS_SUCCESS)
		return ret;

	return MARS_SUCCESS;
}

static int task_wait(uint16_t workload_id)
{
	int ret;

	/* make sure workload is initialized */
	if (!mars_module_workload_query(workload_id, MARS_QUERY_IS_INITIALIZED))
		return MARS_ERROR_STATE;

	ret = mars_module_workload_wait_set(workload_id);
	if (ret != MARS_SUCCESS)
		return ret;

	context_wait();

	return mars_module_workload_wait_reset();
}

static int task_try_wait(uint16_t workload_id)
{
	/* make sure workload is initialized */
	if (!mars_module_workload_query(workload_id, MARS_QUERY_IS_INITIALIZED))
		return MARS_ERROR_STATE;

	/* if workload not finished return busy */
	if (!mars_module_workload_query(workload_id, MARS_QUERY_IS_FINISHED))
		return MARS_ERROR_BUSY;

	return mars_module_workload_wait_reset();
}

static int task_signal_host(uint64_t watch_point_ea)
{
	return mars_module_host_signal_send(watch_point_ea);
}

static int task_signal_send(uint16_t workload_id)
{
	return mars_module_workload_signal_set(workload_id);
}

static int task_signal_wait(void)
{
	context_wait();

	return mars_module_workload_signal_reset();
}

static int task_signal_try_wait(void)
{
	/* if signal not yet received return busy */
	if (!mars_module_workload_query(mars_module_get_workload_id(),
					MARS_QUERY_IS_SIGNAL_SET))
		return MARS_ERROR_BUSY;

	return mars_module_workload_signal_reset();
}

static struct mars_task_module_syscalls task_module_syscalls =
{
	get_ticks,
	get_kernel_id,
	get_task,
	get_task_by_id,

	task_exit,
	task_yield,
	task_schedule,
	task_wait,
	task_try_wait,
	task_signal_host,
	task_signal_send,
	task_signal_wait,
	task_signal_try_wait
};

void mars_module_main(void)
{
	register void *sp asm("$sp");

	/* get task context */
	task = get_task();

	/* save module stack pointer */
	__module_stack = sp;

	/* if stack pointer is uninitialized run fresh, otherwise resume */
	if (!task->stack) {
		/* dma the exec code into mpu storage from host storage */
		dma_large((void *)MARS_TASK_BASE_ADDR,
			  task->exec_ea, task->exec_size, 0);
		dma_wait();

		/* 0 the bss section */
		memset((void *)MARS_TASK_BASE_ADDR + task->exec_size, 0,
		       task->bss_size);

		/* sync before executing loaded code */
		spu_sync();

		/* call entry function */
		((mars_task_entry)task->entry)(
			&task->args, &task_module_syscalls);
	} else {
		context_resume();
	}

	/* we should never reach here */
}
