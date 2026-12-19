/*
 * benchmark.h - prove di velocita' (benchmark.c)
 */
#ifndef MIALIB_BENCHMARK_H
#define MIALIB_BENCHMARK_H

#include "comune.h"

/* ===================================================================== */
/* 9. BENCHMARK (benchmark.c)                                            */
/* ===================================================================== */

// moltiplicazione di matrici n x n (ordine i,k,j parzialmente cache-friendly) cronometrata con clock(): stampa il tempo e lo restituisce
// GENERALIZZATA: n era #define MATRIX_SIZE (1200)
static double benchmark_matrix(int n) {
float *a = malloc((size_t)n * n * sizeof(float));
float *b = malloc((size_t)n * n * sizeof(float));
float *c = calloc((size_t)n * n, sizeof(float));
if (!a || !b || !c) { free(a); free(b); free(c); return -1; }
for (int i = 0; i < n * n; i++) {
a[i] = 1.001f;
b[i] = 0.999f;
}
clock_t start = clock();
// Versione parzialmente cache-friendly
for (int i = 0; i < n; i++) {
for (int k = 0; k < n; k++) {
float r = a[i * n + k];
for (int j = 0; j < n; j++) {
c[i * n + j] += r * b[k * n + j];
}
}
}
clock_t end = clock();
double dt = (double)(end - start) / CLOCKS_PER_SEC;
printf("[C] Matrix Mult (%dx%d): %.4f secondi\n", n, n, dt);
free(a); free(b); free(c);
return dt;
}

// ciclo pesante sin*cos+sqrt per n iterazioni cronometrato con clock(): stampa il tempo e lo restituisce
// GENERALIZZATA: n era #define ARRAY_SIZE (10000000)
static double benchmark_math(long n) {
clock_t start = clock();
double val = 0;
for (long i = 0; i < n; i++) {
val += sin(i) * cos(i) + sqrt((double)i);
}
clock_t end = clock();
double dt = (double)(end - start) / CLOCKS_PER_SEC;
printf("[C] Math Loop (%ld iterazioni): %.4f secondi (val: %.2f)\n", n, dt, val);
return dt;
}

#endif /* MIALIB_BENCHMARK_H */
