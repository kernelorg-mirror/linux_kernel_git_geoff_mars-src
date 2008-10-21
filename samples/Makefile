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

SUBDIRS = \
	barrier \
	compare \
	event_flag \
	exit_code \
	grayscale \
	hello \
	mandelbrot \
	mutex \
	partial_context_save \
	priority \
	queue \
	schedule \
	semaphore \
	signal \
	yield

VERSION = `cat VERSION`

.PHONY: all clean test dist dist-clean

all:
	@for dir in $(SUBDIRS); do $(MAKE) -C $$dir all || exit 1; done

clean:
	@for dir in $(SUBDIRS); do $(MAKE) -C $$dir clean || exit 1; done

check: all
	@for dir in $(SUBDIRS); do $(MAKE) -C $$dir check || exit 1; done

	@echo "==================================="
	@echo "All samples completed successfully!"
	@echo "==================================="

dist: dist-clean
	@if [ -f VERSION ]; then \
		echo "VERSION =" $(VERSION); \
	else \
		echo "No VERSION file found!"; \
		exit 1; \
	fi

	@tar cvzf /tmp/mars-samples-$(VERSION).tar.gz ../mars-samples --exclude=.gitignore
	@mv /tmp/mars-samples-$(VERSION).tar.gz .

dist-clean: clean
	@rm -f mars-samples-$(VERSION).tar.gz
