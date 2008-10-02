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

#include <malloc.h>
#include <string.h>
#include <pthread.h>
#include <libspe2.h>

#include "mars/mars_context.h"
#include "mars/mars_workload_queue.h"
#include "mars/mars_kernel_types.h"
#include "mars/mars_error.h"
#include "mars/mars_debug.h"

extern struct spe_program_handle mars_kernel_entry;
static struct mars_context *mars_shared_context;
static pthread_mutex_t mars_mutex = PTHREAD_MUTEX_INITIALIZER;

static void *mpu_context_thread(void *arg)
{
	MARS_ASSERT(arg);

	int ret;
	unsigned int entry = SPE_DEFAULT_ENTRY;
	struct mars_kernel_params *params = (struct mars_kernel_params *)arg;
	struct spe_context *spe;

	spe = spe_context_create(0, NULL);
	MARS_CHECK_RET(spe, (void *)MARS_ERROR_INTERNAL);

	ret = spe_program_load(spe, &mars_kernel_entry);
	MARS_CHECK_RET(!ret, (void *)MARS_ERROR_INTERNAL);

	ret = spe_context_run(spe, &entry, 0, params, NULL, NULL);
	MARS_CHECK_RET(!ret, (void *)MARS_ERROR_INTERNAL);

	ret = spe_context_destroy(spe);
	MARS_CHECK_RET(!ret, (void *)MARS_ERROR_INTERNAL);

	return (void *)MARS_SUCCESS;
}

static int mpu_contexts_create(struct mars_context *mars, uint32_t num_mpus)
{
	MARS_ASSERT(mars);

	int ret;
	unsigned int i;

	/* create threads for each mpu context */
	for (i = mars->mpu_context_count; i < num_mpus; i++) {
		struct mars_kernel_params *params = &mars->kernel_params[i];

		params->id = i;
		params->mars_context_ea =
				mars_ptr_to_ea(mars);
		params->workload_queue_ea =
				mars_ptr_to_ea(mars->workload_queue);

		ret = pthread_create(&mars->mpu_context_threads[i], NULL,
				mpu_context_thread, params);
		MARS_CHECK_RET(!ret, MARS_ERROR_INTERNAL);

		mars->mpu_context_count++;
	}

	return MARS_SUCCESS;
}

static int mpu_contexts_destroy(struct mars_context *mars)
{
	MARS_ASSERT(mars);

	int ret;
	void *p_ret;
	unsigned int i;

	/* shutdown the workload queue so mpu context threads exit */
	ret = workload_queue_exit(mars->workload_queue);
	MARS_CHECK_RET(ret == MARS_SUCCESS, ret);

	/* join all mpu context threads */
	for (i = 0; i < mars->mpu_context_count; i++) {
		ret = pthread_join(mars->mpu_context_threads[i], &p_ret);
		MARS_CHECK_RET(!ret && !p_ret, MARS_ERROR_INTERNAL);
	}

	return MARS_SUCCESS;
}

