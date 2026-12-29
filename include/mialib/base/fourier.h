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

// frequenza k in [a, b) (passo dk) in cui il modulo della trasformata degli n campioni f[0..n-1] e' massimo (fourier.c)
static double fourier_picco_param(const double *f, int n, double a, double b, double dk)
{
	double v=-1,km=a;
	for(long j=0;a+j*dk<b;j++){
		double k=a+j*dk, x=0, y=0;
		for(int i=0;i<n;i++)
			trsf(k,i,n,f[i],&x,&y);
		double vk=sqrt(x*x+y*y);
		if(vk>v){ v=vk; km=k; }
	}
	return km;
}

/* fourier_picco(f, n)              cerca k in [0, n/2) con passo 0.001
 * fourier_picco(f, n, a, b)        in [a, b)
 * fourier_picco(f, n, a, b, dk)    con passo dk */
#define MIALIB_PICCO_SEL(_1,_2,_3,_4,_5,N,...) N
#define fourier_picco(...) MIALIB_PICCO_SEL(__VA_ARGS__, fourier_picco_param, MIALIB_PICCO_4, MIALIB_PICCO_3, MIALIB_PICCO_2, 0)(__VA_ARGS__)
#define MIALIB_PICCO_2(f, n) fourier_picco_param((f), (n), 0, (n)/2.0, 0.001)
#define MIALIB_PICCO_3(f, n, a) fourier_picco_param((f), (n), (a), (n)/2.0, 0.001)
#define MIALIB_PICCO_4(f, n, a, b) fourier_picco_param((f), (n), (a), (b), 0.001)

#endif /* MIALIB_FOURIER_H */
