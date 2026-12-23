/*
 * percolazione.h - utilita' e fit (sempre) + tre algoritmi 2D (solo con #define MIALIB_PERCOLAZIONE prima di includere)
 */
#ifndef MIALIB_PERCOLAZIONE_H
#define MIALIB_PERCOLAZIONE_H

#include "../base/comune.h"
#include "../base/rng.h"

/* ===================================================================== */
/* 8. PERCOLAZIONE: UTILITA' E FIT (cluster_eser7)                       */
/* ===================================================================== */

static double nu_teorico(int dim) {
	if(dim==1) return 1.0;
	if(dim==2) return 4.0/3.0;
	if(dim==3) return 0.8765;
	if(dim==4) return 0.689;
	if(dim==5) return 0.571;
	return 0.5;
}

static double pc_teorico(int dim) {
	if(dim==1) return 1.0;
	if(dim==2) return 0.592746;
	if(dim==3) return 0.311608;
	if(dim==4) return 0.196886;
	if(dim==5) return 0.140796;
	if(dim==6) return 0.109017;
	return 1.0/(double)(2*dim-1);
}

// fit lineare pc(L) = pc_inf + amp * L^(-1/nu) (minimi quadrati pesati con 1/err^2; err_vals=NULL: pesi uguali)
typedef struct { double pc_inf, err_pc_inf, amp, chi2_red; } fit_fss_t;   /* risultato di fit_lineare_fss */
typedef struct { double esponente, err_esponente; } fit_pot_t;             /* risultato di fit_potenza_log */

// fit lineare pesato di pc(L) = pc_inf + amp * L^(-1/nu): n punti (L_vals, y_vals, err_vals o NULL), inv_nu = 1/nu;
// scrive in *r pc_inf, la sua incertezza, l'ampiezza e il chi quadro ridotto
static void fit_lineare_fss(int n, const double *L_vals, const double *y_vals, const double *err_vals,
	double inv_nu, fit_fss_t *r_) {
	double *pc_inf=&r_->pc_inf, *err_pc_inf=&r_->err_pc_inf, *amp=&r_->amp, *chi2_red=&r_->chi2_red;
	double W=0, Sx=0, Sy=0;
	for(int i=0;i<n;i++){
		double x=pow(L_vals[i],-inv_nu);
		double w=(err_vals!=NULL && err_vals[i]>0.0)?(1.0/(err_vals[i]*err_vals[i])):1.0;
		W+=w;
		Sx+=w*x;
		Sy+=w*y_vals[i];
	}
	double xm=Sx/W;
	double ym=Sy/W;
	double Sxx=0, Sxy=0;
	for(int i=0;i<n;i++){
		double x=pow(L_vals[i],-inv_nu);
		double w=(err_vals!=NULL && err_vals[i]>0.0)?(1.0/(err_vals[i]*err_vals[i])):1.0;
		double dx=x-xm;
		Sxx+=w*dx*dx;
		Sxy+=w*dx*(y_vals[i]-ym);
	}
	*amp=(Sxx>0.0)?(Sxy/Sxx):0.0;
	*pc_inf=ym-(*amp)*xm;
	double chi2=0.0;
	for(int i=0;i<n;i++){
		double x=pow(L_vals[i],-inv_nu);
		double w=(err_vals!=NULL && err_vals[i]>0.0)?(1.0/(err_vals[i]*err_vals[i])):1.0;
		double r=y_vals[i]-(*pc_inf+(*amp)*x);
		chi2+=w*r*r;
	}
	double dof=(n>2)?(double)(n-2):1.0;
	*chi2_red=chi2/dof;
	double var_pc=(Sxx>0.0)?(1.0/W+(xm*xm)/Sxx):0.0;
	if(err_vals==NULL){
		var_pc*=(*chi2_red);
	}else if(*chi2_red>1.0){
		var_pc*=(*chi2_red);
	}
	*err_pc_inf=(var_pc>0.0)?sqrt(var_pc):0.0;
}

