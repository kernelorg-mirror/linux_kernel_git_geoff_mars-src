/*
 * Copyright 2008 Sony Corporation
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

#include <mars/mars.h>
#include <mars_task_test.h>

int mars_task_main(const struct mars_task_args *task_args)
{
	int i;
	uint32_t time = 0;

	MARS_TEST_PERF_INIT();

	for (i = 0; i < task_args->type.u64[0] + 1; i++) {
		volatile int j;
		uint32_t start, end;
		start = mars_task_get_ticks(); /* start measurement */

		for (j = 0; j < 0x1000000; j++) {
			/* spin */
		}

		end = mars_task_get_ticks(); /* update */
		time += end - start;
	}

	MARS_TEST_PERF_RESULT_SUBMIT(task_args->type.u64[1], time);

	return 0;
}
