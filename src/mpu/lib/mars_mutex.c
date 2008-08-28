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

#include <spu_mfcio.h>

#include "mars/mars_mutex.h"
#include "mars/mars_dma.h"
#include "mars/mars_error.h"
#include "mars/mars_debug.h"

static struct mars_mutex mutex;

int mars_mutex_initialize(uint64_t mutex_ea)
{
	MARS_CHECK_RET(mutex_ea, MARS_ERROR_NULL);
	MARS_CHECK_RET((mutex_ea & MARS_MUTEX_ALIGN_MASK) == 0,
			MARS_ERROR_ALIGN);

	mutex.lock = MARS_MUTEX_UNLOCKED;

	mars_dma_put_and_wait(&mutex, mutex_ea, sizeof(struct mars_mutex),
		MARS_DMA_TAG);

	return MARS_SUCCESS;
}

int mars_mutex_lock(uint64_t mutex_ea)
{
	return mars_mutex_lock_get(mutex_ea, &mutex);
}

int mars_mutex_unlock(uint64_t mutex_ea)
{
	return mars_mutex_unlock_put(mutex_ea, &mutex);
}

int mars_mutex_lock_get(uint64_t mutex_ea, struct mars_mutex *mutex)
{
	MARS_CHECK_RET(mutex_ea, MARS_ERROR_NULL);
	MARS_CHECK_RET(mutex, MARS_ERROR_NULL);
	MARS_CHECK_RET((mutex_ea & MARS_MUTEX_ALIGN_MASK) == 0,
			MARS_ERROR_ALIGN);
	MARS_CHECK_RET(((uintptr_t)mutex & MARS_MUTEX_ALIGN_MASK) == 0,
			MARS_ERROR_ALIGN);

	int status, mask;

	/* save event mask */
	mask = spu_read_event_mask();

	/* set event mask for the lost event */
	spu_write_event_mask(MFC_LLR_LOST_EVENT);

	do {
		mfc_getllar(mutex, mutex_ea, 0, 0);
		mfc_read_atomic_status();

		if (mutex->lock == MARS_MUTEX_LOCKED) {
			spu_read_event_status();
			spu_write_event_ack(MFC_LLR_LOST_EVENT);
			status = MFC_PUTLLC_STATUS;
		} else {
			mutex->lock = MARS_MUTEX_LOCKED;
			mfc_putllc(mutex, mutex_ea, 0, 0);
			status = mfc_read_atomic_status() & MFC_PUTLLC_STATUS;
		}
	} while (status);

	/* restore event mask */
	spu_write_event_mask(mask);

	/* clear any remnant lost event */
	spu_write_event_ack(MFC_LLR_LOST_EVENT);

	return MARS_SUCCESS;
}

int mars_mutex_unlock_put(uint64_t mutex_ea, struct mars_mutex *mutex)
{
	MARS_CHECK_RET(mutex_ea, MARS_ERROR_NULL);
	MARS_CHECK_RET(mutex, MARS_ERROR_NULL);
	MARS_CHECK_RET((mutex_ea & MARS_MUTEX_ALIGN_MASK) == 0,
			MARS_ERROR_ALIGN);
	MARS_CHECK_RET(((uintptr_t)mutex & MARS_MUTEX_ALIGN_MASK) == 0,
			MARS_ERROR_ALIGN);
	MARS_CHECK_RET(mutex->lock == MARS_MUTEX_LOCKED, MARS_ERROR_STATE);

	mutex->lock = MARS_MUTEX_UNLOCKED;

	mars_dma_put_and_wait(mutex, mutex_ea, sizeof(struct mars_mutex),
		MARS_DMA_TAG);

	return MARS_SUCCESS;
}