// fit di una legge di potenza Y = c L^esponente (retta in scala log-log); punti con Y<=0 ignorati
// retta in scala log-log: Y = c L^esponente; scrive in *r l'esponente e la sua incertezza (usa solo Y > 0)
static void fit_potenza_log(int n, const double *L_vals, const double *Y_vals, fit_pot_t *r_) {
	double *esponente=&r_->esponente, *err_esponente=&r_->err_esponente;
	double Sx=0, Sy=0;
	int valid=0;
	for(int i=0;i<n;i++){
		if(Y_vals[i]>0.0){
			Sx+=log(L_vals[i]);
			Sy+=log(Y_vals[i]);
			valid++;
		}
	}
	if(valid<2){
		*esponente=0.0;
		*err_esponente=0.0;
		return;
	}
	double xm=Sx/(double)valid;
	double ym=Sy/(double)valid;
	double Sxx=0, Sxy=0;
	for(int i=0;i<n;i++){
		if(Y_vals[i]>0.0){
			double dx=log(L_vals[i])-xm;
			Sxx+=dx*dx;
			Sxy+=dx*(log(Y_vals[i])-ym);
		}
	}
	*esponente=(Sxx>0.0)?(Sxy/Sxx):0.0;
	double c0=ym-(*esponente)*xm;
	double rss=0.0;
	for(int i=0;i<n;i++){
		if(Y_vals[i]>0.0){
			double r=log(Y_vals[i])-(c0+(*esponente)*log(L_vals[i]));
			rss+=r*r;
		}
	}
	double s2=(valid>2)?(rss/(double)(valid-2)):0.0;
	*err_esponente=(Sxx>0.0 && s2>0.0)?sqrt(s2/Sxx):0.0;
}

/* ===================================================================== */
/* 10. PERCOLAZIONE DI SITO 2D: tre algoritmi (percolazione_algoritmi.h) */
/*     Attivo solo con  #define MIALIB_PERCOLAZIONE  prima di includere. */
/*     Reticolo quadrato L x L, bordi aperti, 4 primi vicini.            */
/*     Tutti con la stessa interfaccia: alg(g, &ws, &risultato)          */
/* ===================================================================== */
#ifdef MIALIB_PERCOLAZIONE

#define NESSUNO UINT32_MAX

// genera il reticolo: g[i]=1 (occupato) con probabilita' p
static inline void genera_reticolo(uint8_t *g, uint32_t L, double p, rng_t *r) {
	const size_t N = (size_t)L * L;
	for (size_t i = 0; i < N; ++i) {
		g[i] = (uint8_t)((rng_uniforme(r) < p) ? 1U : 0U);
	}
}

typedef struct {
	size_t n_siti;
	uint64_t *ns;          /* ns[s] = numero di cluster di taglia s, s = 1..N */
	uint64_t n_cluster;
	uint32_t max_cluster;
	bool percola;          /* c'e' un cluster che collega riga 0 e riga L-1 */
} risultato_t;

static inline bool ris_alloca(risultato_t *r, size_t N) {
	r->n_siti = N;
	r->ns = calloc(N + 1U, sizeof(*r->ns));
	r->n_cluster = 0;
	r->max_cluster = 0;
	r->percola = false;
	return r->ns != NULL;
}

static inline void ris_libera(risultato_t *r) {
	free(r->ns);
	r->ns = NULL;
}

static inline void ris_azzera(risultato_t *r) {
	memset(r->ns, 0, (r->n_siti + 1U) * sizeof(*r->ns));
	r->n_cluster = 0;
	r->max_cluster = 0;
	r->percola = false;
}

static inline void ris_registra(risultato_t *r, uint32_t s) {
	r->ns[s]++;
	r->n_cluster++;
	if (s > r->max_cluster) {
		r->max_cluster = s;
	}
}

