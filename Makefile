PREFIX ?= /usr/local

install:
	install -d $(PREFIX)/include/mialib
	cp -R include/mialib/. $(PREFIX)/include/mialib/

uninstall:
	rm -rf $(PREFIX)/include/mialib
