## Makefile
#
#  Copyright 2008 Sony Corporation of America
#
#
#  Permission is hereby granted, free of charge, to any person obtaining a copy
#  of this software and associated documentation files (the "Software"), to deal
#  in the Software without restriction, including without limitation the rights
#  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
#  copies of the Software, and to permit persons to whom the Software is
#  furnished to do so, subject to the following conditions:
#
#  The above copyright notice and this permission notice shall be included in
#  all copies or substantial portions of the Software.
#
#  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
#  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
#  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
#  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
#  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
#  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
#  THE SOFTWARE.
#

sample = compare
sample_objs = host.c mpu_task_libmars.eo mpu_task_libspe2.eo

all: $(sample)
	rm mpu_task_libspe2.spu_o  mpu_task_libspe2.spu

mpu_task_libspe2.spu_o: mpu_task_libspe2.c
	$(SPU_CC) $(SPU_CFLAGS) -c -o mpu_task_libspe2.spu_o mpu_task_libspe2.c

mpu_task_libspe2.spu: mpu_task_libspe2.spu_o
	$(SPU_CC) $(SPU_CFLAGS) -o mpu_task_libspe2.spu mpu_task_libspe2.spu_o

mpu_task_libspe2.eo: mpu_task_libspe2.spu
	$(PPU_EMBEDSPU) $(PPU_CFLAGS) mpu_task_libspe2_prog mpu_task_libspe2.spu mpu_task_libspe2.eo

include ../config.mk
include ../rules.mk
