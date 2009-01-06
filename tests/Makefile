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

top_srcdir = .
test_classes = TFP
extra_classes = TFI TTF

include $(top_srcdir)/scripts/config.mk

.PHONY: all build check clean distclean clean-top

all: build

build:
	@for d in $(test_classes); do $(MAKE) -C $$d all || exit 1; done

check:
	@$(top_srcdir)/scripts/run_classes.sh $(test_classes)

clean: clean-top
	-for d in $(test_classes) $(extra_classes); do $(MAKE) -s -C $$d clean; done

clean-top:
	-rm -f .stamp*

distclean: clean-top
	-rm -f *~ scripts/*~ include/*/*~ check.log
	-for d in $(test_classes) $(extra_classes); do $(MAKE) -s -C $$d distclean; done

# EOF
