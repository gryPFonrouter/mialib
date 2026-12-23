/*
 * lifebit.h - Life in D dimensioni a bit: una riga lungo x (lato <= 64) sta in un uint64_t, e i vicini si
 * sommano su 64 celle alla volta con dei full adder (dalle mie versioni bit-a-bit 3D B5/S45 e D dimensioni).
 *
 * Griglia: L^(D-1) righe (life_bit_righe(D, L)); la cella (x, y, z, ...) e' il bit x della riga y + L*z + ...
 *   life_bit_passo(g, nuova, D, L)                        D=2: B3/S23, altrimenti B5/S45, bordi chiusi
 *   life_bit_passo(g, nuova, D, L, periodico)
 *   life_bit_passo(g, nuova, D, L, periodico, n1, n2, s1, s2)   nasce con n1..n2 vicini, sopravvive con s1..s2
 *   life_bit_set / life_bit_get / life_bit_vive / life_bit_hash / life_bit_rumore
 * D <= 5.
 */
#ifndef MIALIB_LIFEBIT_H
#define MIALIB_LIFEBIT_H

#include "../base/comune.h"
#include "../base/rng.h"

static long life_bit_righe(int dim, int lato) {
	long n = 1;
	for (int h = 1; h < dim; h++) n *= lato;
	return n;
}

static void life_bit_set(uint64_t *g, long riga, int x) { g[riga] |= 1ULL << x; }
static int life_bit_get(const uint64_t *g, long riga, int x) { return (int)((g[riga] >> x) & 1ULL); }

/* somma il bit di ogni cella di v nel contatore a 8 piani */
static void life_bit_somma(uint64_t c[8], uint64_t v) {
	for (int i = 0; i < 8 && v; i++) {
		uint64_t riporto = c[i] & v;
		c[i] ^= v;
		v = riporto;
	}
}

/* bit delle celle il cui contatore vale tra a e b */
static uint64_t life_bit_tra(const uint64_t c[8], int a, int b) {
	uint64_t ris = 0;
	for (int n = a < 0 ? 0 : a; n <= b && n < 256; n++) {
		uint64_t m = ~0ULL;
		for (int i = 0; i < 8; i++) m &= (n >> i) & 1 ? c[i] : ~c[i];
		ris |= m;
	}
	return ris;
}

/* restituisce il numero di celle vive nella griglia nuova, -1 se dim o lato non validi */
static long life_bit_passo_param(const uint64_t *g, uint64_t *nuova, int dim, int lato, int periodico,
		int n1, int n2, int s1, int s2) {
	if (dim < 1 || dim > 5 || lato < 1 || lato > 64) return -1;
	const uint64_t pieno = lato == 64 ? ~0ULL : (1ULL << lato) - 1;
	const long righe = life_bit_righe(dim, lato);
	int vicine = 1;
	for (int h = 1; h < dim; h++) vicine *= 3;
	long vive = 0;
	for (long r = 0; r < righe; r++) {
		uint64_t c[8] = {0};
		for (int v = 0; v < vicine; v++) {
			long rr = 0, pot = 1, resto = r;
			int t = v, fuori = 0, stessa = 1;
			for (int h = 1; h < dim; h++) {
				int d = t % 3 - 1;
				int co = (int)(resto % lato) + d;
				t /= 3;
				resto /= lato;
				if (d) stessa = 0;
				if (co < 0 || co >= lato) {
					if (!periodico) { fuori = 1; break; }
					co = (co + lato) % lato;
				}
				rr += co * pot;
				pot *= lato;
			}
			if (fuori) continue;
			uint64_t w = g[rr];
			uint64_t sx = (w << 1) & pieno, dx = w >> 1;
			if (periodico) {
				sx |= (w >> (lato - 1)) & 1ULL;
				dx |= (w & 1ULL) << (lato - 1);
			}
			life_bit_somma(c, sx);
			life_bit_somma(c, dx);
			if (!stessa) life_bit_somma(c, w);
		}
		uint64_t vivo = g[r];
		nuova[r] = ((~vivo & life_bit_tra(c, n1, n2)) | (vivo & life_bit_tra(c, s1, s2))) & pieno;
		for (uint64_t m = nuova[r]; m; m &= m - 1) vive++;
	}
	return vive;
}

#define life_bit_passo(...) MIALIB_LBP_SEL(__VA_ARGS__, MIALIB_LBP9, x8, x7, x6, MIALIB_LBP5, MIALIB_LBP4, 0)(__VA_ARGS__)
#define MIALIB_LBP_SEL(_1, _2, _3, _4, _5, _6, _7, _8, _9, NOME, ...) NOME
#define MIALIB_LBP4(g, nuova, dim, lato)    MIALIB_LBP5(g, nuova, dim, lato, 0)
#define MIALIB_LBP5(g, nuova, dim, lato, per) \
	life_bit_passo_param((g), (nuova), (dim), (lato), (per), (dim) == 2 ? 3 : 5, (dim) == 2 ? 3 : 5, (dim) == 2 ? 2 : 4, (dim) == 2 ? 3 : 5)
#define MIALIB_LBP9(g, nuova, dim, lato, per, n1, n2, s1, s2) \
	life_bit_passo_param((g), (nuova), (dim), (lato), (per), (n1), (n2), (s1), (s2))

static long life_bit_vive(const uint64_t *g, long righe) {
	long n = 0;
	for (long r = 0; r < righe; r++)
		for (uint64_t m = g[r]; m; m &= m - 1) n++;
	return n;
}

/* hash della figura, uguale se la figura e' solo traslata (dim <= 5, senza attraversare i bordi); 0 se vuota */
static uint64_t life_bit_hash(const uint64_t *g, int dim, int lato) {
	const long righe = life_bit_righe(dim, lato);
	int min[5] = {64, 64, 64, 64, 64};
	for (long r = 0; r < righe; r++) {
		if (!g[r]) continue;
		for (int x = 0; x < min[0]; x++)
			if ((g[r] >> x) & 1ULL) { min[0] = x; break; }
		long t = r;
		for (int h = 1; h < dim; h++, t /= lato)
			if ((int)(t % lato) < min[h]) min[h] = (int)(t % lato);
	}
	if (min[0] == 64) return 0;
	uint64_t h64 = 1469598103934665603ULL;   /* FNV-1a */
	for (long r = 0; r < righe; r++) {
		if (!g[r]) continue;
		uint64_t pos = 0, t = (uint64_t)r;
		for (int h = 1; h < dim; h++, t /= (uint64_t)lato)
			pos = pos * 64 + (t % (uint64_t)lato - (uint64_t)min[h]);
		h64 = (h64 ^ pos) * 1099511628211ULL;
		h64 = (h64 ^ (g[r] >> min[0])) * 1099511628211ULL;
	}
	return h64;
}

/* inverte ogni cella con probabilita' prob; restituisce quante ne ha invertite */
static long life_bit_rumore(uint64_t *g, long righe, int lato, double prob, rng_t *rng) {
	long n = 0;
	for (long r = 0; r < righe; r++)
		for (int x = 0; x < lato; x++)
			if (rng_uniforme(rng) < prob) {
				g[r] ^= 1ULL << x;
				n++;
			}
	return n;
}

#endif /* MIALIB_LIFEBIT_H */
