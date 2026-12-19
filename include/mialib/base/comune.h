/*
 * comune.h - macro di compatibilita', include standard e M_PI usati da tutte le parti di mialib.
 */
#ifndef MIALIB_COMUNE_H
#define MIALIB_COMUNE_H

#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE   /* per usleep */
#endif
#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 700   /* per clock_gettime, usleep, lrand48 */
#endif

#include "piattaforma.h"

#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#if MIALIB_OS_WINDOWS
/* lrand48/srand48 (usate dagli originali) mancano su Windows: sostituti semplici */
static void mialib_srand48(long s) { srand((unsigned)s); }
static long mialib_lrand48(void) { return (((long)rand() << 15) ^ (long)rand()) & 0x7fffffffL; }
#define srand48 mialib_srand48
#define lrand48 mialib_lrand48
#endif

#if defined(__GNUC__)
#pragma GCC diagnostic ignored "-Wunused-function"
#endif

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#endif /* MIALIB_COMUNE_H */
