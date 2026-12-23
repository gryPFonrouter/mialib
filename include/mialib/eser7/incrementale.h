/*
 * incrementale.h - percolazione D-dimensionale "a occupazione crescente": i siti si accendono uno alla volta
 * in ordine casuale e i cluster si uniscono con union-find; S(N) e' mediata su piu' semi.
 * Fonde le mie versioni del programma (main con S_m, pc_sem, pc_m, poi P_inf, R e n_s).
 *
 *   percolazione_incrementale(D, L)                    100 semi, bordi chiusi, scrive pc.txt
 *   percolazione_incrementale(D, L, semi)
 *   percolazione_incrementale(D, L, semi, k)           k=0 bordi periodici, k=1 chiusi
 *   percolazione_incrementale(D, L, semi, k, file)     file=NULL: non scrive
 *   distribuzione_ns(D, L, p)                          n_s in bin logaritmici -> ns_pc.txt  (s, n_s, errore)
 *
 * pc.txt ha 4 colonne: p  S(p)  P_inf(p)  R(p)   (le stesse lette da analisi_fss in Python)
 * Il cluster che attraversa (copre tutte le L coordinate di una direzione) non entra in S.
 */
#ifndef MIALIB_INCREMENTALE_H
#define MIALIB_INCREMENTALE_H

#include "../base/comune.h"
#include "../base/rng.h"

typedef struct {
	double S_maxm;   /* media sui semi del massimo di S */
	double Sm_max;   /* massimo della media di S */
	double pc_sem;   /* media sui semi del p in cui S e' massima */
	double pc_m;     /* p del massimo della media */
	int ok;          /* 0 se parametri non validi o memoria insufficiente */
} perc_t;

typedef struct {
	int dim, lato, k, n, words;
	int *padre, *taglia, *passo;
	uint8_t *occ, *attraversa;
	uint64_t *coperte;          /* per radice e direzione: un bit per coordinata occupata */
	long long Sv, Sm, massa_att;
} perc_ws_t;

static void perc_libera(perc_ws_t *w) {
	free(w->padre); free(w->taglia); free(w->passo); free(w->occ); free(w->attraversa); free(w->coperte);
}

static int perc_alloca(perc_ws_t *w, int dim, int lato, int k) {
	memset(w, 0, sizeof(*w));
	if (dim < 1 || lato < 1) return 0;
	long long n = 1;
	for (int h = 0; h < dim; h++) {
		n *= lato;
		if (n > 100000000LL) return 0;
	}
	w->dim = dim; w->lato = lato; w->k = k; w->n = (int)n; w->words = (lato + 63) / 64;
	w->padre = malloc((size_t)n * sizeof(int));
	w->taglia = malloc((size_t)n * sizeof(int));
	w->passo = malloc((size_t)dim * sizeof(int));
	w->occ = malloc((size_t)n);
	w->attraversa = malloc((size_t)n);
	w->coperte = malloc((size_t)n * (size_t)dim * (size_t)w->words * sizeof(uint64_t));
	if (!w->padre || !w->taglia || !w->passo || !w->occ || !w->attraversa || !w->coperte) {
		perc_libera(w);
		return 0;
	}
	w->passo[0] = 1;
	for (int h = 1; h < dim; h++) w->passo[h] = w->passo[h-1] * lato;
	return 1;
}

static void perc_azzera(perc_ws_t *w) {
	memset(w->occ, 0, (size_t)w->n);
	w->Sv = w->Sm = w->massa_att = 0;
}

static int perc_radice(int *padre, int x) {
	while (padre[x] != x) {
		padre[x] = padre[padre[x]];   /* path compression */
		x = padre[x];
	}
	return x;
}

/* toglie (segno=-1) o aggiunge (segno=+1) il cluster di radice r alle somme */
static void perc_conta(perc_ws_t *w, int r, int segno) {
	long long s = w->taglia[r];
	if (w->attraversa[r]) w->massa_att += segno * s;
	else {
		w->Sv += segno * s * s;
		w->Sm += segno * s;
	}
}