int mars_context_create(struct mars_context **mars_ret, uint32_t num_mpus,
			uint8_t shared)
{
	MARS_CHECK_RET(mars_ret, MARS_ERROR_NULL);

	MARS_PRINT("Created MARS Context (%p)\n", mars);

	int ret;
	int num_mpus_max;
	struct mars_context *mars;

	/* check max available mpus */
	num_mpus_max = spe_cpu_info_get(SPE_COUNT_PHYSICAL_SPES, -1);
	MARS_CHECK_RET(num_mpus_max > 0, MARS_ERROR_INTERNAL);
	MARS_CHECK_RET(num_mpus_max >= (int)num_mpus, MARS_ERROR_PARAMS);

	/* num mpus specified is default max */
	if (!num_mpus)
		num_mpus = num_mpus_max;

	/* lock mutex */
	ret = pthread_mutex_lock(&mars_mutex);
	MARS_CHECK_RET(ret == 0, MARS_ERROR_INTERNAL);

	/* shared context requested */
	if (shared && mars_shared_context) {
		/* create any extra mpu contexts necessary */
		ret = mpu_contexts_create(mars_shared_context, num_mpus);
		MARS_CHECK_RET(ret == MARS_SUCCESS, ret);

		/* increment shared context reference count */
		mars_shared_context->reference_count++;

		/* return the shared context */
		*mars_ret = mars_shared_context;

		/* unlock mutex */
		ret = pthread_mutex_unlock(&mars_mutex);
		MARS_CHECK_RET(ret == 0, MARS_ERROR_INTERNAL);

		return MARS_SUCCESS;
	}

	/* allocate */
	mars = malloc(sizeof(struct mars_context));
	MARS_CHECK_CLEANUP_RET(mars,
				pthread_mutex_unlock(&mars_mutex),
				MARS_ERROR_MEMORY);

	/* zero context */
	memset(mars, 0, sizeof(struct mars_context));

	/* increment reference count */
	mars->reference_count++;

	/* allocate kernel params */
	mars->kernel_params = (struct mars_kernel_params *)
		memalign(MARS_KERNEL_PARAMS_ALIGN,
			sizeof(struct mars_kernel_params) * num_mpus_max);
	MARS_CHECK_CLEANUP_RET(mars->kernel_params,
				pthread_mutex_unlock(&mars_mutex);
				mars_context_destroy(mars),
				MARS_ERROR_MEMORY);

	/* allocate mpu context thread array */
	mars->mpu_context_threads = (pthread_t *)
		malloc(sizeof(pthread_t) * num_mpus_max);
	MARS_CHECK_CLEANUP_RET(mars->mpu_context_threads,
				pthread_mutex_unlock(&mars_mutex);
				mars_context_destroy(mars),
				MARS_ERROR_MEMORY);

	/* create workload queue */
	ret = workload_queue_create(&mars->workload_queue);
	MARS_CHECK_CLEANUP_RET(ret == MARS_SUCCESS,
				pthread_mutex_unlock(&mars_mutex);
				mars_context_destroy(mars),
				ret);

	/* create mpu contexts */
	ret = mpu_contexts_create(mars, num_mpus);
	MARS_CHECK_CLEANUP_RET(ret == MARS_SUCCESS,
				pthread_mutex_unlock(&mars_mutex);
				mars_context_destroy(mars),
				ret);

	/* set the shared context pointer */
	if (shared)
		mars_shared_context = mars;

	/* return mars context pointer */
	*mars_ret = mars;

	/* unlock mutex */
	ret = pthread_mutex_unlock(&mars_mutex);
	MARS_CHECK_RET(ret == 0, MARS_ERROR_INTERNAL);

	return MARS_SUCCESS;
}

int mars_context_destroy(struct mars_context *mars)
{
	MARS_CHECK_RET(mars, MARS_ERROR_NULL);

	int ret;

	/* lock mutex */
	ret = pthread_mutex_lock(&mars_mutex);
	MARS_CHECK_RET(ret == 0, MARS_ERROR_INTERNAL);

	/* decrement reference count */
	mars->reference_count--;

	/* reference count is not 0 so return */
	if (mars->reference_count)
		return MARS_SUCCESS;

	/* destroy mpu contexts */
	if (mars->mpu_context_count) {
		ret = mpu_contexts_destroy(mars);
		MARS_CHECK_RET(ret == MARS_SUCCESS, ret);
	}

	/* destroy workload queue */
	if (mars->workload_queue) {
		ret = workload_queue_destroy(mars->workload_queue);
		MARS_CHECK_RET(ret == MARS_SUCCESS, ret);
	}

	/* free allocated memory */
	free(mars->mpu_context_threads);
	free(mars->kernel_params);
	free(mars);

	/* check if it is the shared context pointer and set to NULL */
	if (mars == mars_shared_context)
		mars_shared_context = NULL;

	/* unlock mutex */
	ret = pthread_mutex_unlock(&mars_mutex);
	MARS_CHECK_RET(ret == 0, MARS_ERROR_INTERNAL);

	MARS_PRINT("Destroyed MARS Context (%p)\n", mars);

	return MARS_SUCCESS;
}
