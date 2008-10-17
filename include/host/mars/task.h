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

#ifndef MARS_TASK_H
#define MARS_TASK_H

/**
 * \file
 * \ingroup group_mars_task
 * \brief [host] MARS Task API
 */

#include <mars/task_barrier.h>
#include <mars/task_event_flag.h>
#include <mars/task_queue.h>
#include <mars/task_semaphore.h>
#include <mars/task_signal.h>
#include <mars/task_types.h>


#if defined(__cplusplus)
extern "C" {
#endif

/**
 * \ingroup group_mars_task
 * \brief [host] Creates a MARS task.
 *
 * This function creates a single task and adds it the MARS context's
 * workload queue.
 * Upon success, a valid task id will be returned.
 * You must call \ref mars_task_schedule in order for it to be scheduled for
 * execution by the kernel.
 * The task is in the finished state upon creation and may be destroyed by
 * \ref mars_task_destroy without ever being scheduled for execution.
 *
 * When creating a MARS task, you must specify its parameters:
 * \n
 * - \e name: The name is optional, but if specified to other than NULL its
 *	length must not exceed \ref MARS_TASK_NAME_LEN_MAX.
 * \n \n
 * - \e elf_image: The address of MPU program elf image in host storage that
 *	will be to be run by this task.
 * \n \n
 * - \e save_units: A list of structures defining the areas of MPU storage to
 *	save and restore during a task context switch.
 *
 *	If NULL is specified, then no context save area will be allocated for
 *	the task and therefore the task must be a run-complete task.
 *	A run-complete task will run and occupy an MPU until it has completed
 *	running and exits.
 *	A run-complete task cannot context switch, and therefore cannot call
 *	functions that will enter that task into a wait state.
 *
 *	If MARS_TASK_CONTEXT_SAVE_ALL is specified, the maximum size context
 *	save area will be allocated and all of the MPU storage not occuppied
 *	by the MARS kernel will be saved and restored.
 *	This will guarantee all necessary areas of the task context will be
 *	saved and restored during a context switch.
 *	However, this also may not be the most efficient, since areas of MPU
 *	storage not needed by the task may be saved and restored.
 *
 *	For maximum efficiency, the user should initialize a static list of
 *	\ref struct mars_task_context_save_unit that define each memory areas
 *	to save and restore during a task context switch.
 *	The user can specify as many save units as desired, but the
 *	responsibility of efficiency will be left up to the user.
 *	The last unit structure's 'size' member should be 0 to specify the end
 *	of the save unit list.
 *
 * \param[in] mars		- pointer to MARS context
 * \param[out] id		- address of pointer to task id instance
 * \param[in] name		- name of task
 * \param[in] elf_image		- address of MPU program elf image
 * \param[in] context_save_unit	- pointer to list of context save units
 * \return
 *	MARS_SUCCESS		- successfully created MARS task
 * \n	MARS_ERROR_NULL		- null pointer specified
 * \n	MARS_ERROR_PARAMS	- bad task params specified
 * \n	MARS_ERROR_MEMORY	- not enough memory
 * \n	MARS_ERROR_LIMIT	- task queue is currently full
 */
int mars_task_create(struct mars_context *mars,
		struct mars_task_id *id,
		const char *name,
		const void *elf_image,
		const struct mars_task_context_save_unit *context_save_unit);

/**
 * \ingroup group_mars_task
 * \brief [host] Destroys a MARS task.
 *
 * This function destroys a task created by \ref mars_task_create.
 * The task will only be destroyed if the task is in the finished state.
 * Once this function returns successfully and the task is destroyed, the task
 * id is no longer valid.
 * To guarantee the task has finished before calling this function, you should
 * wait for task completion by calling \ref mars_task_wait or
 * \ref mars_task_try_wait.
 *
 * \param[in] id		- pointer to task id instance
 * \return
 *	MARS_SUCCESS		- successfully destroyed MARS task
 * \n	MARS_ERROR_NULL		- null pointer specified
 * \n	MARS_ERROR_PARAMS	- bad task id specified
 * \n	MARS_ERROR_STATE	- task is in an invalid state
 */
int mars_task_destroy(struct mars_task_id *id);

/**
 * \ingroup group_mars_task
 * \brief [host] Schedules a MARS task for execution.
 *
 * This function schedules the task specified for execution.
 * The actual time of execution is determined by the scheduler.
 * Once the task is scheduled for execution by this function, it may not be
 * scheduled for execution until previous execution has finished.
 * You can wait for task completion by calling \ref mars_task_wait or
 * \ref mars_task_try_wait.
 *
 * - \e args: The task args (\ref mars_task_args) are optional, and only need
 *      to be passed in if the task executable expects it. If you specify NULL
 *      the task args passed into the task executable's main function will not
 *      be initialized.
 * \n \n
 * - \e priority: This is the priority of the task between 0 to 255, 0 being
 *      the lowest priority and 255 being the highest priority. Tasks with
 *      higher priority will be prioritized during scheduling if both tasks are
 *      ready to run at the time of scheduling.
 *
 * \param[out] id		- pointer to task id instance
 * \param[in] args		- pointer to task args to pass into task main
 * \param[in] priority		- priority of scheduling for the task
 * \return
 *	MARS_SUCCESS		- successfully scheduled MARS task for execution
 * \n	MARS_ERROR_NULL		- null pointer specified
 * \n	MARS_ERROR_PARAMS	- bad task id specified
 * \n	MARS_ERROR_STATE	- task is in an invalid state
 */
int mars_task_schedule(struct mars_task_id *id, struct mars_task_args *args,
			uint8_t priority);

/**
 * \ingroup group_mars_task
 * \brief [host] Waits for task completion. (Blocking)
 *
 * This function will block until the scheduled task specified is finished.
 *
 * \param[in] id		- pointer to task id instance
 * \param[in] exit_code		- pointer to variable to store task exit code
 * \return
 *	MARS_SUCCESS		- task execution finished
 * \n	MARS_ERROR_NULL		- null pointer specified
 * \n	MARS_ERROR_PARAMS	- bad task id specified
 * \n	MARS_ERROR_STATE	- task is in an invalid state
 */
int mars_task_wait(struct mars_task_id *id, int32_t *exit_code);

/**
 * \ingroup group_mars_task
 * \brief [host] Waits for a task completion. (Non-Blocking)
 *
 * This function will check whether the scheduled task specified is finished
 * or not and return immediately without blocking.
 *
 * \param[in] id		- pointer to task id instance
 * \param[in] exit_code		- pointer to variable to store task exit code
 * \return
 *	MARS_SUCCESS		- task execution finished
 * \n	MARS_ERROR_NULL		- null pointer specified
 * \n	MARS_ERROR_PARAMS	- bad task id specified
 * \n	MARS_ERROR_STATE	- task is in an invalid state
 * \n	MARS_ERROR_BUSY		- task has not yet finished execution
 */
int mars_task_try_wait(struct mars_task_id *id, int32_t *exit_code);

#if defined(__cplusplus)
}
#endif

#endif
