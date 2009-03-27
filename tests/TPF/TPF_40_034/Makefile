#
# Copyright 2008 Sony Corporation
#
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
#
#DEFS_CFLAGS+=-DQUEUE_EMPTY
EXTRA_LDFLAGS=-lm
INCLUDE_CFLAGS+= -I./
MPU_INCLUDE_CFLAGS+= -I./

top_srcdir = ../..
test_objs = host.o mpu1.task_eo mpu2.task_eo mpu3.task_eo \
                   mpu4.task_eo mpu5.task_eo mpu6.task_eo
timeout = 120

include $(top_srcdir)/scripts/config.mk
include $(top_srcdir)/scripts/rules_item.mk
include $(top_srcdir)/scripts/rules_tpf.mk

host.o: common.h
mpu1.task_o: common.h
mpu2.task_o: common.h
mpu3.task_o: common.h
mpu4.task_o: common.h
mpu5.task_o: common.h
mpu6.task_o: common.h