static int perc_copre(const perc_ws_t *w, int r) {
	for (int h = 0; h < w->dim; h++) {
		int tot = 0;
		for (int i = 0; i < w->words; i++)
			for (uint64_t m = w->coperte[((size_t)r * w->dim + h) * w->words + i]; m; m &= m - 1)
				tot++;
		if (tot == w->lato) return 1;
	}
	return 0;
}

static void perc_accendi(perc_ws_t *w, int q) {
	const int dim = w->dim, lato = w->lato;
	w->occ[q] = 1;
	w->padre[q] = q;
	w->taglia[q] = 1;
	for (int h = 0; h < dim; h++) {
		int c = (q / w->passo[h]) % lato;
		uint64_t *m = w->coperte + ((size_t)q * dim + h) * w->words;
		memset(m, 0, (size_t)w->words * sizeof(uint64_t));
		m[c / 64] = 1ULL << (c % 64);
	}
	w->attraversa[q] = (uint8_t)(lato == 1);
	perc_conta(w, q, +1);
	int r1 = q;
	for (int h = 0; h < dim; h++) {
		int c = (q / w->passo[h]) % lato;
		for (int verso = -1; verso <= 1; verso += 2) {
			int cn = c + verso;
			if (cn < 0 || cn >= lato) {
				if (w->k) continue;
				cn = (cn + lato) % lato;
			}
			int d = q + (cn - c) * w->passo[h];
			if (!w->occ[d]) continue;
			int r2 = perc_radice(w->padre, d);
			if (r2 == r1) continue;
			perc_conta(w, r1, -1);
			perc_conta(w, r2, -1);
			if (w->taglia[r1] < w->taglia[r2]) { int t = r1; r1 = r2; r2 = t; }
			w->padre[r2] = r1;
			w->taglia[r1] += w->taglia[r2];
			uint64_t *a = w->coperte + (size_t)r1 * dim * w->words;
			uint64_t *b = w->coperte + (size_t)r2 * dim * w->words;
			for (int i = 0; i < dim * w->words; i++) a[i] |= b[i];
			w->attraversa[r1] = (uint8_t)(w->attraversa[r1] || w->attraversa[r2] || perc_copre(w, r1));
			perc_conta(w, r1, +1);
		}
	}
}

static perc_t percolazione_incrementale_param(int dim, int lato, int semi, int k, const char *file) {
	perc_t ris = {0, 0, 0, 0, 0};
	perc_ws_t w;
	if (semi < 1 || !perc_alloca(&w, dim, lato, k)) return ris;
	const int n = w.n;
	double *S_m = calloc((size_t)n + 1, sizeof(double));
	double *P_m = calloc((size_t)n + 1, sizeof(double));
	double *R_m = calloc((size_t)n + 1, sizeof(double));
	uint32_t *order = malloc((size_t)n * sizeof(uint32_t));
	if (S_m && P_m && R_m && order) {
		for (int se = 0; se < semi; se++) {
			for (int i = 0; i < n; i++) order[i] = (uint32_t)i;
			rimescola(order, n, (uint64_t)se);
			perc_azzera(&w);
			double S_max = 0;
			int N_max = 0;
			for (int N = 1; N <= n; N++) {
				perc_accendi(&w, (int)order[N-1]);
				double S = w.Sm > 0 ? (double)w.Sv / (double)w.Sm : 0.0;
				S_m[N] += S;
				P_m[N] += (double)w.massa_att / n;
				R_m[N] += w.massa_att > 0;
				if (S > S_max) { S_max = S; N_max = N; }
			}
			ris.S_maxm += S_max / semi;
			ris.pc_sem += (double)N_max / n / semi;
		}
		FILE *pf = file ? fopen(file, "w") : NULL;
		int step = n > 5000 ? n / 5000 : 1;
		for (int N = 0; N <= n; N++) {
			double S = S_m[N] / semi;
			if (pf && (N % step == 0 || N == n))
				fprintf(pf, "%.8f\t%.8f\t%.8f\t%.8f\n", (double)N / n, S, P_m[N] / semi, R_m[N] / semi);
			if (S > ris.Sm_max) { ris.Sm_max = S; ris.pc_m = (double)N / n; }
		}
		if (pf) fclose(pf);
		ris.ok = !file || pf != NULL;
	}
	free(S_m); free(P_m); free(R_m); free(order);
	perc_libera(&w);
	return ris;
}

