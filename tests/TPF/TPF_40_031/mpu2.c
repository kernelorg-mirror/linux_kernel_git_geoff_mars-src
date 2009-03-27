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

#include <spu_mfcio.h>
#include <mars/task.h>
#include <mars_test.h>
#include <common.h>

int mars_task_main(const struct mars_task_args *task_args)
{
	int ret, i, j;
	int32_t mpu_ticks = 0;
	int32_t pushers;
	char buf[ELEMENT_SIZE];
	static struct test_task_args_st args ALIGN128;

	mfc_get(&args, task_args->type.u64[0], sizeof(struct test_task_args_st),
		0, 0, 0);
	mfc_write_tag_mask(1);
	mfc_read_tag_status_all();

	pushers = mars_test_int32_get(args.pushers_ea);

	for (i = 0; i < QUEUE_PREFILL; i++) {
		ret = mars_task_queue_push(args.queue_ea, buf);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
	}

	for (i = 0; i < TEST1_ELEMENT_COUNT; i++) {
		for (j = 0; j < pushers; j++) {

			mars_test_counter_set(args.sender_to_receiver_ea,
					      (i * pushers + j) * 2);
			mars_test_counter_wait(args.receiver_to_sender_ea,
					       (i * pushers + j) * 2);

#ifdef QUEUE_EMPTY
			mars_test_usleep(args.tb_freq, DELAY);
			mpu_ticks = mars_task_get_ticks();	/*this is the start time*/
#endif
			ret = mars_task_queue_push(args.queue_ea, buf);
#ifdef QUEUE_FULL
			mpu_ticks = mars_task_get_ticks();	/*this is the end time*/
#endif
			MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

			mars_test_int32_put(args.shared_resource_ea, mpu_ticks);

			mars_test_counter_set(args.sender_to_receiver_ea,
					      (i * pushers + j) * 2 + 1);
			mars_test_counter_wait(args.receiver_to_sender_ea,
					       (i * pushers + j) * 2 + 1);

		}
	}
	return 0;
}
