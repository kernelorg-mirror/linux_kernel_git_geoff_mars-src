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

#include <unistd.h>
#include <mars/task.h>
#include <libspe2.h>
#include <mars_test.h>

#define EVENT_FLAG_SIZE 32

extern spe_program_handle_t mpu1_prog;
extern spe_program_handle_t mpu2_prog;
extern spe_program_handle_t mpu3_prog;
#define DEFAULT_PATTERN 0xA5A5C3C3UL
#define NUM_PATTERNS 5
static uint32_t pattern[] = {
	0x00000001UL,
	0x0000CAFEUL,
	0x10203040UL,
	0x5A5A5A5AUL,
	0xFFFFFFFFUL
};
static struct mars_context *mars_ctx;
static struct mars_task_id task3_id, task_id[EVENT_FLAG_SIZE];
static struct mars_task_args task3_args, task_args[EVENT_FLAG_SIZE];
static uint64_t mpu_to_host[NUM_PATTERNS];
static uint32_t notify[32] __attribute((aligned(128)));

static void check_flag(uint32_t id, uint32_t pat)
{
	int ret, i;
	uint32_t chk_bit;

	chk_bit = 0x01;
	for (i = 0; i < EVENT_FLAG_SIZE; i++, pat >>= 1) {
		ret = mars_task_event_flag_try_wait(
			mpu_to_host[id],
			chk_bit,
			MARS_TASK_EVENT_FLAG_MASK_AND, NULL);
		if (pat & 0x01)
			/* if chk_bit is set, try_wait returns SCCESS */
			MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
		else
			/* if chk_bit is cleared, try_wait returns BUSY */
			MARS_TEST_ASSERT_ERROR(ret, MARS_ERROR_BUSY);
		chk_bit <<= 1;
	}
}

