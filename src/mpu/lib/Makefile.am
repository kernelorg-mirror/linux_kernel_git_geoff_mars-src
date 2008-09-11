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

extra_cppflags =
extra_cflags =
extra_ldflags =

if DEBUG
 extra_cppflags += "-DDEBUG"
else
 extra_cppflags += "-DNDEBUG"
endif

if MARS_PLATFORM_CELL
endif

if MARS_PLATFORM_SPURSENGINE
endif

MAINTAINERCLEANFILES = Makefile.in

pkginclude_HEADERS = \
	$(srcdir)/../../../include/common/mars/mars_error.h \
	$(srcdir)/../../../include/common/mars/mars_mutex_types.h \
	$(srcdir)/../../../include/common/mars/mars_task_types.h \
	$(srcdir)/../../../include/common/mars/mars_task_barrier_types.h \
	$(srcdir)/../../../include/common/mars/mars_task_event_flag_types.h \
	$(srcdir)/../../../include/common/mars/mars_task_queue_types.h \
	$(srcdir)/../../../include/common/mars/mars_task_semaphore_types.h \
	$(srcdir)/../../../include/mpu/mars/mars.h \
	$(srcdir)/../../../include/mpu/mars/mars_mutex.h \
	$(srcdir)/../../../include/mpu/mars/mars_task.h \
	$(srcdir)/../../../include/mpu/mars/mars_task_barrier.h \
	$(srcdir)/../../../include/mpu/mars/mars_task_event_flag.h \
	$(srcdir)/../../../include/mpu/mars/mars_task_queue.h \
	$(srcdir)/../../../include/mpu/mars/mars_task_semaphore.h \
	$(srcdir)/../../../include/mpu/mars/mars_task_signal.h

EXTRA_DIST = \
	$(srcdir)/../../../include/mpu/mars/mars_dma.h \
	$(srcdir)/../../../include/mpu/mars/mars_timer.h

AM_CPPFLAGS = \
	$(extra_cppflags) \
	-I$(srcdir)/../../../include/mpu \
	-I$(srcdir)/../../../include/common

AM_CFLAGS = \
	-W \
	-Wall \
	-Wunused \
	-Winline \
	-Wredundant-decls \
	-Wstrict-prototypes \
	-Wmissing-prototypes \
	-Wmissing-declarations

lib_LIBRARIES = libmars.a

libmars_a_SOURCES = \
	mars_entry.S \
	mars_mutex.c \
	mars_syscalls.c \
	mars_task.c \
	mars_task_barrier.c \
	mars_task_event_flag.c \
	mars_task_queue.c \
	mars_task_semaphore.c \
	mars_task_signal.c