/* Area di lavoro riusabile tra chiamate (evita malloc dentro i confronti). */
typedef struct {
	uint32_t L;
	size_t N;
	uint32_t *a, *b, *c, *d, *e;
	uint8_t *m, *m2;
} ws_t;

static inline void ws_libera(ws_t *w) {
	free(w->a); free(w->b); free(w->c); free(w->d); free(w->e);
	free(w->m); free(w->m2);
	memset(w, 0, sizeof(*w));
}

static inline bool ws_alloca(ws_t *w, uint32_t L) {
	memset(w, 0, sizeof(*w));
	if (L == 0U || L > 65535U) {
		return false;
	}
	w->L = L;
	w->N = (size_t)L * L;
	w->a = malloc(w->N * sizeof(*w->a));
	w->b = malloc(w->N * sizeof(*w->b));
	w->c = malloc(w->N * sizeof(*w->c));
	w->d = malloc(w->N * sizeof(*w->d));
	w->e = malloc(w->N * sizeof(*w->e));
	w->m = malloc(w->N);
	w->m2 = malloc(w->N);
	if (!w->a || !w->b || !w->c || !w->d || !w->e || !w->m || !w->m2) {
		ws_libera(w);
		return false;
	}
	return true;
}

typedef void (*algoritmo_fn)(const uint8_t *, ws_t *, risultato_t *);

/* 1. Burning algorithm / BFS: un cluster alla volta, ricerca locale. */
static void alg_burning_bfs(const uint8_t *g, ws_t *w, risultato_t *res) {
	const uint32_t L = w->L;
	const size_t N = w->N;
	uint32_t *coda = w->a;
	uint8_t *visitato = w->m;
	memset(visitato, 0, N);
	for (size_t i = 0; i < N; ++i) {
		if (g[i] == 0U || visitato[i] != 0U) {
			continue;
		}
		size_t testa = 0;
		size_t fine = 0;
		bool alto = false;
		bool basso = false;
		visitato[i] = 1U;
		coda[fine++] = (uint32_t)i;
		while (testa < fine) {
			const uint32_t cur = coda[testa++];
			const uint32_t r = cur / L;
			const uint32_t c = cur % L;
			if (r == 0U) { alto = true; }
			if (r + 1U == L) { basso = true; }
			if (r > 0U) {
				const uint32_t n = cur - L;
				if (g[n] != 0U && visitato[n] == 0U) { visitato[n] = 1U; coda[fine++] = n; }
			}
			if (r + 1U < L) {
				const uint32_t n = cur + L;
				if (g[n] != 0U && visitato[n] == 0U) { visitato[n] = 1U; coda[fine++] = n; }
			}
			if (c > 0U) {
				const uint32_t n = cur - 1U;
				if (g[n] != 0U && visitato[n] == 0U) { visitato[n] = 1U; coda[fine++] = n; }
			}
			if (c + 1U < L) {
				const uint32_t n = cur + 1U;
				if (g[n] != 0U && visitato[n] == 0U) { visitato[n] = 1U; coda[fine++] = n; }
			}
		}
		ris_registra(res, (uint32_t)fine);
		if (alto && basso) { res->percola = true; }
	}
}

/*
 * 2. Algoritmo a 4 puntatori (liste concatenate, scansione raster).
 * Per ogni sito occupato i:
 *   prossimo[i]     : sito successivo nella lista del suo cluster (o NESSUNO)
 *   precedente[i]   : sito precedente nella lista (o NESSUNO)
 *   antenata[i]     : testa (etichetta) del cluster a cui i appartiene
 *   discendente[i]  : (solo per la testa) ultimo elemento della lista, cosi' la concatenazione di due liste costa O(1)
 *   dim[t]          : (solo per la testa t) taglia del cluster
 * Fusione di due cluster: si percorre la lista del piu' PICCOLO aggiornando 'antenata', poi la si aggancia in coda alla lista del piu' grande.
 * NOTA (mia, originale): questa e' la mia lettura dei 4 puntatori; va confrontata con la sezione 13.5 del libro di testo.
 */