int main(void)
{
	int ret, i, bits;
	int32_t exit_code;
	uint32_t chk_bit, pat;

	ret = mars_context_create(&mars_ctx, 0, 0);
	MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

	/* set/clear bit one by one */
	for (i = 0; i < NUM_PATTERNS; i++) {
		notify[0] = 0;

		ret = mars_task_event_flag_create(
			mars_ctx,
			&mpu_to_host[i],
			MARS_TASK_EVENT_FLAG_MPU_TO_HOST,
			MARS_TASK_EVENT_FLAG_CLEAR_AUTO);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

		/* set event flag to DEFAULT_PATTERN */
		ret = mars_task_create(mars_ctx, &task3_id, NULL,
			mpu3_prog.elf_image,
			MARS_TASK_CONTEXT_SAVE_SIZE_MAX);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

		task3_args.type.u64[0] = mpu_to_host[i];
		task3_args.type.u64[1] = (uint64_t)DEFAULT_PATTERN;
		ret = mars_task_schedule(&task3_id, &task3_args, 0);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

		ret = mars_task_wait(&task3_id, &exit_code);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
		MARS_TEST_ASSERT_ERROR(exit_code, MARS_SUCCESS);

		ret = mars_task_destroy(&task3_id);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

		/* create mpu tasks */
		chk_bit = 0x01;
		pat = pattern[i];
		for (bits = 0; bits < EVENT_FLAG_SIZE; bits++) {
			if (pat & 0x01) {
				/* set task */
				ret = mars_task_create(mars_ctx, &task_id[bits],
						NULL, mpu1_prog.elf_image,
						MARS_TASK_CONTEXT_SAVE_SIZE_MAX);
				MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
			} else {
				/* clear task */
				ret = mars_task_create(mars_ctx, &task_id[bits],
					NULL, mpu2_prog.elf_image,
				MARS_TASK_CONTEXT_SAVE_SIZE_MAX);
				MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
			}

			task_args[bits].type.u64[0] = mpu_to_host[i];
			task_args[bits].type.u64[1] = (uint64_t)chk_bit;
			task_args[bits].type.u64[2] =
					mars_ptr_to_ea(&notify);

			ret = mars_task_schedule(&task_id[bits],
					&task_args[bits], 0);
			MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
			pat >>= 1;
			chk_bit <<= 1;
		}

		sleep(1);
		/* start mpu tasks at the same time */
		mars_test_counter_set(&notify[0], 1);

		for (bits = 0; bits < EVENT_FLAG_SIZE; bits++) {
			ret = mars_task_wait(&task_id[bits], &exit_code);
			MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
			MARS_TEST_ASSERT_ERROR(exit_code, MARS_SUCCESS);
		}

		/* check event flag */
		check_flag(i, pattern[i]);

		for (bits = 0; bits < EVENT_FLAG_SIZE; bits++) {
			ret = mars_task_destroy(&task_id[bits]);
			MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
		}
		ret = mars_task_event_flag_destroy(mpu_to_host[i]);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
	}
	/* set/clear same bits by multi task */
	for (i = 0; i < NUM_PATTERNS; i++) {
		notify[0] = 0;

		ret = mars_task_event_flag_create(
			mars_ctx,
			&mpu_to_host[i],
			MARS_TASK_EVENT_FLAG_MPU_TO_HOST,
			MARS_TASK_EVENT_FLAG_CLEAR_AUTO);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

		/* set event flag to DEFAULT_PATTERN */
		ret = mars_task_create(mars_ctx, &task3_id, NULL,
			mpu3_prog.elf_image,
			MARS_TASK_CONTEXT_SAVE_SIZE_MAX);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

		task3_args.type.u64[0] = mpu_to_host[i];
		task3_args.type.u64[1] = (uint64_t)DEFAULT_PATTERN;
		ret = mars_task_schedule(&task3_id, &task3_args, 0);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

		ret = mars_task_wait(&task3_id, &exit_code);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
		MARS_TEST_ASSERT_ERROR(exit_code, MARS_SUCCESS);

		ret = mars_task_destroy(&task3_id);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

		/* create mpu tasks */
		chk_bit = 0x01;
		pat = pattern[i];
		for (bits = 0; bits < EVENT_FLAG_SIZE; bits++) {
			if (pat & 0x01) {
				/* set task */
				ret = mars_task_create(mars_ctx, &task_id[bits],
						NULL, mpu1_prog.elf_image,
						MARS_TASK_CONTEXT_SAVE_SIZE_MAX);
				MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

				task_args[bits].type.u64[1] =
						(uint64_t)pattern[i];
			} else {
				/* clear task */
				ret = mars_task_create(mars_ctx, &task_id[bits],
					NULL, mpu2_prog.elf_image,
				MARS_TASK_CONTEXT_SAVE_SIZE_MAX);
				MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
				task_args[bits].type.u64[1] =
					(uint64_t)(uint32_t)~(pattern[i]);
			}

			task_args[bits].type.u64[0] = mpu_to_host[i];
			task_args[bits].type.u64[2] =
					mars_ptr_to_ea(&notify);

			ret = mars_task_schedule(&task_id[bits],
					&task_args[bits], 0);
			MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
			pat >>= 1;
			chk_bit <<= 1;
		}

		sleep(1);
		/* start mpu tasks at the same time */
		mars_test_counter_set(&notify[0], 1);

		for (bits = 0; bits < EVENT_FLAG_SIZE; bits++) {
			ret = mars_task_wait(&task_id[bits], &exit_code);
			MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
			MARS_TEST_ASSERT_ERROR(exit_code, MARS_SUCCESS);
		}

		/* check event flag */
		check_flag(i, pattern[i]);

		for (bits = 0; bits < EVENT_FLAG_SIZE; bits++) {
			ret = mars_task_destroy(&task_id[bits]);
			MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
		}
		ret = mars_task_event_flag_destroy(mpu_to_host[i]);
		MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);
	}

	ret = mars_context_destroy(mars_ctx);
	MARS_TEST_ASSERT_ERROR(ret, MARS_SUCCESS);

	return 0;
}

