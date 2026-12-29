/*
 * Test delle funzioni ricavate dai programmi eser* (numeri.h, casuale.h, benchmark.h, ...).
 * Ogni controllo e' provato due volte: con il valore atteso giusto deve passare, con uno alterato deve fallire.
 * Compilare:  gcc -Wall -Wextra -std=c11 -I../include test_eser.c -o test_eser -lm
 */
#include <mialib/mialib.h>

static int n_tot = 0, n_ok = 0;

static void controllo(const char *nome, double calcolato, double atteso, double tol) {
	int giusto = fabs(calcolato - atteso) <= tol * (1.0 + fabs(atteso));
	double alt = atteso * 1.1 + 0.1;
	int alterato_passa = fabs(calcolato - alt) <= tol * (1.0 + fabs(alt));
	n_tot++;
	if (giusto && !alterato_passa) n_ok++;
	else printf("  NON VERIFICATO: %s (calcolato %.10g, atteso %.10g)\n", nome, calcolato, atteso);
}

/* --- gruppo 1: numeri, random walk, benchmark --- */
static void gruppo_numeri(void) {
	/* primi fino a 100: sono 25 (crivello di Eratostene calcolato a parte) */
	long long d[100];
	long long m = primi(100, d);
	printf("\n");
	controllo("primi(100): 25 primi", (double)m, 25, 0);
	controllo("primi(100): l'ultimo e' 97", (double)d[m - 1], 97, 0);
	long long m2 = primi(2, d);
	controllo("primi(2): solo il 2", (double)m2, 1, 0);
	controllo("ccr(0)=1, ccr(9)=1", ccr(0) + ccr(9), 2, 0);
	controllo("ccr(12345)=5", ccr(12345), 5, 0);
	controllo("ccr(-1000)=4", ccr(-1000), 4, 0);
	controllo("ccr(9223372036854775807)=19", ccr(9223372036854775807LL), 19, 0);
	int c2[] = {1, 0, 1, 1};   /* 1011 in base 2 = 11 */
	controllo("base_a_10(2, 1011) = 11", (double)base_a_10(2, 4, c2), 11, 0);
	int c16[] = {2, 15};       /* 2F in base 16 = 47 */
	controllo("base_a_10(16, 2F) = 47", (double)base_a_10(16, 2, c16), 47, 0);
	int out[64];
	int nn = base_da_10(47, 16, out);
	controllo("base_da_10(47,16): 2 cifre", nn, 2, 0);
	controllo("base_da_10(47,16) = 2F", out[0] * 100 + out[1], 215, 0);
	nn = base_da_10(0, 7, out);
	controllo("base_da_10(0,7) = una cifra 0", nn * 10 + out[0], 10, 0);
	nn = base_da_10(255, 2, out);
	controllo("base_da_10(255,2): 8 cifre tutte 1", nn, 8, 0);
	int tutte_uno = 1; for (int i = 0; i < nn; i++) if (out[i] != 1) tutte_uno = 0;
	controllo("255 in base 2 = 11111111", tutte_uno, 1, 0);
	/* andata e ritorno su molti numeri e basi */
	int ritorno_ok = 1;
	for (long long s = 0; s < 3000; s += 7)
		for (int l = 2; l <= 16; l++) {
			int k = base_da_10(s, l, out);
			if (base_a_10(l, k, out) != s) ritorno_ok = 0;
		}
	controllo("base_da_10 poi base_a_10 ridanno il numero (3000 numeri x 15 basi)", ritorno_ok, 1, 0);
	/* periodo LCG: forza bruta indipendente (si cerca il ciclo salvando tutti gli stati) */
	controllo("periodo_lcg(7,7,10,7) = 4", (double)periodo_lcg(7, 7, 10, 7), 4, 0);
	controllo("periodo_lcg(1,1,10,0) = 10", (double)periodo_lcg(1, 1, 10, 0), 10, 0);
	controllo("periodo_lcg(5,3,16,0) = 16 (pieno)", (double)periodo_lcg(5, 3, 16, 0), 16, 0);
	controllo("periodo_lcg(1,0,10,3) = 1 (punto fisso)", (double)periodo_lcg(1, 0, 10, 3), 1, 0);
}

