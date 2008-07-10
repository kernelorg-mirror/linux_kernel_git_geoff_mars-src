## Makefile.am -- Process this file with automake to produce Makefile.in
#
#  Copyright 2008 Sony Corporation of America
#
#
#  Permission is hereby granted, free of charge, to any person obtaining
#  a copy of this Library and associated documentation files (the
#  "Library"), to deal in the Library without restriction, including
#  without limitation the rights to use, copy, modify, merge, publish,
#  distribute, sublicense, and/or sell copies of the Library, and to
#  permit persons to whom the Library is furnished to do so, subject to
#  the following conditions:
#
#   The above copyright notice and this permission notice shall be
#   included in all copies or substantial portions of the Library.
#
#   If you modify the Library, you may copy and distribute your modified
#   version of the Library in object code or as an executable provided
#   that you also do one of the following:
#
#    Accompany the modified version of the Library with the complete
#    corresponding machine-readable source code for the modified version
#    of the Library; or,
#
#    Accompany the modified version of the Library with a written offer
#    for a complete machine-readable copy of the corresponding source
#    code of the modified version of the Library.
#
#
#  THE LIBRARY IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
#  EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
#  MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
#  IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
#  CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
#  TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
#  LIBRARY OR THE USE OR OTHER DEALINGS IN THE LIBRARY.
#

MAINTAINERCLEANFILES = Makefile.in

hostdir = $(prefix)/include/mars
mpudir = $(prefix)/spu/include/mars

host_HEADERS = \
	common/mars/mars_error.h \
	common/mars/mars_mutex_types.h \
	common/mars/mars_task_types.h \
	common/mars/mars_task_barrier_types.h \
	common/mars/mars_task_event_flag_types.h \
	common/mars/mars_task_queue_types.h \
	common/mars/mars_task_semaphore_types.h \
	host/mars/mars.h \
	host/mars/mars_mutex.h \
	host/mars/mars_task.h \
	host/mars/mars_task_barrier.h \
	host/mars/mars_task_event_flag.h \
	host/mars/mars_task_queue.h \
	host/mars/mars_task_semaphore.h \
	host/mars/mars_task_signal.h

mpu_HEADERS = \
	common/mars/mars_error.h \
	common/mars/mars_mutex_types.h \
	common/mars/mars_task_types.h \
	common/mars/mars_task_barrier_types.h \
	common/mars/mars_task_event_flag_types.h \
	common/mars/mars_task_queue_types.h \
	common/mars/mars_task_semaphore_types.h \
	mpu/mars/mars.h \
	mpu/mars/mars_mutex.h \
	mpu/mars/mars_task.h \
	mpu/mars/mars_task_barrier.h \
	mpu/mars/mars_task_event_flag.h \
	mpu/mars/mars_task_queue.h \
	mpu/mars/mars_task_semaphore.h \
	mpu/mars/mars_task_signal.h

EXTRA_DIST = \
	common/mars/mars_debug.h \
	common/mars/mars_kernel_types.h \
	common/mars/mars_workload_types.h \
	host/mars/mars_atomic.h \
	host/mars/mars_elf.h \
	host/mars/mars_timer.h \
	host/mars/mars_workload_queue.h \
	mpu/mars/mars_atomic.h \
	mpu/mars/mars_dma.h \
	mpu/mars/mars_kernel.h \
	mpu/mars/mars_timer.h \
	mpu/mars/mars_syscalls.h
