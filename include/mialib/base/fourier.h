/*
 * fourier.h - trasformata di Fourier (fourier.c)
 */
#ifndef MIALIB_FOURIER_H
#define MIALIB_FOURIER_H

#include "comune.h"

/* ===================================================================== */
/* 3. TRASFORMATA DI FOURIER (fourier.c)                                 */
/* ===================================================================== */

// aggiunge a (*x,*y) il contributo del campione i (valore fi = f(i)) alla trasformata di frequenza k su n campioni
// GENERALIZZATA: nell'originale n era un #define e f(i) una funzione globale
static void trsf(double k, int i, int n, double fi, double *x, double *y)
{
	*x+=fi*cos((-2*M_PI*k*i)/n);
	*y+=fi*sin((-2*M_PI*k*i)/n);
}

#endif /* MIALIB_FOURIER_H */
