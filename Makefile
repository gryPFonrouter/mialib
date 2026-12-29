# Installazione degli header C.  Esempi:
#   sudo make install                       -> /usr/local/include/mialib
#   make install PREFIX="$$HOME/.local"      -> nella cartella utente (senza sudo)
#   make install DESTDIR=/tmp/pacchetto      -> per creare pacchetti
#   make test CC=clang                       -> prova (compila ed esegue i test C)
PREFIX ?= /usr/local
INCLUDEDIR ?= $(PREFIX)/include
CC ?= cc

install:
	install -d "$(DESTDIR)$(INCLUDEDIR)/mialib"
	cp -R include/mialib/. "$(DESTDIR)$(INCLUDEDIR)/mialib/"

uninstall:
	rm -rf "$(DESTDIR)$(INCLUDEDIR)/mialib"

test:
	$(CC) -std=gnu99 -Wall -Wextra -Iinclude tests/test_mialib.c -o test_mialib_c -lm
	./test_mialib_c
	$(CC) -std=gnu99 -Wall -Wextra -Iinclude tests/test_eser.c -o test_eser_c -lm
	./test_eser_c
	$(CC) -std=gnu99 -Wall -Wextra -Iinclude tests/test_percorsi.c -o test_percorsi_c -lm
	./test_percorsi_c
	$(CC) -std=gnu99 -Wall -Wextra -Iinclude tests/test_reticolo.c -o test_reticolo_c -lm
	./test_reticolo_c
	$(CC) -std=gnu99 -Wall -Wextra -Iinclude tests/test_nuove.c -o test_nuove_c -lm
	./test_nuove_c
	$(CC) -std=gnu99 -Wall -Wextra -Iinclude tests/test_nuove_life.c -o test_nuove_life_c -lm
	./test_nuove_life_c
	$(CC) -std=gnu99 -Wall -Wextra -Iinclude tests/test_nuove_testo.c -o test_nuove_testo_c -lm
	./test_nuove_testo_c
	$(CC) -std=gnu99 -Wall -Wextra -Iinclude tests/test_nuove_varie.c -o test_nuove_varie_c -lm
	./test_nuove_varie_c

.PHONY: install uninstall test