static uint32_t lista_fondi(ws_t *w, uint32_t ha, uint32_t hb) {
	uint32_t *prossimo = w->a;
	uint32_t *precedente = w->b;
	uint32_t *antenata = w->c;
	uint32_t *discendente = w->d;
	uint32_t *dim = w->e;
	uint32_t grande = ha;
	uint32_t piccolo = hb;
	if (dim[ha] < dim[hb]) {
		grande = hb;
		piccolo = ha;
	}
	for (uint32_t j = piccolo; j != NESSUNO; j = prossimo[j]) {
		antenata[j] = grande;
	}
	const uint32_t coda_grande = discendente[grande];
	prossimo[coda_grande] = piccolo;
	precedente[piccolo] = coda_grande;
	discendente[grande] = discendente[piccolo];
	dim[grande] += dim[piccolo];
	dim[piccolo] = 0U;
	return grande;
}

static void alg_4puntatori(const uint8_t *g, ws_t *w, risultato_t *res) {
	const uint32_t L = w->L;
	const size_t N = w->N;
	uint32_t *prossimo = w->a;
	uint32_t *precedente = w->b;
	uint32_t *antenata = w->c;
	uint32_t *discendente = w->d;
	uint32_t *dim = w->e;
	for (size_t k = 0; k < N; ++k) {
		if (g[k] == 0U) {
			continue;
		}
		const uint32_t i = (uint32_t)k;
		const uint32_t r = i / L;
		const uint32_t c = i % L;
		uint32_t ha = NESSUNO;
		uint32_t hb = NESSUNO;
		if (r > 0U && g[i - L] != 0U) { ha = antenata[i - L]; }
		if (c > 0U && g[i - 1U] != 0U) { hb = antenata[i - 1U]; }
		if (ha == NESSUNO && hb == NESSUNO) {
			prossimo[i] = NESSUNO;
			precedente[i] = NESSUNO;
			antenata[i] = i;
			discendente[i] = i;
			dim[i] = 1U;
			continue;
		}
		uint32_t testa;
		if (ha == NESSUNO) {
			testa = hb;
		} else if (hb == NESSUNO || ha == hb) {
			testa = ha;
		} else {
			testa = lista_fondi(w, ha, hb);
		}
		/* aggancia i in coda alla lista di 'testa' */
		const uint32_t coda = discendente[testa];
		prossimo[coda] = i;
		precedente[i] = coda;
		prossimo[i] = NESSUNO;
		antenata[i] = testa;
		discendente[testa] = i;
		dim[testa]++;
	}
	uint8_t *marca = w->m2;
	memset(marca, 0, N);
	for (size_t k = 0; k < N; ++k) {
		if (g[k] != 0U && antenata[k] == (uint32_t)k) {
			ris_registra(res, dim[k]);
		}
	}
	for (uint32_t j = 0; j < L; ++j) {
		if (g[j] != 0U) { marca[antenata[j]] = 1U; }
	}
	const size_t base = (size_t)(L - 1U) * L;
	for (uint32_t j = 0; j < L; ++j) {
		if (g[base + j] != 0U && marca[antenata[base + j]] != 0U) {
			res->percola = true;
		}
	}
}

/* 3. Union-Find con path compression e union by rank. */
static inline uint32_t uf_trova(uint32_t *padre, uint32_t x) {
	uint32_t radice = x;
	while (padre[radice] != radice) {
		radice = padre[radice];
	}
	while (padre[x] != radice) {
		const uint32_t succ = padre[x];
		padre[x] = radice;
		x = succ;
	}
	return radice;
}

static inline void uf_unisci(ws_t *w, uint32_t a, uint32_t b) {
	uint32_t *padre = w->a;
	uint32_t *dim = w->b;
	uint8_t *rango = w->m;
	uint32_t ra = uf_trova(padre, a);
	uint32_t rb = uf_trova(padre, b);
	if (ra == rb) {
		return;
	}
	if (rango[ra] < rango[rb]) {
		const uint32_t t = ra;
		ra = rb;
		rb = t;
	}
	padre[rb] = ra;
	dim[ra] += dim[rb];
	if (rango[ra] == rango[rb]) {
		rango[ra]++;
	}
}