static void gruppo_casuale(void) {
	/* random walk 1D: ogni passo e' +-1, la terza colonna e' x^2, il numero di righe e' L */
	random_walk_lrand48("/tmp/mialib_rw.txt", 2000, 9);
	FILE *f = fopen("/tmp/mialib_rw.txt", "r");
	long long j, x, x2, xp = 0; int righe = 0, passo_ok = 1, quad_ok = 1;
	while (f && fscanf(f, "%lld %lld %lld", &j, &x, &x2) == 3) {
		if (j != righe) passo_ok = 0;
		if (llabs(x - xp) != 1) passo_ok = 0;
		if (x2 != x * x) quad_ok = 0;
		xp = x; righe++;
	}
	if (f) fclose(f);
	controllo("random_walk_lrand48: 2000 righe", righe, 2000, 0);
	controllo("random_walk_lrand48: passi +-1 e numerati", passo_ok, 1, 0);
	controllo("random_walk_lrand48: x^2 giusto", quad_ok, 1, 0);
	/* stesso seme -> stesso file */
	random_walk_lrand48("/tmp/mialib_rw2.txt", 2000, 9);
	int uguali = system("cmp -s /tmp/mialib_rw.txt /tmp/mialib_rw2.txt") == 0;
	controllo("random_walk_lrand48: stesso seme, stesso file", uguali, 1, 0);
	/* ensemble 1D: <x^2> a t=1500 vicino a t (diffusione), <x> vicino a 0 */
	random_walk_ensemble_lcg("/tmp/mialib_ens.txt", 1500, 3);
	f = fopen("/tmp/mialib_ens.txt", "r");
	double t, mx = 0, mx2 = 0, tl = 0, mxl = 0, mx2l = 0; int n = 0;
	while (f && fscanf(f, "%lf %lf %lf", &t, &mx, &mx2) == 3) { tl = t; mxl = mx; mx2l = mx2; n++; }
	if (f) fclose(f);
	controllo("ensemble 1D: 1500 righe", n, 1500, 0);
	controllo("ensemble 1D: <x^2>(t) ~ t entro il 10%", fabs(mx2l / (tl + 1) - 1) < 0.10, 1, 0);
	controllo("ensemble 1D: <x> ~ 0 (sotto 4 sigma)", fabs(mxl) < 4 * sqrt(tl / MIALIB_NCAMMINATORI), 1, 0);
	/* ensemble 2D: <r^2>(t) ~ 2t (due coordinate), scritto ogni p=10 passi */
	random_walk_ensemble_lcg_2D("/tmp/mialib_ens2.txt", 1500, 5, 10);
	f = fopen("/tmp/mialib_ens2.txt", "r");
	double mx_, my_, mr2 = 0, mr2l = 0; n = 0; tl = 0;
	while (f && fscanf(f, "%lf %lf %lf %lf", &t, &mx_, &my_, &mr2) == 4) { tl = t; mr2l = mr2; n++; }
	if (f) fclose(f);
	controllo("ensemble 2D: 150 righe (1 ogni 10 passi)", n, 150, 0);
	controllo("ensemble 2D: <r^2>(t) ~ 2t entro il 10%", fabs(mr2l / (2 * (tl + 1)) - 1) < 0.10, 1, 0);
	/* argomenti facoltativi: senza seed vale quello predefinito (0 per random_walk_lrand48, 1 per gli ensemble); senza ogni vale 1 */
	random_walk_lrand48("/tmp/mialib_rwa.txt", 300, 0); random_walk_lrand48("/tmp/mialib_rwb.txt", 300);
	controllo("random_walk_lrand48(nome,passi) = seed 0", system("cmp -s /tmp/mialib_rwa.txt /tmp/mialib_rwb.txt") == 0, 1, 0);
	random_walk_lrand48("/tmp/mialib_rwb.txt", 300, 4);
	controllo("random_walk_lrand48: un altro seme da' un altro file", system("cmp -s /tmp/mialib_rwa.txt /tmp/mialib_rwb.txt") != 0, 1, 0);
	random_walk_ensemble_lcg("/tmp/mialib_rwa.txt", 200, 1); random_walk_ensemble_lcg("/tmp/mialib_rwb.txt", 200);
	controllo("random_walk_ensemble_lcg(nome,passi) = seed 1", system("cmp -s /tmp/mialib_rwa.txt /tmp/mialib_rwb.txt") == 0, 1, 0);
	random_walk_ensemble_lcg_2D("/tmp/mialib_rwa.txt", 200, 1, 1); random_walk_ensemble_lcg_2D("/tmp/mialib_rwb.txt", 200);
	controllo("random_walk_ensemble_lcg_2D(nome,passi) = seed 1, ogni 1", system("cmp -s /tmp/mialib_rwa.txt /tmp/mialib_rwb.txt") == 0, 1, 0);
	random_walk_ensemble_lcg_2D("/tmp/mialib_rwb.txt", 200, 1);
	controllo("random_walk_ensemble_lcg_2D(nome,passi,seed) = ogni 1", system("cmp -s /tmp/mialib_rwa.txt /tmp/mialib_rwb.txt") == 0, 1, 0);
	random_walk_ensemble_lcg_2D("/tmp/mialib_rwb.txt", 200, 1, 10);
	controllo("random_walk_ensemble_lcg_2D con ogni=10 da' un file diverso", system("cmp -s /tmp/mialib_rwa.txt /tmp/mialib_rwb.txt") != 0, 1, 0);
	remove("/tmp/mialib_rwa.txt"); remove("/tmp/mialib_rwb.txt");
	remove("/tmp/mialib_rw.txt"); remove("/tmp/mialib_rw2.txt"); remove("/tmp/mialib_ens.txt"); remove("/tmp/mialib_ens2.txt");
}

static void gruppo_benchmark(void) {
	double t1 = benchmark_matrix(64);
	double t2 = benchmark_math(100000);
	controllo("benchmark_matrix(64): tempo non negativo", t1 >= 0 && t1 < 5, 1, 0);
	controllo("benchmark_math(100000): tempo non negativo", t2 >= 0 && t2 < 5, 1, 0);
}

