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

MARS_SRC_DIR	= /target/plug/home/ymano/archive/mars-src
SRC_DIR		= src
HTML_DIR	= $(PACKAGE)/html

DOXYFILE	= $(SRC_DIR)/Doxyfile
IMAGES		= `ls $(SRC_DIR)/*.svg | sed 's,.svg,,g'`
INKSCAPE	= /usr/bin/inkscape

.PHONY: all clean test dist dist-clean

all:	clean

	# Create build dir
	@mkdir $(PACKAGE) $(HTML_DIR)

	# Copy license file
	@cp $(SRC_DIR)/$(LICENSE) $(PACKAGE)

	# Convert SVG images to PNG images
	@for img in $(IMAGES); \
		do $(INKSCAPE) --export-png=$$img.png $$img.svg || exit 1; \
	done

	# Create doxygen doc
	@sed \
		-e s,@MARS_SRC_DIR@,$(MARS_SRC_DIR),g \
		-e s,@SRC_DIR@,$(SRC_DIR),g \
		-e s,@HTML_DIR@,$(HTML_DIR),g \
		$(DOXYFILE).in > $(DOXYFILE)
	@doxygen $(DOXYFILE)

	# Remove generated files
	@rm $(DOXYFILE) $(SRC_DIR)/*.png

clean:
	@rm -rf $(PACKAGE) $(DOXYFILE) $(SRC_DIR)/*.png

dist: dist-clean all
	@tar cvzf $(PACKAGE).tar.gz $(PACKAGE)

dist-clean: clean
	@rm -f mars-docs-$(VERSION).tar.gz