#define percolazione_incrementale(...) MIALIB_PINC_SEL(__VA_ARGS__, MIALIB_PINC5, MIALIB_PINC4, MIALIB_PINC3, MIALIB_PINC2, 0)(__VA_ARGS__)
#define MIALIB_PINC_SEL(_1, _2, _3, _4, _5, NOME, ...) NOME
#define MIALIB_PINC2(dim, lato)                percolazione_incrementale_param((dim), (lato), 100, 1, "pc.txt")
#define MIALIB_PINC3(dim, lato, semi)          percolazione_incrementale_param((dim), (lato), (semi), 1, "pc.txt")
#define MIALIB_PINC4(dim, lato, semi, k)       percolazione_incrementale_param((dim), (lato), (semi), (k), "pc.txt")
#define MIALIB_PINC5(dim, lato, semi, k, file) percolazione_incrementale_param((dim), (lato), (semi), (k), (file))

/* n_s(p): cluster di taglia s per sito, in bin [1,2) [2,4) [4,8) ... (senza i cluster che attraversano).
 * Restituisce il numero di bin scritti, -1 se errore. */
static int distribuzione_ns_param(int dim, int lato, double p, int semi, int k, const char *file) {
	perc_ws_t w;
	if (semi < 2 || p < 0 || p > 1 || !perc_alloca(&w, dim, lato, k)) return -1;
	const int n = w.n, N = (int)(p * n + 0.5);
	double som[32] = {0}, som2[32] = {0};
	uint32_t *order = malloc((size_t)n * sizeof(uint32_t));
	int scritti = -1;
	if (order) {
		for (int se = 0; se < semi; se++) {
			double cont[32] = {0};
			for (int i = 0; i < n; i++) order[i] = (uint32_t)i;
			rimescola(order, n, (uint64_t)se);
			perc_azzera(&w);
			for (int i = 0; i < N; i++) perc_accendi(&w, (int)order[i]);
			for (int q = 0; q < n; q++)
				if (w.occ[q] && w.padre[q] == q && !w.attraversa[q]) {
					int b = 0;
					while ((w.taglia[q] >> (b + 1)) > 0) b++;
					cont[b] += 1;
				}
			for (int b = 0; b < 32; b++) {
				double v = cont[b] / ((double)n * pow(2.0, b));
				som[b] += v;
				som2[b] += v * v;
			}
		}
		FILE *pf = fopen(file, "w");
		if (pf) {
			scritti = 0;
			for (int b = 0; b < 32; b++) {
				if (som[b] <= 0) continue;
				double m = som[b] / semi;
				double var = (som2[b] / semi - m * m) / (semi - 1);
				double s = sqrt(pow(2.0, b) * (pow(2.0, b + 1) - 1));
				fprintf(pf, "%.6f\t%.10e\t%.10e\n", s, m, sqrt(var > 0 ? var : 0));
				scritti++;
			}
			fclose(pf);
		}
	}
	free(order);
	perc_libera(&w);
	return scritti;
}

#define distribuzione_ns(dim, lato, p) distribuzione_ns_param((dim), (lato), (p), 100, 1, "ns_pc.txt")

#endif /* MIALIB_INCREMENTALE_H */