/* --- gruppo 2: N corpi --- */
static void gruppo_nbody(void) {
	/* due corpi, G=1: a = M_j/r^2 verso l'altro */
	double M2[2] = {2, 3};
	ncorpi_t s2 = {2, 2, M2, 1.0, 0.001, 1.0, 1, 0, 0};
	double x2[4] = {0, 0, 2, 0}, C2[4], K2[2];
	acc_n(&s2, C2, x2);
	controllo("acc_n: corpo 0 verso il corpo 1 = 3/4", C2[0], 0.75, 1e-12);
	controllo("acc_n: corpo 1 verso il corpo 0 = -2/4", C2[2], -0.5, 1e-12);
	controllo("acc_n: componente y nulla", C2[1] + C2[3], 0, 1e-12);
	controllo("acc_n: quantita' di moto M0*a0 + M1*a1 = 0", 2 * C2[0] + 3 * C2[2], 0, 1e-12);
	double v2[4] = {0, 1, 0, -2};
	double E = en_n(&s2, K2, x2, v2);
	/* cinetica 0.5*2*1 + 0.5*3*4 = 7, potenziale -G*2*3/2 = -3 */
	controllo("en_n: energia totale 7-3=4", E, 4, 1e-12);
	controllo("en_n: cinetica del corpo 1 = 6", K2[1], 6, 1e-12);
	/* tre corpi uguali in 3D: somma delle forze nulla */
	double M3[3] = {1, 2, 3};
	ncorpi_t s3 = {3, 3, M3, 1.0, 0.001, 1.0, 1, 0, 0};
	double x3[9] = {0, 0, 0, 1, 0.5, 0, -0.3, 2, 1}, C3[9];
	acc_n(&s3, C3, x3);
	double sx = 0, sy = 0, sz = 0;
	for (int i = 0; i < 3; i++) { sx += M3[i] * C3[3 * i]; sy += M3[i] * C3[3 * i + 1]; sz += M3[i] * C3[3 * i + 2]; }
	controllo("acc_n 3 corpi 3D: forza totale nulla", fabs(sx) + fabs(sy) + fabs(sz), 0, 1e-12);
	/* orbita circolare: M0=1 al centro (fermo), corpo leggero a r=1 con v=1: periodo 2*pi, energia costante.
	   Il corpo centrale ha massa 1 e quello leggero 1e-12, quindi il centro resta fermo. */
	double Mc[2] = {1, 1e-12};
	double passo = 0.001, Tfin = 2 * M_PI;
	const char *nomi[4] = {"/tmp/mialib_ec.txt", "/tmp/mialib_e.txt", "/tmp/mialib_ver.txt", "/tmp/mialib_rk4.txt"};
	double errpos[4], errE[4];
	for (int m = 0; m < 4; m++) {
		ncorpi_t sc = {2, 2, Mc, 1.0, passo, Tfin, 1, 0, 0};
		double x[4] = {0, 0, 1, 0}, v[4] = {0, 0, 0, 1};
		if (m == 0) EC_n(&sc, 0, x, v, nomi[m]);
		if (m == 1) E_n(&sc, 0, x, v, nomi[m]);
		if (m == 2) VER_n(&sc, 0, x, v, nomi[m]);
		if (m == 3) RK4_n(&sc, 0, x, v, nomi[m]);
		/* dopo n passi con t=n*dt >= T: n = ceil(T/dt) = 6284, tempo 6.284 (poco piu' di un periodo): confronto con la soluzione esatta */
		double tn = ceil(Tfin / passo) * passo;
		errpos[m] = hypot(x[2] - cos(tn), x[3] - sin(tn));
		FILE *f = fopen(nomi[m], "r");
		double t, a, b, c, d2, dE, emax = 0;
		while (f && fscanf(f, "%lf %lf %lf %lf %lf %lf", &t, &a, &b, &c, &d2, &dE) == 6) if (fabs(dE) > emax) emax = fabs(dE);
		if (f) fclose(f);
		errE[m] = emax;
	}
	controllo("RK4_n: dopo 1 periodo la posizione e' esatta (errore < 1e-8)", errpos[3] < 1e-8, 1, 0);
	controllo("VER_n: errore di posizione < 1e-5", errpos[2] < 1e-5, 1, 0);
	controllo("EC_n: errore di posizione < 0.01", errpos[0] < 0.01, 1, 0);
	controllo("E_n (Eulero): errore piu' grande di Eulero-Cromer", errpos[1] > errpos[0], 1, 0);
	controllo("RK4_n: errore piu' piccolo di VER_n", errpos[3] < errpos[2], 1, 0);
	controllo("RK4_n conserva l'energia (< 1e-6, risoluzione del file)", errE[3] < 1e-6, 1, 0);
	controllo("VER_n conserva l'energia (< 1e-6)", errE[2] < 1e-6, 1, 0);
	controllo("E_n (Eulero) non conserva l'energia (> 1e-4)", errE[1] > 1e-4, 1, 0);
	/* il file ha 2 righe per ogni passo scritto (una per corpo) */
	FILE *f = fopen(nomi[3], "r"); int righe = 0; char buf[256];
	while (f && fgets(buf, sizeof buf, f)) righe++;
	if (f) fclose(f);
	controllo("RK4_n: 2 righe (due corpi) per 6284 passi", righe, 2 * 6284, 0);
	for (int m = 0; m < 4; m++) remove(nomi[m]);
	/* scrive ogni ogni=100 passi */
	{
		ncorpi_t sc = {2, 2, Mc, 1.0, passo, Tfin, 100, 0, 0};
		double x[4] = {0, 0, 1, 0}, v[4] = {0, 0, 0, 1};
		RK4_n(&sc, 0, x, v, "/tmp/mialib_rk4b.txt");
		f = fopen("/tmp/mialib_rk4b.txt", "r"); righe = 0;
		while (f && fgets(buf, sizeof buf, f)) righe++;
		if (f) fclose(f);
		controllo("RK4_n ogni 100 passi: 2*63 righe", righe, 2 * 63, 0);
		remove("/tmp/mialib_rk4b.txt");
	}
	/* senza nome il file si chiama come lo legge mialib.grafici: cromer.txt, eulero.txt, verlet.txt, RK4.txt */
	{
		ncorpi_t sc = {2, 2, Mc, 1.0, passo, 1.0, 10, 0, 0};
		double xa[4] = {0, 0, 1, 0}, va[4] = {0, 0, 0, 1}, xb[4] = {0, 0, 1, 0}, vb[4] = {0, 0, 0, 1};
		RK4_n(&sc, 0, xa, va, "/tmp/mialib_cmp.txt");
		RK4_n(&sc, 0, xb, vb);
		controllo("RK4_n senza nome: scrive RK4.txt uguale a quello con il nome", system("cmp -s /tmp/mialib_cmp.txt RK4.txt") == 0, 1, 0);
		EC_n(&sc, 0, xb, vb); E_n(&sc, 0, xb, vb); VER_n(&sc, 0, xb, vb);
		FILE *f1 = fopen("cromer.txt", "r"), *f2 = fopen("eulero.txt", "r"), *f3 = fopen("verlet.txt", "r");
		controllo("EC_n, E_n, VER_n senza nome: cromer.txt, eulero.txt, verlet.txt", f1 && f2 && f3, 1, 0);
		if (f1) fclose(f1);
		if (f2) fclose(f2);
		if (f3) fclose(f3);
		remove("RK4.txt"); remove("cromer.txt"); remove("eulero.txt"); remove("verlet.txt"); remove("/tmp/mialib_cmp.txt");
	}
}

