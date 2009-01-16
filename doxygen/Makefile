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

VERSION		= build
PACKAGE		= mars-doxygen-$(VERSION)

MARS_SRC_DIR	= `cd .. && pwd`
MARS_BASE_DIR	= $(MARS_SRC_DIR)/base
MARS_TASK_DIR	= $(MARS_SRC_DIR)/task

DOXY_PACKAGE	= mars-docs-$(VERSION)
DOXY_LICENSE	= fdl.txt
DOXY_CONFIG	= $(DOXY_SRC_DIR)/Doxyfile
DOXY_HTML_DIR	= $(DOXY_PACKAGE)/html
DOXY_SRC_DIR	= src
DOXY_SRC_IMAGES	= `ls $(DOXY_SRC_DIR)/*.svg | sed 's,.svg,,g'`

RSVG_CONVERT	= rsvg-convert

.PHONY: all clean docs docs-dist docs-dist-clean dist dist-clean

all:	clean
	# Create build dir
	@mkdir $(DOXY_PACKAGE) $(DOXY_HTML_DIR)

	# Copy license file
	@cp $(DOXY_SRC_DIR)/$(DOXY_LICENSE) $(DOXY_PACKAGE)

	# Convert SVG images to PNG images
#	@for img in $(DOXY_SRC_IMAGES); \
#		do $(RSVG_CONVERT) -f png -o $$img.png $$img.svg || exit 1; \
#	done

	# Create doxygen doc
	@sed \
		-e s,@MARS_BASE_DIR@,$(MARS_BASE_DIR),g \
		-e s,@MARS_TASK_DIR@,$(MARS_TASK_DIR),g \
		-e s,@DOXY_SRC_DIR@,$(DOXY_SRC_DIR),g \
		-e s,@DOXY_HTML_DIR@,$(DOXY_HTML_DIR),g \
		$(DOXY_CONFIG).in > $(DOXY_CONFIG)
	@doxygen $(DOXY_CONFIG)

	# Remove generated files
	@rm $(DOXY_CONFIG)
#	@rm $(DOXY_SRC_DIR)/*.png

clean:
	@rm -rf $(DOXY_PACKAGE) $(DOXY_CONFIG)
#	$(DOXY_SRC_DIR)/*.png

docs: all

docs-clean: clean

docs-dist: docs-dist-clean all
	@tar cvzf $(DOXY_PACKAGE).tar.gz $(DOXY_PACKAGE)
	@rm -rf $(DOXY_PACKAGE)

docs-dist-clean: clean
	@rm -rf $(DOXY_PACKAGE).tar.gz $(DOXY_PACKAGE)

dist: clean
	@mkdir $(PACKAGE)
	@cp -rf src Makefile COPYING README $(PACKAGE)
	@tar cvzf $(PACKAGE).tar.gz $(PACKAGE) --exclude=.gitignore
	@rm -rf $(PACKAGE)

dist-clean: clean
	@rm -rf $(PACKAGE).tar.gz $(PACKAGE)