static void alg_union_find(const uint8_t *g, ws_t *w, risultato_t *res) {
	const uint32_t L = w->L;
	const size_t N = w->N;
	uint32_t *padre = w->a;
	uint32_t *dim = w->b;
	uint8_t *rango = w->m;
	uint8_t *marca = w->m2;
	for (size_t k = 0; k < N; ++k) {
		if (g[k] == 0U) {
			continue;
		}
		const uint32_t i = (uint32_t)k;
		const uint32_t r = i / L;
		const uint32_t c = i % L;
		padre[i] = i;
		dim[i] = 1U;
		rango[i] = 0U;
		if (r > 0U && g[i - L] != 0U) { uf_unisci(w, i, i - L); }
		if (c > 0U && g[i - 1U] != 0U) { uf_unisci(w, i, i - 1U); }
	}
	memset(marca, 0, N);
	for (size_t k = 0; k < N; ++k) {
		if (g[k] != 0U && padre[k] == (uint32_t)k) {
			ris_registra(res, dim[k]);
		}
	}
	for (uint32_t j = 0; j < L; ++j) {
		if (g[j] != 0U) { marca[uf_trova(padre, j)] = 1U; }
	}
	const size_t base = (size_t)(L - 1U) * L;
	for (uint32_t j = 0; j < L; ++j) {
		if (g[base + j] != 0U &&
			marca[uf_trova(padre, (uint32_t)(base + j))] != 0U) {
			res->percola = true;
		}
	}
}

/* tempi dei tre algoritmi per L = 16, 32, 64, ... <= Lmax, sullo stesso reticolo.
 * Restituisce 1 se i tre danno sempre lo stesso risultato, 0 se no o se manca memoria. */
static int benchmark_percolazione(double p_occ, uint32_t Lmax) {
	const algoritmo_fn alg[3] = { alg_burning_bfs, alg_4puntatori, alg_union_find };
	int uguali = 1;
	printf("%8s %14s %14s %14s\n", "L", "burning [s]", "4puntatori [s]", "union-find [s]");
	for (uint32_t L = 16; L <= Lmax; L *= 2) {
		const size_t N = (size_t)L * L;
		uint8_t *g = malloc(N);
		ws_t w;
		risultato_t r[3];
		int ok = g != NULL && ws_alloca(&w, L);
		if (!ok) { free(g); return 0; }
		rng_t rng;
		rng_inizializza(&rng, L);
		genera_reticolo(g, L, p_occ, &rng);
		int rip = (int)(4000000 / N) + 1;
		printf("%8u", (unsigned)L);
		for (int a = 0; a < 3; a++) {
			if (!ris_alloca(&r[a], N)) uguali = ok = 0;
			if (!ok) continue;
			clock_t t0 = clock();
			for (int i = 0; i < rip; i++) {
				ris_azzera(&r[a]);
				alg[a](g, &w, &r[a]);
			}
			printf(" %14.3e", (double)(clock() - t0) / CLOCKS_PER_SEC / rip);
			if (a > 0 && (r[a].n_cluster != r[0].n_cluster || r[a].max_cluster != r[0].max_cluster ||
					r[a].percola != r[0].percola || memcmp(r[a].ns, r[0].ns, (N + 1) * sizeof(*r[0].ns)) != 0))
				uguali = 0;
		}
		printf("\n");
		if (ok) for (int a = 0; a < 3; a++) ris_libera(&r[a]);
		ws_libera(&w);
		free(g);
		if (!ok) return 0;
	}
	return uguali;
}

#endif /* MIALIB_PERCOLAZIONE */

#endif /* MIALIB_PERCOLAZIONE_H */
