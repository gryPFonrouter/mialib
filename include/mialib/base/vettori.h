/*
 * vettori.h - vettori 3D: prodotto vettoriale e componente per componente (struct.c)
 */
#ifndef MIALIB_VETTORI_H
#define MIALIB_VETTORI_H

#include "comune.h"

/* ===================================================================== */
/* 2. VETTORI 3D (struct.c)                                              */
/* ===================================================================== */

struct vec {
	double x,y,z;
};

// prodotto vettoriale
static struct vec xvec(struct vec a, struct vec b) {
	struct vec pv;
	pv.x = a.y * b.z - a.z * b.y;
	pv.y = a.z * b.x - a.x * b.z;
	pv.z = a.x * b.y - a.y * b.x;
	return pv;
}

// prodotto componente per componente (la somma delle componenti da' il prodotto scalare)
static struct vec ovec(struct vec a, struct vec b) {
	struct vec ps;
	ps.x = a.x * b.x;
	ps.y = a.y * b.y;
	ps.z = a.z * b.z;
	return ps;
}

/* operazione componente per componente (vettori di qualunque dimensione): nell'espressione a e b sono le componenti
 * di ai e bi, i e' l'indice.
 *   OPERAZIONE_VETTORIALE(risultato, x, v, a + b * k);      // array: la dimensione si ricava da risultato
 *   OPERAZIONE_VETTORIALE(out, x, v, a + b * dt, n);        // puntatori: serve il numero di componenti n
 * (se l'espressione contiene virgole va messa tra parentesi) */
#define OPERAZIONE_VETTORIALE_N(out, ai, bi, operazione, n)  do { \
	const double *pa_ = (ai), *pb_ = (bi); \
	double *po_ = (out); \
	size_t n_ = (size_t)(n); \
	for(size_t i = 0; i < n_; i++) { \
		double a = pa_[i]; \
		double b = pb_[i]; \
		(void)a; (void)b; \
		po_[i] = (operazione); \
	} \
} while (0)
#define MIALIB_OPV_4(out, ai, bi, op) OPERAZIONE_VETTORIALE_N(out, ai, bi, op, sizeof(out)/sizeof((out)[0]))
#define MIALIB_OPV_SEL(_1,_2,_3,_4,_5,N,...) N
#define OPERAZIONE_VETTORIALE(...) \
	MIALIB_OPV_SEL(__VA_ARGS__, OPERAZIONE_VETTORIALE_N, MIALIB_OPV_4, 0, 0, 0)(__VA_ARGS__)

#endif /* MIALIB_VETTORI_H */