/* --- gruppo 3: gas reticolare --- */
static int gas_coerente(const gas_t *g) {
	/* Q ha esattamente npart celle occupate, ognuna corrisponde a una particella; coordinate nel reticolo */
	const int *Q = g->Q, *O = g->O;
	int occ = 0, ok = 1;
	for (int i = 0; i < gas_siti(g); i++) occ += Q[i];
	if (occ != g->npart) ok = 0;
	for (int n = 0; n < g->npart; n++) {
		for (int j = 0; j < g->dim; j++) if (O[n * g->dim + j] < 0 || O[n * g->dim + j] >= g->lato) ok = 0;
		if (ok && !Q[gas_indice(g, O + n * g->dim)]) ok = 0;
		for (int m = 0; m < n && ok; m++) if (gas_indice(g, O + n * g->dim) == gas_indice(g, O + m * g->dim)) ok = 0;
	}
	return ok;
}

static void gruppo_gas(void) {
	gas_t g = {2, 10, 37, 0, NULL, NULL, NULL, NULL, 0};   /* gasret.c: D=2, L=10, N=37 */
	srand48(1);
	genera_oggetti(&g);
	controllo("genera_oggetti: alloca Q e O", g.Q != NULL && g.O != NULL, 1, 0);
	controllo("genera_oggetti: 37 celle occupate, tutte distinte, nel reticolo", gas_coerente(&g), 1, 0);
	/* passi uniformi: invariante a ogni passo; ogni passo sposta al piu' di 1 */
	int invariante = 1, salto_ok = 1, rif_somma = 0;
	long T = 200000;
	int *O0 = malloc(sizeof(int) * g.npart * g.dim);
	for (long t = 0; t < T; t++) {
		memcpy(O0, g.O, sizeof(int) * g.npart * g.dim);
		rif_somma += passo_gas(&g);
		int mossi = 0;
		for (int i = 0; i < g.npart * g.dim; i++) if (g.O[i] != O0[i]) { mossi++; int dd = abs(g.O[i] - O0[i]); if (dd != 1 && dd != g.lato - 1) salto_ok = 0; }
		if (mossi > 1) salto_ok = 0;
		if (t % 5000 == 0 && !gas_coerente(&g)) invariante = 0;
	}
	controllo("passo_gas: Q e O restano coerenti", invariante && gas_coerente(&g), 1, 0);
	controllo("passo_gas: ogni passo sposta una coordinata di 1 (periodico)", salto_ok, 1, 0);
	controllo("passo_gas: g.rifiutate = somma dei valori restituiti", (double)g.rifiutate, (double)rif_somma, 0);
	double acc = (double)(T - g.rifiutate) / T, teo = 1 - (g.npart - 1) / (double)(gas_siti(&g) - 1);
	controllo("passo_gas: frazione accettata = teorica 1-(N-1)/(L^D-1) (entro 0.01)", fabs(acc - teo) < 0.01, 1, 0);
	/* mosse pesate con potenziale nullo = uniformi; genera_oggetti azzera il contatore e riusa gli array */
	int *Q_prima = g.Q;
	genera_oggetti(&g);
	controllo("genera_oggetti due volte: riusa gli array e azzera il contatore", g.Q == Q_prima && g.rifiutate == 0, 1, 0);
	for (long t = 0; t < T; t++) passo_gas_pesato(&g);
	acc = (double)(T - g.rifiutate) / T;
	controllo("passo_gas_pesato senza potenziale: frazione accettata teorica", fabs(acc - teo) < 0.01, 1, 0);
	controllo("passo_gas_pesato: coerente", gas_coerente(&g), 1, 0);
	/* con potenziale parabolico le particelle si addensano al centro: raggio medio dimezza */
	gas_t gp = {2, 30, 50, 0.05, V_parabolico, NULL, NULL, NULL, 0};   /* come gasret1.c */
	genera_oggetti(&gp);
	double r0 = 0, r1 = 0;
	for (int n = 0; n < gp.npart; n++) r0 += hypot(gp.O[2 * n] - 15, gp.O[2 * n + 1] - 15) / gp.npart;
	for (long t = 0; t < 400000; t++) passo_gas_pesato(&gp);
	for (int n = 0; n < gp.npart; n++) r1 += hypot(gp.O[2 * n] - 15, gp.O[2 * n + 1] - 15) / gp.npart;
	controllo("potenziale parabolico: raggio medio finale < 60% di quello iniziale", r1 < 0.6 * r0, 1, 0);
	controllo("potenziale parabolico: coerente", gas_coerente(&gp), 1, 0);
	/* potenziale a guscio: le particelle si portano vicino al raggio L/(2 sqrt2) = 10.6 per L=30 */
	gas_t gg = {2, 30, 50, 0.05, V_guscio, NULL, NULL, NULL, 0};
	genera_oggetti(&gg);
	for (long t = 0; t < 400000; t++) passo_gas_pesato(&gg);
	r1 = 0; for (int n = 0; n < gg.npart; n++) r1 += hypot(gg.O[2 * n] - 15, gg.O[2 * n + 1] - 15) / gg.npart;
	controllo("potenziale a guscio: raggio medio vicino a L/(2 sqrt2)=10.6 (entro 1.5)", fabs(r1 - 30 / (2 * sqrt(2.0))) < 1.5, 1, 0);
	/* campo rotore: coerenza */
	gas_t gf = {2, 30, 50, 0.05, V_guscio, f_rotore, NULL, NULL, 0};
	genera_oggetti(&gf);
	for (long t = 0; t < 20000; t++) passo_gas_pesato(&gf);
	controllo("campo rotore: coerente", gas_coerente(&gf), 1, 0);
	/* scrittura frame: D righe di N valori e riga vuota; rilettura = O */
	FILE *fp = fopen("/tmp/mialib_gas.txt", "w");
	scrivi_posizioni(&g, fp); fclose(fp);
	fp = fopen("/tmp/mialib_gas.txt", "r");
	int rilettura = 1, v;
	for (int j = 0; j < g.dim; j++) for (int n = 0; n < g.npart; n++) { if (fscanf(fp, "%d", &v) != 1 || v != g.O[n * g.dim + j]) rilettura = 0; }
	fclose(fp); remove("/tmp/mialib_gas.txt");
	controllo("scrivi_posizioni: rilettura uguale alle posizioni", rilettura, 1, 0);
	/* D=4 (gasretV.c usa D=4): coerenza */
	gas_t g4 = {4, 6, 500, 0, NULL, NULL, NULL, NULL, 0};
	genera_oggetti(&g4);
	for (long t = 0; t < 100000; t++) passo_gas(&g4);
	controllo("D=4, L=6, N=500: coerente dopo 100000 passi", gas_coerente(&g4), 1, 0);
	controllo("gas_siti(D=4,L=6)=1296", gas_siti(&g4), 1296, 0);
	gas_libera(&g4);
	controllo("gas_libera: Q e O tornano NULL", g4.Q == NULL && g4.O == NULL, 1, 0);
	gas_libera(&g); gas_libera(&gp); gas_libera(&gg); gas_libera(&gf); free(O0);
}

