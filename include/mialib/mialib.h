/*
 * mialib.h - libreria C (header-only) con le mie funzioni. Header "ombrello": include tutte le parti.
 *
 * Le parti sono ordinate in cartelle come i miei programmi:
 *   base/    comune piattaforma array vettori fourier testo rng benchmark terminale life
 *   eser2/   numeri
 *   eser3/   integratori oscillatori
 *   eser4/   nbody
 *   eser5/   casuale
 *   eser6/   gas
 *   eser7/   cluster percolazione
 *   eser8/   lifed reticolo
 * Di norma basta  #include <mialib/mialib.h>  (nessun percorso da scrivere). Si puo' includere anche una parte
 * sola: #include <mialib/eser3/integratori.h>; il vecchio nome  #include <mialib/integratori.h>  funziona ancora
 * (file di una riga che rimanda al nuovo).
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

#include "base/comune.h"
#include "base/array.h"
#include "base/vettori.h"
#include "base/fourier.h"
#include "base/testo.h"
#include "base/cartella.h"
#include "eser2/numeri.h"
#include "eser3/integratori.h"
#include "eser3/oscillatori.h"
#include "base/rng.h"
#include "eser4/nbody.h"
#include "eser5/casuale.h"
#include "eser6/gas.h"
#include "eser7/cluster.h"
#include "eser7/incrementale.h"
#include "eser8/lifed.h"
#include "eser8/lifebit.h"
#include "base/benchmark.h"
#ifndef MIALIB_NO_TERMINALE   /* definire per escludere terminale.h (input, Ctrl+C, sleep) */
#include "base/terminale.h"
#endif
#include "base/life.h"
#include "eser7/percolazione.h"
#include "eser8/reticolo.h"   /* dopo percolazione.h: le macro L, D, p di reticolo.h non devono toccare il resto */

#endif /* MIALIB_H */
