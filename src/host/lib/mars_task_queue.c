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

#include <sched.h>

#include "mars/mars_task_queue.h"
#include "mars/mars_workload_queue.h"
#include "mars/mars.h"
#include "mars/mars_mutex.h"
#include "mars/mars_error.h"
#include "mars/mars_debug.h"

int mars_task_queue_initialize(struct mars_context *mars,
				struct mars_task_queue *queue,
				void *buffer,
				uint32_t size,
				uint32_t depth,
				uint8_t direction)
{
	MARS_CHECK_RET(mars, MARS_ERROR_NULL);
	MARS_CHECK_RET(queue, MARS_ERROR_NULL);
	MARS_CHECK_RET(buffer, MARS_ERROR_NULL);
	MARS_CHECK_RET(((uintptr_t)queue & MARS_TASK_QUEUE_ALIGN_MASK) == 0,
			MARS_ERROR_ALIGN);
	MARS_CHECK_RET(((uintptr_t)buffer & MARS_TASK_QUEUE_BUFFER_ALIGN_MASK)
			== 0, MARS_ERROR_ALIGN);
	MARS_CHECK_RET((size & MARS_TASK_QUEUE_ENTRY_SIZE_MASK) == 0 &&
			size <= MARS_TASK_QUEUE_ENTRY_SIZE_MAX,
			MARS_ERROR_PARAMS);
	MARS_CHECK_RET(direction == MARS_TASK_QUEUE_HOST_TO_MPU ||
			direction == MARS_TASK_QUEUE_MPU_TO_HOST ||
			direction == MARS_TASK_QUEUE_MPU_TO_MPU,
			MARS_ERROR_PARAMS);

	mars_mutex_initialize((struct mars_mutex *)queue);
	mars_mutex_lock((struct mars_mutex *)queue);

	queue->mars_context_ea = (uint64_t)(uintptr_t)mars;
	queue->buffer_ea = (uint64_t)(uintptr_t)buffer;
	queue->push_ea = queue->buffer_ea;
	queue->pop_ea = queue->buffer_ea;
	queue->size = size;
	queue->depth = depth;
	queue->direction = direction;
	queue->count = 0;
	queue->push_wait_count = 0;
	queue->pop_wait_count = 0;

	mars_mutex_unlock((struct mars_mutex *)queue);

	return MARS_SUCCESS;
}

int mars_task_queue_count(struct mars_task_queue *queue, uint32_t *count)
{
	MARS_CHECK_RET(queue, MARS_ERROR_NULL);
	MARS_CHECK_RET(count, MARS_ERROR_NULL);
	MARS_CHECK_RET(((uintptr_t)queue & MARS_TASK_QUEUE_ALIGN_MASK) == 0,
			MARS_ERROR_ALIGN);

	mars_mutex_lock((struct mars_mutex *)queue);

	/* return current items in queue */
	*count = queue->count;

	mars_mutex_unlock((struct mars_mutex *)queue);

	return MARS_SUCCESS;
}

int mars_task_queue_clear(struct mars_task_queue *queue)
{
	MARS_CHECK_RET(queue, MARS_ERROR_NULL);
	MARS_CHECK_RET(((uintptr_t)queue & MARS_TASK_QUEUE_ALIGN_MASK) == 0,
			MARS_ERROR_ALIGN);

	int i;
	struct mars_context *mars =
			(struct mars_context *)queue->mars_context_ea;

	mars_mutex_lock((struct mars_mutex *)queue);

	/* clear the queue count and push/pop ea */
	queue->count = 0;
	queue->push_ea = queue->buffer_ea;
	queue->pop_ea = queue->buffer_ea;

	/* signal all waiting tasks that queue is ready for push */
	for (i = 0; i < queue->push_wait_count; i++)
		workload_queue_signal_send(
			mars->workload_queue, queue->push_wait_id[0]);

	/* flush all ids from push wait list */
	queue->push_wait_count = 0;

	mars_mutex_unlock((struct mars_mutex *)queue);

	return MARS_SUCCESS;
}

static void push_update(struct mars_task_queue *queue)
{
	struct mars_context *mars =
			(struct mars_context *)queue->mars_context_ea;

	/* increment queue count */
	queue->count++;

	/* increment queue push ea */
	queue->push_ea += queue->size;

	/* wrap to front of queue if necessary */
	if (queue->push_ea == queue->buffer_ea + (queue->size * queue->depth))
		queue->push_ea = queue->buffer_ea;

	/* signal waiting task that queue is ready for pop */
	if (queue->pop_wait_count) {
		/* signal waiting task */
		workload_queue_signal_send(mars->workload_queue,
			queue->pop_wait_id[0]);

		/* flush id from pop wait list */
		queue->pop_wait_count--;
		memmove(&queue->pop_wait_id[0], &queue->pop_wait_id[1],
			sizeof(uint16_t) * queue->pop_wait_count);
	}
}

