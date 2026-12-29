/*
 * cartella.h - crea una cartella di output (Linux, macOS, Windows).
 *   crea_cartella("output_dati");      // 1 = creata o gia' esistente, 0 = errore
 */
#ifndef MIALIB_CARTELLA_H
#define MIALIB_CARTELLA_H

#include "comune.h"
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#if MIALIB_OS_WINDOWS
#include <direct.h>
#endif

static int crea_cartella(const char *cartella) {
#if MIALIB_OS_WINDOWS
    int r = _mkdir(cartella);
#else
    int r = mkdir(cartella, 0777);
#endif
    if (r == 0) return 1;
    if (errno != EEXIST) return 0;
    struct stat st;
    return stat(cartella, &st) == 0 && (st.st_mode & S_IFMT) == S_IFDIR;
}

#endif /* MIALIB_CARTELLA_H */