/* --- gruppo 4: cluster D-dimensionali --- */
/* calcolo indipendente: visita in ampiezza con coda (BFS), etichetta = indice minimo del cluster */
static void bfs_etichette(const retd_t *g, const int *occ, int *et) {
	int tot = retd_siti(g);
	int *coda = malloc(sizeof(int) * tot);
	for (int i = 0; i < tot; i++) et[i] = i;
	char *visto = calloc(tot, 1);
	for (int i = 0; i < tot; i++) {
		if (!occ[i] || visto[i]) continue;
		int a = 0, b = 0; coda[b++] = i; visto[i] = 1;
		while (a < b) {
			int q = coda[a++]; et[q] = i;
			for (int h = 0; h < g->dim; h++) for (int sv = 0; sv < 2; sv++) {
				/* vicino ricalcolato qui con le coordinate, senza usare retd_vicino */
				int pot = 1; for (int u = 0; u < h; u++) pot *= g->lato;
				int c = (q / pot) % g->lato, nc = c + 2 * sv - 1;
				if (nc < 0 || nc >= g->lato) { if (g->riflettente) continue; nc = (nc + g->lato) % g->lato; }
				int d = q + (nc - c) * pot;
				if (occ[d] && !visto[d]) { visto[d] = 1; coda[b++] = d; }
			}
		}
	}
	free(coda); free(visto);
}

