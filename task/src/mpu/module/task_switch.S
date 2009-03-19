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

.section .bss

/* void *__module_stack */
.align	4
.globl	__module_stack
__module_stack:
.space 16

/* void *__task_stack */
.align	4
.globl	__task_stack
__task_stack:
.space 16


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
	brsl	$LR, __registers_save		/* save registers */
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
	brsl	$LR, __registers_restore	/* restore registers */
	lqa	$SP, __task_stack		/* restore task stack */
	sync					/* sync before execution */

	ai	$SP, $SP, 48			/* pop task_save stack frame */
	lqd	$LR, 16($SP)			/* restore link register */
	bi	$LR				/* return from task_save call */

.size	task_restore, .-task_restore


/*
 * Registers are saved/restored on task stack.
 *
 * Task Stack               High Address
 * +------------------------+
 * |  Used Task Stack Area  |
 * +------------------------+ <--- STACK_PTR
 * | Non-volatile Registers |          |
 * |         $127           |          |
 * |         $126           |          |
 * |         $125           |       (size)
 * |         ...            |    NUM_REGS * 16
 * |         $82            |          |
 * |         $81            |          |
 * |         $80            |          |
 * +------------------------+ <--- REGS_PTR
 * |    Work Code Block     |
 * +------------------------+ <--- CODE_PTR + 16
 * |    Loop Code Block     |
 * +------------------------+ <--- CODE_PTR
 *                          Low Address
 */

#define NUM_REGS	48	/* number of registers to be saved/restored */
#define STACK_PTR	$73	/* current task stack pointer */
#define CODE_PTR	$74	/* where code will be loaded into stack */
#define REGS_PTR	$75	/* where regs will be placed into stack */
#define REGS_INC	$76	/* register increment value for instruction */
#define TEMP		$77	/* temporary register */
#define INST		$78	/* register to store volatile instruction */
#define INST_MASK	$79	/* mask instruction to store or load */

__registers_save:
	il	INST_MASK, 0			/* no mask - default is stqd */
	br	body				/* jump to the body */

__registers_restore:
	il	INST_MASK, 16			/* set necessary bits */
	shlqbyi	INST_MASK, INST_MASK, 15	/* shift to correct position */

body:
	lqa	STACK_PTR, __task_stack		/* load task stack pointer */
	il	TEMP, -NUM_REGS * 16		/* size of reg save area */
	a	REGS_PTR, STACK_PTR, TEMP	/* set reg load addr pointer */
	ai	CODE_PTR, REGS_PTR, -2 * 16	/* set code load addr pointer */
	lqr	TEMP, loop			/* load loop code to register */
	stqd	TEMP, 0(CODE_PTR)		/* store loop code to stack */
	lqr	INST, inst			/* load inst code to register */
	or	INST, INST, INST_MASK		/* mask instr to stqd or lqd */
	il	REGS_INC, 1			/* set bit in reg incrementer */
	shlqbyi	REGS_INC, REGS_INC, 12		/* shift to correct word slot */
	il	TEMP, NUM_REGS - 1		/* initialize loop counter */
	sync					/* wait till loop code stored */
	bi	CODE_PTR			/* jump and never return */

	.balignl	16, 0			/* align self modifying code */
loop:
	stqd	INST, 16(CODE_PTR)		/* store inst code to stack */
	a	INST, INST, REGS_INC		/* increment register number */
	ai	TEMP, TEMP, -1			/* decrment loop counter */
	sync					/* wait till inst code stored */

inst:
	stqd	$80, 0(REGS_PTR)		/* store reg to stack */
	ai	REGS_PTR, REGS_PTR, 16		/* increment regs pointer */
	biz	TEMP, $LR			/* if (TEMP == 0) done */
	br	loop				/* if (TEMP != 0) loop */
