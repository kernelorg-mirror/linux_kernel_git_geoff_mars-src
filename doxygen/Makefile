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

VERSION		= 1.0.0-DRAFT-2
PACKAGE		= mars-docs-$(VERSION)
LICENSE		= fdl.txt

MARS_SRC_DIR	= `cd .. && pwd`
MARS_CORE_DIR	= $(MARS_SRC_DIR)/core

DOXY_SRC_DIR	= src
DOXY_SRC_FILE	= $(DOXY_SRC_DIR)/Doxyfile
DOXY_SRC_IMAGES	= `ls $(DOXY_SRC_DIR)/*.svg | sed 's,.svg,,g'`
DOXY_HTML_DIR	= $(PACKAGE)/html

INKSCAPE	= /usr/bin/inkscape

.PHONY: all clean test dist dist-clean

all:	clean
	# Create build dir
	@mkdir $(PACKAGE) $(DOXY_HTML_DIR)

	# Copy license file
	@cp $(DOXY_SRC_DIR)/$(LICENSE) $(PACKAGE)

	# Convert SVG images to PNG images
	@for img in $(DOXY_SRC_IMAGES); \
		do $(INKSCAPE) --export-png=$$img.png $$img.svg || exit 1; \
	done

	# Create doxygen doc
	@sed \
		-e s,@MARS_CORE_DIR@,$(MARS_CORE_DIR),g \
		-e s,@DOXY_SRC_DIR@,$(DOXY_SRC_DIR),g \
		-e s,@DOXY_HTML_DIR@,$(DOXY_HTML_DIR),g \
		$(DOXY_SRC_FILE).in > $(DOXY_SRC_FILE)
	@doxygen $(DOXY_SRC_FILE)

	# Remove generated files
	@rm $(DOXY_SRC_FILE) $(DOXY_SRC_DIR)/*.png

clean:
	@rm -rf $(PACKAGE) $(DOXY_SRC_FILE) $(DOXY_SRC_DIR)/*.png

dist: dist-clean all
	@tar cvzf $(PACKAGE).tar.gz $(PACKAGE)

dist-clean: clean
	@rm -f mars-docs-$(VERSION).tar.gz
