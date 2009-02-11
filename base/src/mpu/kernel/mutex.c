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

#include <stdint.h>
#include <spu_mfcio.h>

#include "mars/error.h"
#include "mars/mutex_types.h"

#include "kernel_internal_types.h"

static struct mars_mutex mutex_buffer;

int mutex_lock_get(uint64_t mutex_ea, struct mars_mutex *mutex)
{
	int status, mask, done = 0;
	uint8_t id = 0;

	/* check function params */
	if (!mutex_ea)
		return MARS_ERROR_NULL;
	if (!mutex)
		return MARS_ERROR_NULL;
	if (mutex_ea & MARS_MUTEX_ALIGN_MASK)
		return MARS_ERROR_ALIGN;
	if ((uintptr_t)mutex & MARS_MUTEX_ALIGN_MASK)
		return MARS_ERROR_ALIGN;

	/* save event mask */
	mask = spu_read_event_mask();

	/* set event mask for the lost event */
	spu_write_event_mask(MFC_LLR_LOST_EVENT);

	/* update waiting state */
	do {
		mfc_getllar(mutex, mutex_ea, 0, 0);
		mfc_read_atomic_status();

		if (mutex->status.lock == MARS_MUTEX_UNLOCKED &&
		    mutex->status.current_id == mutex->status.next_id) {
			/* no other thread waiting for mutex so get lock now */
			mutex->status.lock = MARS_MUTEX_LOCKED;
			done = 1;
		}
		else {
			/* otherwise update waiting state */
			id = mutex->status.next_id++;
			done = 0;
		}

		spu_dsync();
		mfc_putllc(mutex, mutex_ea, 0, 0);
		status = mfc_read_atomic_status() & MFC_PUTLLC_STATUS;
	} while (status);

	while (!done) {
		mfc_getllar(mutex, mutex_ea, 0, 0);
		mfc_read_atomic_status();

		if (mutex->status.lock == MARS_MUTEX_LOCKED ||
		    mutex->status.current_id != id) {
			/* wait until mutex is released */
			spu_read_event_status();
			spu_write_event_ack(MFC_LLR_LOST_EVENT);
		}
		else {
			/* get lock */
			mutex->status.lock = MARS_MUTEX_LOCKED;
			mutex->status.current_id++;

			spu_dsync();
			mfc_putllc(mutex, mutex_ea, 0, 0);
			done = !(mfc_read_atomic_status() & MFC_PUTLLC_STATUS);
		}
	}

	/* restore event mask */
	spu_write_event_mask(mask);

	/* clear any remnant lost event */
	spu_write_event_ack(MFC_LLR_LOST_EVENT);

	return MARS_SUCCESS;
}

int mutex_unlock_put(uint64_t mutex_ea, struct mars_mutex *mutex)
{
	int status, mask;

	/* check function params */
	if (!mutex_ea)
		return MARS_ERROR_NULL;
	if (!mutex)
		return MARS_ERROR_NULL;
	if (mutex_ea & MARS_MUTEX_ALIGN_MASK)
		return MARS_ERROR_ALIGN;
	if ((uintptr_t)mutex & MARS_MUTEX_ALIGN_MASK)
		return MARS_ERROR_ALIGN;
	if (mutex->status.lock != MARS_MUTEX_LOCKED)
		return MARS_ERROR_STATE;

	mfc_sync(0);

	/* save event mask */
	mask = spu_read_event_mask();

	/* set event mask for the lost event */
	spu_write_event_mask(MFC_LLR_LOST_EVENT);

	do {
		mfc_getllar(&mutex_buffer, mutex_ea, 0, 0);
		mfc_read_atomic_status();

		mutex->status = mutex_buffer.status;
		mutex->status.lock = MARS_MUTEX_UNLOCKED;

		spu_dsync();
		mfc_putllc(mutex, mutex_ea, 0, 0);
		status = mfc_read_atomic_status() & MFC_PUTLLC_STATUS;
	} while (status);

	/* restore event mask */
	spu_write_event_mask(mask);

	/* clear any remnant lost event */
	spu_write_event_ack(MFC_LLR_LOST_EVENT);

	return MARS_SUCCESS;
}