static void gruppo_cluster(void) {
	/* caso a mano 2D 4x4, bordo riflettente:  colonna 1 piena + due siti isolati
	   . X . .      cluster: colonna (4 siti, attraversa alto-basso), sito (0,3), sito (2,... ) */
	retd_t g = {2, 4, 1};
	int occ[16] = {0,1,0,1,  0,1,0,0,  0,1,0,0,  0,1,0,1};
	int et[16], dimc[16], es[16];
	int it = etichetta_minimo(&g, occ, et);
	controllo("etichetta_minimo: termina", it >= 1, 1, 0);
	controllo("colonna: tutti i 4 siti hanno la stessa etichetta (1)", et[1] == 1 && et[5] == 1 && et[9] == 1 && et[13] == 1, 1, 0);
	controllo("sito isolato (3) ha etichetta propria", et[3], 3, 0);
	controllo("sito isolato (15) ha etichetta propria", et[15], 15, 0);
	dimensioni_cluster(&g, occ, et, dimc);
	controllo("dimensione del cluster colonna = 4", dimc[1], 4, 0);
	controllo("dimensione cluster isolato = 1", dimc[3] + dimc[15], 2, 0);
	/* asse 0 = x (indice q = x + 4*y): la colonna x=1 va da y=0 a y=3 => attraversa lungo l'asse 1 */
	int nes = cluster_attraversanti(&g, occ, et, es);
	controllo("un solo cluster attraversante", nes, 1, 0);
	controllo("il cluster attraversante e' quello della colonna", es[0], 1, 0);
	/* S sui finiti: due cluster di taglia 1: S = (1+1)/(1+1) = 1 */
	controllo("S dei cluster finiti (due siti isolati) = 1", S_cluster(&g, dimc, es, nes), 1, 1e-12);
	/* S a mano con taglie 1,1,2,3: sum s^2 n_s / sum s n_s = (1+1+4+9)/(1+1+2+3) = 15/7 */
	int dm[16] = {0}; dm[0] = 1; dm[3] = 1; dm[5] = 2; dm[9] = 3;
	controllo("S a mano: taglie 1,1,2,3 -> 15/7", S_cluster(&g, dm, es, 0), 15.0 / 7.0, 1e-12);
	/* periodico: riga 0 piena e' un anello: attraversa lungo l'asse 0 (x=0 e x=3 sulla stessa riga) */
	retd_t gp = {2, 4, 0};
	int occp[16] = {1,1,1,1, 0,0,0,0, 0,0,0,0, 0,0,0,0};
	etichetta_minimo(&gp, occp, et);
	controllo("riga piena periodica: un cluster di 4", (et[0] == et[1] && et[1] == et[2] && et[2] == et[3]) ? 1 : 0, 1, 0);
	nes = cluster_attraversanti(&gp, occp, et, es);
	controllo("riga piena: attraversa lungo x", nes, 1, 0);
	/* bordo periodico unisce i lati: siti (0,0) e (3,0) vicini */
	int occq[16] = {1,0,0,1, 0,0,0,0, 0,0,0,0, 0,0,0,0};
	etichetta_minimo(&gp, occq, et);
	controllo("periodico: (0,0) e (3,0) sono vicini", et[0] == et[3], 1, 0);
	etichetta_minimo(&g, occq, et);
	controllo("riflettente: (0,0) e (3,0) NON sono vicini", et[0] != et[3], 1, 0);
	/* D=1: catena di 5 con buco */
	retd_t g1 = {1, 5, 1};
	int o1[5] = {1,1,0,1,1}, e1[5], d1[5];
	etichetta_minimo(&g1, o1, e1); dimensioni_cluster(&g1, o1, e1, d1);
	controllo("D=1: due cluster di taglia 2", d1[0] == 2 && d1[3] == 2, 1, 0);
	/* D=3 pieno: un solo cluster, attraversa in tutte e 3 le direzioni */
	retd_t g3 = {3, 4, 1};
	int tot3 = retd_siti(&g3);
	int *o3 = malloc(sizeof(int) * tot3), *e3 = malloc(sizeof(int) * tot3), *es3 = malloc(sizeof(int) * tot3);
	for (int i = 0; i < tot3; i++) o3[i] = 1;
	etichetta_puntatori(&g3, o3, e3);
	nes = cluster_attraversanti(&g3, o3, e3, es3);
	controllo("D=3 pieno: 1 cluster attraversante (senza ripetizioni)", nes, 1, 0);
	controllo("D=3 pieno: 64 siti", retd_siti(&g3), 64, 0);
	free(o3); free(e3); free(es3);
	/* confronto con la visita in ampiezza su 300 reticoli casuali (D=2,3,4; periodico e riflettente; p varie) */
	int tutti_uguali = 1, puntatori_uguali = 1, conteggio_ok = 1, n_prove = 0;
	srand48(11);
	for (int D = 2; D <= 4; D++) for (int k = 0; k < 2; k++) for (int prova = 0; prova < 50; prova++) {
		retd_t gr = {D, D == 2 ? 20 : (D == 3 ? 8 : 5), k};
		int tot = retd_siti(&gr);
		int *o = malloc(sizeof(int) * tot), *a = malloc(sizeof(int) * tot), *b = malloc(sizeof(int) * tot), *c = malloc(sizeof(int) * tot);
		double pr = 0.1 + 0.8 * (prova % 10) / 9.0;
		riempi_casuale(&gr, o, (int)(pr * tot));
		int cnt = 0; for (int i = 0; i < tot; i++) cnt += o[i];
		if (cnt != (int)(pr * tot)) conteggio_ok = 0;
		etichetta_minimo(&gr, o, a);
		etichetta_puntatori(&gr, o, b);
		bfs_etichette(&gr, o, c);
		for (int i = 0; i < tot; i++) if (o[i]) { if (a[i] != c[i]) tutti_uguali = 0; if (b[i] != c[i]) puntatori_uguali = 0; }
		n_prove++;
		free(o); free(a); free(b); free(c);
	}
	controllo("300 reticoli: riempi_casuale occupa esattamente N siti", n_prove == 300 && conteggio_ok, 1, 0);
	controllo("300 reticoli: etichetta_minimo = visita in ampiezza", tutti_uguali, 1, 0);
	controllo("300 reticoli: etichetta_puntatori = visita in ampiezza", puntatori_uguali, 1, 0);
}

/* --- gruppo 5: Life D-dimensionale --- */
/* calcolo indipendente: per ogni cella si enumerano i vicini con le coordinate, senza usare le funzioni della libreria */
static void life_brutale(const retd_t *g, const int *in, int *out) {
	int N = retd_siti(g), D = g->dim, L = g->lato;
	for (int n = 0; n < N; n++) {
		int c[8], t = n;
		for (int h = 0; h < D; h++) { c[h] = t % L; t /= L; }
		int vicini = 0, M = 1; for (int h = 0; h < D; h++) M *= 3;
		for (int m = 0; m < M; m++) {
			int tm = m, off[8], zero = 1;
			for (int h = 0; h < D; h++) { off[h] = tm % 3 - 1; tm /= 3; if (off[h]) zero = 0; }
			if (zero) continue;
			int idx = 0, pot = 1;
			for (int h = 0; h < D; h++) {
				int cc = c[h] + off[h];
				if (g->riflettente) { if (cc < 0) cc = -cc; if (cc > L - 1) cc = 2 * (L - 1) - cc; }
				else cc = (cc + L) % L;
				idx += cc * pot; pot *= L;
			}
			vicini += in[idx];
		}
		out[n] = in[n] ? (vicini == 2 || vicini == 3) : (vicini == 3);
	}
}

