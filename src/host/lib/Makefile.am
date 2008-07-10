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

lib_LTLIBRARIES = libmars.la

libmars_la_CPPFLAGS = \
	-I$(srcdir)/../../../include/host \
	-I$(srcdir)/../../../include/common

libmars_la_CFLAGS = \
	$(HOST_FLAGS)
	-Wall \
	-Wunused \
	-Winline \
	-Wredundant-decls \
	-Wstrict-prototypes \
	-Wmissing-prototypes \
	-Wmissing-declarations

# version-info rules (current:revision:age):
# * If the library source code has changed since the last release, then
#   increment revision.
# * If any interfaces have been added, removed, or changed since the
#   last release, then increment current and set revision to 0.
# * If any interfaces have been added since the last release, then
#   increment age.
# * If any interfaces have been removed since the last release, then
#   set age to 0.

libmars_la_LDFLAGS = \
	-version-info 0:0:0 \
	-Wl,../../mpu/kernel/mars_kernel.eo

libmars_la_SOURCES = \
	mars.c \
	mars_elf.c \
	mars_mutex.c \
	mars_workload_queue.c \
	mars_task.c \
	mars_task_barrier.c \
	mars_task_event_flag.c \
	mars_task_queue.c \
	mars_task_semaphore.c \
	mars_task_signal.c