static int push(struct mars_task_queue *queue, const void *data, int try)
{
	MARS_CHECK_RET(queue, MARS_ERROR_NULL);
	MARS_CHECK_RET(((uintptr_t)queue & MARS_TASK_QUEUE_ALIGN_MASK) == 0,
			MARS_ERROR_ALIGN);
	MARS_CHECK_RET(queue->direction == MARS_TASK_EVENT_FLAG_HOST_TO_MPU,
			MARS_ERROR_STATE);

	do {
		/* wait until queue is not full */
		while (queue->count == queue->depth) {
			/* only try so return busy */
			if (try)
				return MARS_ERROR_BUSY;

			sched_yield();
		}

		mars_mutex_lock((struct mars_mutex *)queue);

		/* check condition again after locking mutex */
		if (queue->count < queue->depth) {
			/* copy data into queue */
			memcpy((void *)queue->push_ea, data, queue->size);

			/* update queue data */
			push_update(queue);

			mars_mutex_unlock((struct mars_mutex *)queue);

			return MARS_SUCCESS;
		}

		mars_mutex_unlock((struct mars_mutex *)queue);

		/* only try so return busy */
		if (try)
			return MARS_ERROR_BUSY;
	} while (1);
}

int mars_task_queue_push(struct mars_task_queue *queue, const void *data)
{
	return push(queue, data, 0);
}

int mars_task_queue_try_push(struct mars_task_queue *queue, const void *data)
{
	return push(queue, data, 1);
}

static void pop_update(struct mars_task_queue *queue)
{
	struct mars_context *mars =
			(struct mars_context *)queue->mars_context_ea;

	/* decrement queue count */
	queue->count--;

	/* increment queue pop ea */
	queue->pop_ea += queue->size;

	/* wrap to front of queue if necessary */
	if (queue->pop_ea == queue->buffer_ea + (queue->size * queue->depth))
		queue->pop_ea = queue->buffer_ea;

	/* signal waiting task that queue is ready for push */
	if (queue->push_wait_count) {
		/* signal waiting task */
		workload_queue_signal_send(mars->workload_queue,
			queue->push_wait_id[0]);

		/* flush id from push wait list */
		queue->push_wait_count--;
		memmove(&queue->push_wait_id[0], &queue->push_wait_id[1],
			sizeof(uint16_t) * queue->push_wait_count);
	}
}

static int pop(struct mars_task_queue *queue, void *data, int peek, int try)
{
	MARS_CHECK_RET(queue, MARS_ERROR_NULL);
	MARS_CHECK_RET(((uintptr_t)queue & MARS_TASK_QUEUE_ALIGN_MASK) == 0,
			MARS_ERROR_ALIGN);
	MARS_CHECK_RET(queue->direction == MARS_TASK_EVENT_FLAG_MPU_TO_HOST,
			MARS_ERROR_STATE);

	do {
		/* wait until queue has data */
		while (!queue->count) {
			/* only try so return busy */
			if (try)
				return MARS_ERROR_BUSY;

			sched_yield();
		}

		mars_mutex_lock((struct mars_mutex *)queue);

		/* check condition again after locking mutex */
		if (queue->count) {
			/* copy data from queue */
			memcpy(data, (void *)queue->pop_ea, queue->size);

			/* only peek so return without removing data entry */
			if (peek) {
				mars_mutex_unlock((struct mars_mutex *)queue);
				return MARS_SUCCESS;
			}

			/* update queue data */
			pop_update(queue);

			mars_mutex_unlock((struct mars_mutex *)queue);

			return MARS_SUCCESS;
		}

		mars_mutex_unlock((struct mars_mutex *)queue);

		/* only try so return busy */
		if (try)
			return MARS_ERROR_BUSY;
	} while (1);
}

int mars_task_queue_pop(struct mars_task_queue *queue, void *data)
{
	return pop(queue, data, 0, 0);
}

int mars_task_queue_try_pop(struct mars_task_queue *queue, void *data)
{
	return pop(queue, data, 0, 1);
}

int mars_task_queue_peek(struct mars_task_queue *queue, void *data)
{
	return pop(queue, data, 1, 0);
}

int mars_task_queue_try_peek(struct mars_task_queue *queue, void *data)
{
	return pop(queue, data, 1, 1);
}
