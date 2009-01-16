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

MARS_TASK_MODULE = ${top_builddir}/../mpu/module/mars_task_module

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
	$(srcdir)/../../../include/common/mars/task_barrier_types.h \
	$(srcdir)/../../../include/common/mars/task_event_flag_types.h \
	$(srcdir)/../../../include/common/mars/task_queue_types.h \
	$(srcdir)/../../../include/common/mars/task_semaphore_types.h \
	$(srcdir)/../../../include/common/mars/task_types.h \
	$(srcdir)/../../../include/host/mars/task.h \
	$(srcdir)/../../../include/host/mars/task_barrier.h \
	$(srcdir)/../../../include/host/mars/task_event_flag.h \
	$(srcdir)/../../../include/host/mars/task_queue.h \
	$(srcdir)/../../../include/host/mars/task_semaphore.h \
	$(srcdir)/../../../include/host/mars/task_signal.h

AM_CPPFLAGS = \
	$(extra_cppflags) \
	-I$(srcdir)/../../../include/common \
	-I$(srcdir)/../../../include/host \
	-I$(srcdir)/../../../src/common \
	-I$(builddir)/../../../../base/include/host \
	-I$(srcdir)/../../../../base/include/common \
	-I$(srcdir)/../../../../base/include/host

AM_CFLAGS = \
	$(extra_cflags) \
	-W \
	-Wall \
	-Wunused \
	-Winline \
	-Wredundant-decls \
	-Wstrict-prototypes \
	-Wmissing-prototypes \
	-Wmissing-declarations

AM_LDFLAGS = \
	$(extra_ldflags)

lib_LTLIBRARIES = libmars_task.la

libmars_task_la_SOURCES = \
	$(srcdir)/../../../src/common/*.h \
	task.c \
	task_barrier.c \
	task_event_flag.c \
	task_queue.c \
	task_semaphore.c \
	task_signal.c

nodist_libmars_task_la_SOURCES = \
	mars_task_module.c

mars_task_module.c: ${MARS_TASK_MODULE}
	echo '__attribute__((aligned(128))) const unsigned char mars_task_module_entry[] = {' > $@.tmp
	od -v -A n -t x1 ${MARS_TASK_MODULE} | \
		sed -e 's/  */,0x/g' -e 's/^,//' -e 's/ *$$/,/' >> $@.tmp
	echo '};' >> $@.tmp
	mv -f $@.tmp $@

# version-info rules (current:revision:age):
# * If the library source code has changed since the last release, and no
#   interfaces have been added, removed, or changed then increment revision.
# * If any interfaces have been added, removed, or changed since the
#   last release, then increment current and set revision to 0.
# * If any interfaces have been removed or changed since the last release, then
#   set age to 0, otherwise increment age

libmars_task_la_LDFLAGS = \
	-version-info 1:0:0 \
	-Wl,-L$(builddir)/../../../../base/src/host/lib/.libs \
	-Wl,-Map -Wl,$@.map -Wl,--cref \
	-Wl,-lmars_base

BUILT_SOURCES = mars_task_module.c

CLEANFILES = mars_task_module.c *.eo *.map
