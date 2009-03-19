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

MARS_KERNEL = ${top_builddir}/../mpu/kernel/mars_kernel

if DEBUG
 extra_cppflags += "-DDEBUG"
else
 extra_cppflags += "-DNDEBUG"
endif

if MARS_PLATFORM_CELL
MARS_PLATFORM_SPECIFIC_SOURCES = \
	callback_cell.c \
	cond_cell.c \
	ea_cell.c \
	host_mutex_linux.c \
	mpu_cell.c \
	mutex_cell.c
endif

if MARS_PLATFORM_SPURSENGINE
endif

MAINTAINERCLEANFILES = Makefile.in

pkginclude_HEADERS = \
	$(srcdir)/../../../include/common/mars/callback_types.h \
	$(srcdir)/../../../include/common/mars/error.h \
	$(srcdir)/../../../include/common/mars/mutex_types.h \
	$(srcdir)/../../../include/common/mars/workload_types.h \
	$(srcdir)/../../../include/host/mars/base.h \
	$(srcdir)/../../../include/host/mars/context.h \
	$(srcdir)/../../../include/host/mars/mutex.h \
	$(srcdir)/../../../include/host/mars/workload_queue.h

nodist_pkginclude_HEADERS = \
	$(builddir)/../../../include/host/mars/base_features.h

AM_CPPFLAGS = \
	$(extra_cppflags) \
	-I$(srcdir)/../../../include/common \
	-I$(srcdir)/../../../include/host \
	-I$(srcdir)/../../../src/common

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

lib_LTLIBRARIES = libmars_base.la

libmars_base_la_SOURCES = \
	$(srcdir)/../../../src/common/*.h \
	${MARS_PLATFORM_SPECIFIC_SOURCES} \
	alloc.c \
	context.c \
	context_internal.h \
	numa_internal.h \
	shared_context.c \
	workload_queue.c

nodist_libmars_base_la_SOURCES = \
	mars_kernel.c

mars_kernel.c: ${MARS_KERNEL}
	echo '__attribute__((aligned(128))) const unsigned char mars_kernel_entry[] = {' > $@.tmp
	od -v -A n -t x1 ${MARS_KERNEL} | \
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

libmars_base_la_LDFLAGS = \
	-version-info 1:0:0 \
	-Wl,-Map -Wl,$@.map -Wl,--cref

BUILT_SOURCES = mars_kernel.c

CLEANFILES = mars_kernel.c *.eo *.map