static void gruppo_lifed(void) {
	/* blinker 5x5 periodico: 3 celle in riga -> verticale -> di nuovo orizzontale */
	retd_t g = {2, 5, 0};
	int st[25] = {0};
	st[2 * 5 + 1] = st[2 * 5 + 2] = st[2 * 5 + 3] = 1;
	int ca = life_passo(&g, st, NULL);
	controllo("blinker: dopo 1 passo e' verticale (x=2, y=1..3)", st[1 * 5 + 2] && st[2 * 5 + 2] && st[3 * 5 + 2] && life_vive(&g, st) == 3, 1, 0);
	controllo("blinker: 4 celle cambiano (2 nascono, 2 muoiono)", ca, 4, 0);
	life_passo(&g, st, NULL);
	controllo("blinker: dopo 2 passi torna orizzontale", st[2 * 5 + 1] && st[2 * 5 + 2] && st[2 * 5 + 3] && life_vive(&g, st) == 3, 1, 0);
	/* blocco 2x2: stazionario, e life_evolvi si ferma */
	retd_t g2 = {2, 20, 0};
	int *b = calloc(400, sizeof(int)), *cb = calloc(400, sizeof(int));
	b[5 * 20 + 5] = b[5 * 20 + 6] = b[6 * 20 + 5] = b[6 * 20 + 6] = 1;
	int passi = life_evolvi(&g2, b, 1000, cb);
	controllo("blocco: life_evolvi si ferma presto (meno di 100 passi)", passi > 2 * 20 && passi < 100, 1, 0);
	controllo("blocco: 4 celle vive, nessuna cella ha mai cambiato", life_vive(&g2, b) == 4 && cb[5 * 20 + 5] == 0, 1, 0);
	/* griglia morta: si ferma subito */
	int *m0 = calloc(400, sizeof(int));
	controllo("griglia morta: life_evolvi restituisce 1", life_evolvi(&g2, m0, 1000, NULL), 1, 0);
	/* glider su toro 12x12: dopo 4 passi e' traslato di (1,1) */
	retd_t g3 = {2, 12, 0};
	int *gl = calloc(144, sizeof(int));
	int celle[5][2] = {{1,0},{2,1},{0,2},{1,2},{2,2}};
	for (int i = 0; i < 5; i++) gl[celle[i][1] * 12 + celle[i][0]] = 1;
	for (int i = 0; i < 4; i++) life_passo(&g3, gl, NULL);
	int glider_ok = life_vive(&g3, gl) == 5;
	for (int i = 0; i < 5; i++) if (!gl[(celle[i][1] + 1) * 12 + celle[i][0] + 1]) glider_ok = 0;
	controllo("glider: dopo 4 passi e' traslato di (1,1)", glider_ok, 1, 0);
	/* confronto con il calcolo indipendente: D=2,3,4; periodico e riflesso; 30 passi ciascuno */
	int tutti = 1, due_d = 1;
	srand48(3);
	for (int D = 2; D <= 4; D++) for (int k = 0; k < 2; k++) {
		retd_t gr = {D, D == 2 ? 16 : (D == 3 ? 7 : 4), k};
		int N = retd_siti(&gr);
		int *a = malloc(sizeof(int) * N), *c = malloc(sizeof(int) * N), *d = malloc(sizeof(int) * N);
		life_riempi(&gr, a, D == 2 ? 0.35 : 0.2);
		for (int i = 0; i < N; i++) c[i] = a[i];
		for (int t = 0; t < 30; t++) {
			life_passo(&gr, a, NULL);
			life_brutale(&gr, c, d);
			for (int i = 0; i < N; i++) c[i] = d[i];
			for (int i = 0; i < N; i++) if (a[i] != c[i]) tutti = 0;
		}
		free(a); free(c); free(d);
	}
	controllo("D=2,3,4 periodico e riflesso: 30 passi uguali al calcolo indipendente", tutti, 1, 0);
	/* in D=2 periodico concorda con step() di life.h */
	{
		retd_t gr = {2, 25, 0};
		int N = 625;
		int *a = malloc(sizeof(int) * N);
		unsigned char *u = malloc(N), *un = malloc(N);
		life_riempi(&gr, a, 0.3);
		for (int i = 0; i < N; i++) u[i] = (unsigned char)a[i];
		for (int t = 0; t < 40; t++) {
			life_passo(&gr, a, NULL);
			step(u, un, 25, 25, 1);
			unsigned char *tmp = u; u = un; un = tmp;
			for (int i = 0; i < N; i++) if (a[i] != u[i]) due_d = 0;
		}
		free(a); free(u); free(un);
	}
	controllo("D=2 periodico: uguale a step() di life.h per 40 passi", due_d, 1, 0);
	/* scrittura frame 3D: L^(D-1) righe di L valori */
	retd_t g33 = {3, 4, 0};
	int v3[64]; for (int i = 0; i < 64; i++) v3[i] = i;
	FILE *fp = fopen("/tmp/mialib_life.txt", "w"); life_scrivi_frame(&g33, fp, v3); fclose(fp);
	fp = fopen("/tmp/mialib_life.txt", "r");
	int righe = 0, ok = 1, x; char buf[256];
	while (fgets(buf, sizeof buf, fp)) { righe++; if (buf[0] != '\n') { int q0 = (righe - 1) * 4; if (sscanf(buf, "%d", &x) != 1 || x != q0) ok = 0; } }
	fclose(fp); remove("/tmp/mialib_life.txt");
	controllo("life_scrivi_frame 3D (L=4): 16 righe + riga vuota", righe, 17, 0);
	controllo("life_scrivi_frame: prime colonne delle righe corrette", ok, 1, 0);
	free(b); free(cb); free(m0); free(gl);
}

