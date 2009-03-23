/*
 * Copyright 2008 Sony Corporation of America
 *
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#include <stdio.h>
#include <mars/task.h>

int mars_task_main(const struct mars_task_args *task_args)
{
	int ret;
	struct mars_callback_args in, out;

	in.type.u32[0] = mars_task_get_kernel_id();
	in.type.u32[1] = task_args->type.u32[0];

	printf("MPU(%d): %s - Started\n",
		mars_task_get_kernel_id(), mars_task_get_name());

	printf("MPU(%d): %s - Calling Host Callback 1...\n",
		mars_task_get_kernel_id(), mars_task_get_name());

	ret = mars_task_call_host(task_args->type.u64[1], &in, &out);

	printf("MPU(%d): %s - Host Callback 1 returned %d\n",
		mars_task_get_kernel_id(), mars_task_get_name(), ret);

	printf("MPU(%d): %s - Host Callback 1 output is %d\n",
		mars_task_get_kernel_id(), mars_task_get_name(), out.type.u32[0]);

	printf("MPU(%d): %s - Calling Host Callback 2...\n",
		mars_task_get_kernel_id(), mars_task_get_name());

	ret = mars_task_call_host(task_args->type.u64[2], &in, &out);

	printf("MPU(%d): %s - Host Callback 2 returned %d\n",
		mars_task_get_kernel_id(), mars_task_get_name(), ret);

	printf("MPU(%d): %s - Host Callback 2 output is %d\n",
		mars_task_get_kernel_id(), mars_task_get_name(), out.type.u32[0]);

	printf("MPU(%d): %s - Finished\n",
		mars_task_get_kernel_id(), mars_task_get_name());

	return 0;
}
