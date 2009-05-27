/*
 * Copyright 2008 Sony Computer Entertainment Inc.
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

#include <pthread.h>
#include <libspe2.h>
#include <mars/task.h>

#include "mars_test.h"
#include "common.h"

extern spe_program_handle_t mpu1_prog, mpu2_prog;

static uint32_t counter;
static struct mars_task_id thread_task_id[SCHEDULE_THREAD_COUNT * TASK_COUNT];
static struct mars_task_id task_id[SCHEDULE_TASK_COUNT * TASK_COUNT]
	__attribute__((aligned(16)));

void *thread_proc(void *arg)
{
	(void)arg;

	int ret, i;
	struct mars_task_id *task_id = (struct mars_task_id *)arg;

	mars_test_counter_wait(&counter, 1);

	for (i = 0; i < TASK_COUNT; i++) {
		ret = mars_task_schedule(&task_id[i], NULL, 0);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
	}

	for (i = 0; i < TASK_COUNT; i++) {
		ret = mars_task_wait(&task_id[i], NULL);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
	}

	return NULL;
}

int main(void)
{
	int ret, i;
	struct mars_context *mars_context;
	struct mars_task_id scheduling_task_id[SCHEDULE_TASK_COUNT];
	pthread_t thread_handles[SCHEDULE_THREAD_COUNT];

	mars_test_counter_set(&counter, 0);

	ret = mars_context_create(&mars_context, 0, 0);
	MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

	for (i = 0; i < SCHEDULE_THREAD_COUNT * TASK_COUNT; i++) {
		ret = mars_task_create(
			mars_context,
			&thread_task_id[i],
			NULL,
			mpu2_prog.elf_image,
			0);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
	}

	for (i = 0; i < SCHEDULE_THREAD_COUNT; i++) {
		ret = pthread_create(
			&thread_handles[i],
			NULL,
			thread_proc,
			&thread_task_id[i * TASK_COUNT]);
		MARS_TEST_ASSERT_ERROR(ret, 0);
	}

	for (i = 0; i < SCHEDULE_TASK_COUNT * TASK_COUNT; i++) {
		ret = mars_task_create(
			mars_context,
			&task_id[i],
			NULL,
			mpu2_prog.elf_image,
			0);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
	}

	for (i = 0; i < SCHEDULE_TASK_COUNT; i++) {
		ret = mars_task_create(
			mars_context,
			&scheduling_task_id[i],
			NULL,
			mpu1_prog.elf_image,
			MARS_TASK_CONTEXT_SAVE_SIZE_MAX);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
	}

	for (i = 0; i < SCHEDULE_TASK_COUNT; i++) {
		struct mars_task_args task_args;

		task_args.type.u64[0] =
			mars_ptr_to_ea(&task_id[i * TASK_COUNT]);

		ret = mars_task_schedule(
			&scheduling_task_id[i],
			&task_args,
			0);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
	}

	mars_test_counter_set(&counter, 1);

	for (i = 0; i < SCHEDULE_TASK_COUNT; i++) {
		int task_ret;

		ret = mars_task_wait(&scheduling_task_id[i], &task_ret);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
		MARS_TEST_ASSERT_ERROR(task_ret, MARS_SUCCESS);
	}

	for (i = 0; i <  SCHEDULE_TASK_COUNT * TASK_COUNT; i++) {
		ret = mars_task_destroy(&task_id[i]);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
	}

	for (i = 0; i < SCHEDULE_TASK_COUNT; i++) {
		ret = mars_task_destroy(&scheduling_task_id[i]);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
	}

	for (i = 0; i < SCHEDULE_THREAD_COUNT; i++) {
		ret = pthread_join(
			thread_handles[i],
			NULL);
		MARS_TEST_ASSERT_ERROR(ret, 0);
	}

	for (i = 0; i <  SCHEDULE_THREAD_COUNT * TASK_COUNT; i++) {
		ret = mars_task_destroy(&thread_task_id[i]);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
	}

	ret = mars_context_destroy(mars_context);
	MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

	return 0;
}
