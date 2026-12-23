/* init_grid (tutti i modi) e Life a bit, confrontati con un passo scritto in modo ingenuo */
#define L 40
#define D 3
#define MIALIB_RETICOLO
#include <mialib/mialib.h>

static int ok_n, tot;
#define PROVA(c) do { tot++; if (c) ok_n++; else printf("FALLITA riga %d: %s\n", __LINE__, #c); } while (0)

static void passo_lento(const uint64_t *g, uint64_t *out, int d, int l, int per, int n1, int n2, int s1, int s2) {
	long righe = life_bit_righe(d, l);
	int M = 1;
	for (int h = 0; h < d; h++) M *= 3;
	memset(out, 0, righe * sizeof *out);
	for (long r = 0; r < righe; r++)
		for (int x = 0; x < l; x++) {
			int c[5], n = 0;
			c[0] = x;
			long t = r;
			for (int h = 1; h < d; h++, t /= l) c[h] = (int)(t % l);
			for (int v = 0; v < M; v++) {
				int tt = v, fuori = 0, centro = 1;
				long rr = 0, pot = 1;
				int xx = 0;
				for (int h = 0; h < d; h++, tt /= 3) {
					int dd = tt % 3 - 1, co = c[h] + dd;
					if (dd) centro = 0;
					if (co < 0 || co >= l) { if (!per) fuori = 1; co = (co + l) % l; }
					if (h == 0) xx = co; else { rr += co * pot; pot *= l; }
				}
				if (!fuori && !centro) n += life_bit_get(g, rr, xx);
			}
			int v = life_bit_get(g, r, x);
			if (v ? (n >= s1 && n <= s2) : (n >= n1 && n <= n2)) life_bit_set(out, r, x);
		}
}

static void confronta(int d, int l, int per) {
	long righe = life_bit_righe(d, l);
	uint64_t *a = calloc(righe, 8), *b = calloc(righe, 8), *c = calloc(righe, 8);
	rng_t r;
	rng_inizializza(&r, 5 + d + l + per);
	life_bit_rumore(a, righe, l, d == 4 ? 0.08 : 0.25, &r);
	int n1 = d == 2 ? 3 : 5, n2 = n1, s1 = d == 2 ? 2 : 4, s2 = d == 2 ? 3 : 5;
	long v = per ? life_bit_passo(a, b, d, l, 1) : life_bit_passo(a, b, d, l);
	passo_lento(a, c, d, l, per, n1, n2, s1, s2);
	PROVA(memcmp(b, c, righe * 8) == 0);
	PROVA(v == life_bit_vive(c, righe));
	passo_lento(a, c, d, l, per, n1 + 1, n2 + 1, s1, s2);
	PROVA(memcmp(b, c, righe * 8) != 0);
	free(a); free(b); free(c);
}

static int N_celle;
static void a_bit(int (*Q)[3], uint64_t *g) {
	memset(g, 0, L * L * sizeof *g);
	for (int q = 0; q < N_celle; q++)
		if (Q[q][0]) life_bit_set(g, q / L, q % L);
}

int main(void) {
	confronta(2, 20, 0); confronta(2, 64, 1); confronta(3, 12, 0); confronta(3, 12, 1); confronta(4, 8, 1); confronta(3, 64, 0);
	N_celle = powint(L, D);
	int (*Q)[3] = calloc(N_celle, sizeof *Q);
	uint64_t *a = calloc(L * L, 8), *b = calloc(L * L, 8), *c = calloc(L * L, 8);
	srand48(1);
	for (int m = 0; m < 18; m++) {
		init_grid(Q, m);
		a_bit(Q, a);
		long n = life_bit_vive(a, L * L);
		/* il doppio gun (6) e il gun (3, offset 100) non stanno in L=40 */
		if (m == 3) { PROVA(n == 0); continue; }
		PROVA(n > 0);
	}
	init_grid(Q, 3, 1); a_bit(Q, a); PROVA(life_bit_vive(a, L * L) == 36);
	init_grid(Q, 8); a_bit(Q, a); life_bit_passo(a, b, 3, L); PROVA(memcmp(a, b, L * L * 8) == 0);
	init_grid(Q, 16); a_bit(Q, a); life_bit_passo(a, b, 3, L); life_bit_passo(b, c, 3, L);
	PROVA(memcmp(a, c, L * L * 8) == 0); PROVA(memcmp(a, b, L * L * 8) != 0);
	init_grid(Q, 13); a_bit(Q, a);
	uint64_t *g = calloc(L * L, 8);
	/* il ciclo di periodo 4 comincia dalla generazione 1 */
	life_bit_passo(a, g, 3, L); memcpy(a, g, L * L * 8);
	for (int t = 0; t < 4; t++) { life_bit_passo(g, b, 3, L); memcpy(g, b, L * L * 8); }
	PROVA(memcmp(a, g, L * L * 8) != 0);                              /* si e' spostato... */
	PROVA(life_bit_hash(a, 3, L) == life_bit_hash(g, 3, L));          /* ...ma e' la stessa figura */
	init_grid(Q, 8); a_bit(Q, b); PROVA(life_bit_hash(a, 3, L) != life_bit_hash(b, 3, L));
	uint64_t s1 = 1, s2 = 1, s3 = 2;
	uint64_t x = xorshift64star(&s1);
	PROVA(x == xorshift64star(&s2) && x != xorshift64star(&s3));
	retd_t rt = {2, 50, 0};
	int *st = calloc(2500, sizeof *st);
	PROVA(life_rumore(&rt, st, 0.0) == 0);
	PROVA(life_rumore(&rt, st, 1.0) == 2500 && st[0] == 1);
	free(st);
	free(Q); free(a); free(b); free(c); free(g);
	printf("%d/%d prove riuscite\n", ok_n, tot);
	return ok_n != tot;
}
