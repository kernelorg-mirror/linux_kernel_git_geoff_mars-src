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

#include <string.h>
#include "mars/mars_kernel.h"

extern void *workload_stack;

void task_exec(struct mars_task_context *task)
{
	MARS_ASSERT(task);

	if (!task->stack) {
		/* dma the exec code into mpu storage from host storage */
		mars_dma_large_get_and_wait((void *)task->vaddr,
					task->exec,
					task->exec_size,
					MARS_DMA_TAG);

		/* 0 the bss section */
		memset((void *)task->vaddr + task->exec_size, 0,
			task->bss_size);

		/* call entry function */
		((mars_entry)task->entry)(&task->args, &kernel_syscalls);
	} else {
		mars_reentry();
	}
}

void task_exit(struct mars_task_context *task)
{
	(void)task;

	MARS_ASSERT(task);
}

void task_yield(struct mars_task_context *task)
{
	MARS_ASSERT(task);
	MARS_ASSERT(task->context_save_area);
	MARS_ASSERT(task->context_save_size);

	/* save workload stack pointer */
	task->stack = (uint32_t)workload_stack;

	/* dma context into context save area in host storage */
	mars_dma_large_put_and_wait((void *)task->vaddr,
					task->context_save_area,
					task->context_save_size,
					MARS_DMA_TAG);
}

void task_resume(struct mars_task_context *task)
{
	MARS_ASSERT(task);
	MARS_ASSERT(task->context_save_area);
	MARS_ASSERT(task->context_save_size);

	/* restore workload stack pointer */
	workload_stack = (void *)task->stack;

	/* dma context to mpu storage from context save area in host storage */
	mars_dma_large_get_and_wait((void *)task->vaddr,
					task->context_save_area,
					task->context_save_size,
					MARS_DMA_TAG);
}

void task_schedule(struct mars_task_context *task, struct mars_task_args *args)
{
	MARS_ASSERT(task);

	/* initialize task specific context variables */
	task->stack = 0;
	if (args)
		memcpy(&task->args, args, sizeof(struct mars_task_args));
}
