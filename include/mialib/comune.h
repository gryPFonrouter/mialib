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

#if defined(__GNUC__)
#pragma GCC diagnostic ignored "-Wunused-function"
#endif

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#endif /* MIALIB_COMUNE_H */
