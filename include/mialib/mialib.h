/*
 * mialib.h - libreria C (header-only) con le mie funzioni. Header "ombrello": include tutte le parti.
 *
 * Si puo' includere anche una parte sola (es. #include <mialib/integratori.h>):
 *   piattaforma.h comune.h array.h vettori.h fourier.h integratori.h rng.h numeri.h casuale.h benchmark.h nbody.h gas.h cluster.h lifed.h oscillatori.h terminale.h life.h percolazione.h reticolo.h
 *
 * Funzioni raccolte dai miei programmi (funzioni_array.c, struct.c, fourier.c, eser3, eser6, eser7,
 * eser8, game_of_life.c, percolazione_algoritmi.h, ecc.), con nomi, stile e commenti il piu' possibile
 * uguali agli originali. Dove c'erano piu' copie le ho fuse in una; dove ho dovuto generalizzare
 * (parametri al posto di #define o variabili globali) c'e' scritto "GENERALIZZATA".
 *
 * Blocchi opzionali (da definire PRIMA di includere):
 *   #define MIALIB_NO_TERMINALE   esclude terminale.h (utile su sistemi senza unistd/segnali; life.h non lo richiede)
 *   #define MIALIB_RETICOLO       reticolo D-dimensionale di lato L (powint, i0, pr, init_*). Definisce le macro L, D, p.
 *   #define MIALIB_PERCOLAZIONE   percolazione 2D: BFS, 4 puntatori, union-find. NON usare insieme a MIALIB_RETICOLO
 *                                 (la macro L darebbe fastidio ai parametri L).
 * Guida all'uso: guida.md
 */
#ifndef MIALIB_H
#define MIALIB_H

#include "comune.h"
#include "array.h"
#include "vettori.h"
#include "fourier.h"
#include "integratori.h"
#include "rng.h"
#include "numeri.h"
#include "casuale.h"
#include "benchmark.h"
#include "nbody.h"
#include "gas.h"
#include "cluster.h"
#include "lifed.h"
#include "oscillatori.h"
#ifndef MIALIB_NO_TERMINALE   /* NUOVO: definire per escludere terminale.h (input, Ctrl+C, sleep) */
#include "terminale.h"
#endif
#include "life.h"
#include "percolazione.h"
#include "reticolo.h"   /* dopo percolazione.h: le macro L, D, p di reticolo.h non devono toccare il resto */

#endif /* MIALIB_H */
