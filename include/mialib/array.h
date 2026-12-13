/*
 * array.h - media, ordinamento e stampa di array di int (funzioni_array.c)
 */
#ifndef MIALIB_ARRAY_H
#define MIALIB_ARRAY_H

#include "comune.h"

/* ===================================================================== */
/* 1. ARRAY DI INTERI (funzioni_array.c)                                 */
/* ===================================================================== */

static double media(int v[], int n) {
	int s = 0;
	for (int i = 0; i < n; i++) s += v[i];
	return (double)s / n;
}

static void ordina(int v[], int n) {          // bubble sort
	for (int i = 0; i < n - 1; i++)
		for (int j = 0; j < n - 1 - i; j++)
			if (v[j] > v[j + 1]) {
				int t = v[j];
				v[j] = v[j + 1];
				v[j + 1] = t;
			}
}

static void stampa(int v[], int n) {
	for (int i = 0; i < n; i++) printf("%d ", v[i]);
	printf("\n");
}

#endif /* MIALIB_ARRAY_H */
