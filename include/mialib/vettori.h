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

#endif /* MIALIB_VETTORI_H */
