/* prove delle funzioni aggiunte: ogni valore atteso viene da un metodo indipendente */
#define MIALIB_PERCOLAZIONE
#include <mialib/mialib.h>

static int ok_n, tot;
#define PROVA(c) do { tot++; if (c) ok_n++; else printf("FALLITA riga %d: %s\n", __LINE__, #c); } while (0)

/* S e taglie con la propagazione (ricerca a stack), indipendente dall'union-find */
static void confronta_incrementale(int D, int L, int k) {
	perc_ws_t w;
	PROVA(perc_alloca(&w, D, L, k));
	int n = w.n, *ord = malloc(n * sizeof(int)), *stack = malloc(n * sizeof(int));
	char *vis = malloc(n);
	for (int i = 0; i < n; i++) ord[i] = i;
	rimescola((uint32_t *)ord, n, 7);
	perc_azzera(&w);
	int diversi = 0;
	for (int N = 1; N <= n; N++) {
		perc_accendi(&w, ord[N-1]);
		long long Sv = 0, Sm = 0, att = 0;
		memset(vis, 0, n);
		for (int q = 0; q < n; q++) {
			if (!w.occ[q] || vis[q]) continue;
			int top = 0; long long s = 0; uint64_t cop[4] = {0};
			stack[top++] = q; vis[q] = 1;
			while (top) {
				int x = stack[--top]; s++;
				for (int h = 0; h < D; h++) {
					int c = (x / w.passo[h]) % L;
					cop[h] |= 1ULL << c;
					for (int v = -1; v <= 1; v += 2) {
						int cn = c + v;
						if (cn < 0 || cn >= L) { if (k) continue; cn = (cn + L) % L; }
						int y = x + (cn - c) * w.passo[h];
						if (w.occ[y] && !vis[y]) { vis[y] = 1; stack[top++] = y; }
					}
				}
			}
			int a = 0;
			for (int h = 0; h < D; h++) if (cop[h] == (1ULL << L) - 1) a = 1;
			if (a) att += s; else { Sv += s * s; Sm += s; }
		}
		if (Sv != w.Sv || Sm != w.Sm || att != w.massa_att) diversi++;
	}
	PROVA(diversi == 0);
	free(ord); free(stack); free(vis); perc_libera(&w);
}

int main(void) {
	confronta_incrementale(2, 12, 1);
	confronta_incrementale(2, 12, 0);
	confronta_incrementale(3, 6, 1);
	confronta_incrementale(3, 6, 0);
	perc_t r = percolazione_incrementale(2, 64, 40, 1, "t_pc.txt");
	PROVA(r.ok);
	PROVA(fabs(r.pc_sem - pc_teorico(2)) < 0.05);
	PROVA(!(fabs(r.pc_sem - pc_teorico(3)) < 0.05));
	PROVA(!percolazione_incrementale(2, 0).ok);
	PROVA(distribuzione_ns_param(2, 32, 0.3, 20, 1, "t_ns.txt") > 2);
	PROVA(distribuzione_ns_param(2, 32, 1.5, 20, 1, "t_ns.txt") == -1);
	PROVA(benchmark_percolazione(0.59, 128));
	remove("t_pc.txt"); remove("t_ns.txt");
	printf("%d/%d prove riuscite\n", ok_n, tot);
	return ok_n != tot;
}
