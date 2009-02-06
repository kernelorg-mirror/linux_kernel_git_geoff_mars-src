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

#include <ppu_intrinsics.h>

#include "config.h"

#include "mars/base.h"
#include "mars/error.h"
#include "mars/mutex.h"

static void init_status(struct mars_mutex_status *status)
{
	status->lock = MARS_MUTEX_UNLOCKED;
	status->current_id = 0;
	status->next_id = 0;
}

int mars_mutex_create(uint64_t *mutex_ea_ret)
{
	struct mars_mutex *mutex;
	uint64_t mutex_ea;

	if (!mutex_ea_ret)
		return MARS_ERROR_NULL;

	mutex_ea = mars_ea_memalign(
		MARS_MUTEX_ALIGN, sizeof(struct mars_mutex));
	if (!mutex_ea)
		return MARS_ERROR_MEMORY;

	mutex = mars_ea_to_ptr(mutex_ea);

	init_status(&mutex->status);
	__lwsync();

	*mutex_ea_ret = mutex_ea;

	return MARS_SUCCESS;
}

int mars_mutex_destroy(uint64_t mutex_ea)
{
	if (!mutex_ea)
		return MARS_ERROR_NULL;

	mars_ea_free(mutex_ea);

	return MARS_SUCCESS;
}

int mars_mutex_reset(uint64_t mutex_ea)
{
	struct mars_mutex *mutex = mars_ea_to_ptr(mutex_ea);

	if (!mutex_ea)
		return MARS_ERROR_NULL;

	init_status(&mutex->status);
	__lwsync();

	return MARS_SUCCESS;
}

int mars_mutex_lock(uint64_t mutex_ea)
{
	struct mars_mutex *mutex = mars_ea_to_ptr(mutex_ea);
	struct mars_mutex_status status;
	uint32_t value;

	if (!mutex_ea) {
		return MARS_ERROR_NULL;
	}

	do {
		do {
			value = __lwarx(&mutex->status);
			status = *(struct mars_mutex_status *)&value;
		} while (status.lock == MARS_MUTEX_LOCKED);
		status.lock = MARS_MUTEX_LOCKED;
		value = *(uint32_t *)&status;
	} while (!__stwcx(&mutex->status, value));

	__isync();

	return MARS_SUCCESS;
}

int mars_mutex_unlock(uint64_t mutex_ea)
{
	struct mars_mutex *mutex = mars_ea_to_ptr(mutex_ea);
	struct mars_mutex_status status;
	uint32_t value;

	if (!mutex_ea)
		return MARS_ERROR_NULL;
	if (mutex->status.lock != MARS_MUTEX_LOCKED)
		return MARS_ERROR_STATE;

	__lwsync();

	do {
		value = __lwarx(&mutex->status);
		status = *(struct mars_mutex_status *)&value;
		status.lock = MARS_MUTEX_UNLOCKED;
		value = *(uint32_t *)&status;
	} while (!__stwcx(&mutex->status, value));

	return MARS_SUCCESS;
}

int mars_mutex_lock_get(uint64_t mutex_ea, struct mars_mutex *mutex)
{
#ifdef MARS_ENABLE_DISCRETE_SHARED_MEMORY
	int ret;
	ret = mars_mutex_lock(mutex_ea);
	if (ret != MARS_SUCCESS)
		return ret;
	mars_ea_get(mutex_ea, mutex, sizeof(struct mars_mutex));
	return MARS_SUCCESS;
#else /* !MARS_ENABLE_DISCRETE_SHARED_MEMORY */
	(void)mutex; /* ignored */
	return mars_mutex_lock(mutex_ea);
#endif /* !MARS_ENABLE_DISCRETE_SHARED_MEMORY */
}

int mars_mutex_unlock_put(uint64_t mutex_ea, struct mars_mutex *mutex)
{
#ifdef MARS_ENABLE_DISCRETE_SHARED_MEMORY
	int ret;
	mars_ea_put(
		mutex_ea + offsetof(struct mars_mutex, pad),
		mutex->pad, sizeof(mutex->pad));
	ret = mars_mutex_unlock(mutex_ea);
	if (ret == MARS_SUCCESS)
		mutex->status.lock = MARS_MUTEX_UNLOCKED;
	return ret;
#else /* !MARS_ENABLE_DISCRETE_SHARED_MEMORY */
	(void)mutex; /* ignored */
	return mars_mutex_unlock(mutex_ea);
#endif /* !MARS_ENABLE_DISCRETE_SHARED_MEMORY */
}