/* --- gruppo 6: oscillatori --- */
static void gruppo_oscillatori(void) {
	/* oscillatore armonico libero omega=2, m=1: x(t)=cos(2t); RK4 dopo T=3 */
	osc.o = 2; osc.m = 1; osc.A = 0; osc.forz = 0;
	RK4(0, 1, 0, 0.001, 3, 1, osc_acc_armonico, osc_en_armonico, "/tmp/mialib_osc.txt");
	double t, x, v, dE, tl = 0, xl = 0, vl = 0, emax = 0;
	FILE *f = fopen("/tmp/mialib_osc.txt", "r");
	while (f && fscanf(f, "%lf %lf %lf %lf", &t, &x, &v, &dE) == 4) { tl = t; xl = x; vl = v; if (fabs(dE) > emax) emax = fabs(dE); }
	if (f) fclose(f);
	controllo("armonico: x(t) = cos(2t) con RK4 (errore < 2e-6, il file ha 6 decimali)", fabs(xl - cos(2 * tl)) < 2e-6, 1, 0);
	controllo("armonico: v(t) = -2 sin(2t) (errore < 5e-6)", fabs(vl + 2 * sin(2 * tl)) < 5e-6, 1, 0);
	controllo("armonico: energia conservata (< 1e-6, risoluzione del file)", emax < 1e-6, 1, 0);
	controllo("osc_ohi(3) = -o^2*3 = -12", osc_ohi(3), -12, 1e-12);
	controllo("osc_phi(pi/2) = -o^2 = -4", osc_phi(M_PI / 2), -4, 1e-12);
	/* pendolo: energia conservata anche per grandi angoli; periodo > periodo armonico */
	osc.o = 3; osc.m = 10; osc.g = 9.80665;
	RK4(0, 2.5, 0, 0.001, 5, 1, osc_acc_pendolo, osc_en_pendolo, "/tmp/mialib_osc.txt");
	emax = 0; f = fopen("/tmp/mialib_osc.txt", "r");
	double xmin = 1e9;
	while (f && fscanf(f, "%lf %lf %lf %lf", &t, &x, &v, &dE) == 4) { if (fabs(dE) > emax) emax = fabs(dE); if (x < xmin) xmin = x; }
	if (f) fclose(f);
	controllo("pendolo a 2.5 rad: energia conservata (< 1e-6, risoluzione del file)", emax < 1e-6, 1, 0);
	controllo("pendolo: oscilla intorno a zero (minimo vicino a -2.5)", fabs(xmin + 2.5) < 0.01, 1, 0);
	/* con smorzamento l'energia diminuisce sempre; con forzante spenta e A=0.3 */
	osc.A = 0.3; osc.o = 3;
	RK4(0, 1, 0, 0.001, 8, 100, osc_acc_armonico, osc_en_armonico, "/tmp/mialib_osc.txt");
	double e_prec = 1e9; int calo = 1;
	f = fopen("/tmp/mialib_osc.txt", "r");
	while (f && fscanf(f, "%lf %lf %lf %lf", &t, &x, &v, &dE) == 4) { double e = osc_en_armonico(x, v); if (e > e_prec + 1e-12) calo = 0; e_prec = e; }
	if (f) fclose(f);
	controllo("smorzamento: l'energia non aumenta mai", calo, 1, 0);
	controllo("osc_sm(2) = -A*2 = -0.6", osc_sm(2), -0.6, 1e-12);
	/* forzante: spenta = 0, accesa = -(G/m) cos(l t) */
	osc.forz = 0; controllo("forzante spenta: 0", osc_F(0.7), 0, 0);
	osc.forz = 1; osc.G = 3; osc.m = 10; osc.l = 3;
	controllo("forzante accesa: -(G/m) cos(l t)", osc_F(0.7), -(3.0 / 10) * cos(2.1), 1e-12);
	/* Van der Pol (mu=1): ciclo limite, ampiezza ~ 2 dopo il transitorio */
	osc.mu = 1;
	RK4(0, 0.1, 0, 0.001, 60, 10, osc_acc_vdp, osc_en_armonico, "/tmp/mialib_osc.txt");
	double xmax = 0; f = fopen("/tmp/mialib_osc.txt", "r");
	while (f && fscanf(f, "%lf %lf %lf %lf", &t, &x, &v, &dE) == 4) if (t > 30 && fabs(x) > xmax) xmax = fabs(x);
	if (f) fclose(f);
	controllo("Van der Pol mu=1: ampiezza del ciclo limite ~ 2.0 (entro 0.05)", fabs(xmax - 2.0) < 0.05, 1, 0);
	remove("/tmp/mialib_osc.txt");
	osc.forz = 0;
}

int main(void) {
	gruppo_numeri();
	gruppo_nbody();
	gruppo_gas();
	gruppo_cluster();
	gruppo_lifed();
	gruppo_oscillatori();
	gruppo_casuale();
	gruppo_benchmark();
	printf("Controlli verificati (giusto passa E alterato fallisce): %d su %d\n", n_ok, n_tot);
	return n_ok == n_tot ? 0 : 1;
}
