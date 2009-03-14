/*
 * Copyright 2009 Sony Corporation of America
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

.data

/* void *__module_stack */
.align	4
.globl	__module_stack
__module_stack:
.space	4

/* void *__task_stack */
.align	4
.globl	__task_stack
__task_stack:
.space	4


.text

/* void mars_module_main(void) */
.global mars_module_main
.type	mars_module_main, @function
mars_module_main:
	stqd	$LR, 16($SP)			/* save link register */
	stqd	$SP, -32($SP)			/* save back chain */
	ai	$SP, $SP, -32			/* push stack frame */

	stqa	$SP, __module_stack		/* save module stack */
	brsl	$LR, __module_main		/* call module main body */

	ai	$SP, $SP, 32			/* pop stack frame */
	lqd	$LR, 16($SP)			/* restore link register */
	bi	$LR				/* return */

.size	mars_module_main, .-mars_module_main


/* void task_exit(void) */
.global	task_exit
.type	task_exit, @function
task_exit:
	stqd	$LR, 16($SP)			/* save link register */
	stqd	$SP, -32($SP)			/* save back chain */
	ai	$SP, $SP, -32			/* push stack frame */

	lqa	$SP, __module_stack		/* restore module stack */
	br	mars_module_workload_finish	/* module finish (no return) */

.size	task_exit, .-task_exit


/* void task_save(void *task_heap, int wait) */
.global	task_save
.type	task_save, @function
task_save:
	stqd	$LR, 16($SP)			/* save link register */
	stqd	$SP, -48($SP)			/* save back chain */
	ai	$SP, $SP, -48			/* push stack frame */

	stqd    $4, 32($SP)			/* save function param */

	stqa	$SP, __task_stack		/* save task stack */
	lqa	$SP, __module_stack		/* restore module stack */
	brsl	$LR, __task_save		/* call task save body */

	lqa	$2, __task_stack		/* load saved task stack ptr */
	lqd	$3, 32($2)			/* load saved function param */

	brz	$3, mars_module_workload_yield	/* module yield (no return) */
	br	mars_module_workload_wait	/* module wait (no return) */

.size	task_save, .-task_save


/* void task_restore(int task_cached) */
.global	task_restore
.type	task_restore, @function
task_restore:
	stqd	$LR, 16($SP)			/* save link register */
	stqd	$SP, -32($SP)			/* save back chain */
	ai	$SP, $SP, -32			/* push stack frame */

	brsl	$LR, __task_restore		/* call task restore body */
	lqr	$SP, __task_stack		/* restore task stack */
	sync					/* sync before execution */

	ai	$SP, $SP, 48			/* pop task_save stack frame */
	lqd	$LR, 16($SP)			/* restore link register */
	bi	$LR				/* return from task_save call */

.size	task_restore, .-task_restore
