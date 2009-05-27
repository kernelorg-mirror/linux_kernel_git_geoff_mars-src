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
test_classes = TFP TFN TPF TST
extra_classes = TTF

ifneq ($(MARS_SRC),)
test_classes := TFI TPI $(test_classes)
else
extra_classes += TFI TPI
endif

include $(top_srcdir)/scripts/config.mk

.PHONY: all build check distdir
.PHONY: mostlyclean clean distclean maintainer-clean clean-top

all: build

build:
	@for d in $(test_classes); do $(MAKE) -C $$d all || exit 1; done

check:
	@$(top_srcdir)/scripts/run_classes.sh $(test_classes)

distdir: distclean
	mkdir -p $(distdir)
	( cd $(top_srcdir) && \
		find . -name '.[^.]*' -prune -false -o \
			-type f ! -name '.[^.]*' ! -name '*.log' ! -name '*~' ) | \
		tar cf - -T - | tar xf - -C $(distdir)

clean: clean-top
	-for d in $(test_classes) $(extra_classes); do $(MAKE) -s -C $$d clean; done

clean-top:
	-rm -f .stamp*

distclean: clean-top
	-rm -f *~ scripts/*~ include/*/*~ check.log
	-for d in $(test_classes) $(extra_classes); do $(MAKE) -s -C $$d distclean; done

mostlyclean: clean

maintainer-clean: distclean

.PHONY: install install-data install-exec uninstall installdirs installcheck
.PHONY: install-dvi install-html install-info install-ps install-pdf
.PHONY: dvi html info ps pdf
.PHONY: tags ctags

install install-data install-exec uninstall installdirs installcheck:
install-dvi install-html install-info install-ps install-pdf:
dvi html info ps pdf:
tags ctags:

# EOF
