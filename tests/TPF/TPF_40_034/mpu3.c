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
#include <malloc.h>
#include <mars/task.h>
#include <mars_test.h>
#include <common.h>

uint32_t aligned_num(uint32_t num, uint32_t aligned)
{
	return num + (aligned - num % aligned);
}

int mars_task_main(const struct mars_task_args *task_args)
{
	int ret, i, j;
	int32_t receiver_time, size;
#ifndef QUEUE_INTERMEDIATE
	int32_t sender_time[MAX_RECEIVERS];
#endif
	char buf[ELEMENT_SIZE];
	static struct test_task_args_st args ALIGN128;
	uint32_t *ticks;
	uint32_t receivers;

	mfc_get(&args, task_args->type.u64[0], sizeof(struct test_task_args_st),
		0, 0, 0);
	mfc_write_tag_mask(1);
	mfc_read_tag_status_all();

	receivers = mars_test_int32_get(args.receivers);
	size =
	    aligned_num(TEST1_ELEMENT_COUNT * receivers,
			128) * sizeof(uint32_t);

	ticks = (uint32_t *) memalign(128, size);
	if (!ticks) {
		return 1;
	}

	/*pre-fill queue if required by test scenareo */
	for (i = 0; i < QUEUE_PRE_CONDITION; i++) {
		ret = mars_task_queue_push(args.queue_ea, buf);
	}

	for (i = 0; i < TEST2_ELEMENT_COUNT; i++) {

		mars_test_int32_put(args.mpu_run, 0);

		/* ensure receivers wait untill sender has finished pushing */
		ret = mars_task_barrier_notify(args.barrier1_ea);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
		ret = mars_task_barrier_wait(args.barrier1_ea);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

#ifdef QUEUE_EMPTY
		/* wait for the recievers to be blocked on pop */
		mars_test_usleep(args.tb_freq, 5000);
#endif

		for (j = 0; j < receivers; j++) {
#ifdef QUEUE_EMPTY
			buf[0] = j;
			sender_time[j] = mars_task_get_ticks();	/*this is the start time*/
#endif
			ret = mars_task_queue_push(args.queue_ea, buf);
#ifdef QUEUE_FULL
			sender_time[j] = mars_task_get_ticks();
#endif
		}

		/* wait at barrier untill receivers have finished poping */
		ret = mars_task_barrier_notify(args.barrier2_ea);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
		ret = mars_task_barrier_wait(args.barrier2_ea);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

		for (j = 0; j < receivers; j++) {
			receiver_time = mars_test_int32_get(args.shared_resources_ea[j]);	/*for QUEUE_EMPTY end time.*/
#ifdef QUEUE_EMPTY
			ticks[i * receivers + j] = receiver_time - sender_time[j];	/*end - start*/
#endif
#ifdef QUEUE_FULL
			ticks[i * receivers + j] = sender_time[j] - receiver_time;	/*end -start*/
#endif
		}
	}

	mfc_put(ticks, args.ticks1_ea, size, 0, 0, 0);
	mfc_write_tag_mask(1);
	mfc_read_tag_status_all();

	free(ticks);

	return 0;
}
