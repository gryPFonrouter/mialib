/*
 * Test di include/mialib/mialib.h. Ogni controllo e' provato due volte:
 *  - con il valore atteso giusto   -> deve PASSARE
 *  - con il valore atteso alterato -> deve FALLIRE
 * Compilare:  gcc -Wall -Wextra -std=c11 -I../include test_mialib.c -o test_mialib -lm
 * Con l'argomento "dump" scrive un reticolo di percolazione e i risultati dei 3 algoritmi (per la verifica con scipy).
 */
#define MIALIB_PERCOLAZIONE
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

static double acc_arm(double x, double v, double t) { (void)v; (void)t; return -x; }
static double en_arm(double x, double v) { return 0.5 * v * v + 0.5 * x * x; }

static double leggi_ultima_riga_x(const char *nome, double *t_fin, double *dE_fin) {
	FILE *f = fopen(nome, "r");
	double t = 0, x = 0, v = 0, dE = 0, ta, xa, va, da;
	while (fscanf(f, "%lf %lf %lf %lf", &ta, &xa, &va, &da) == 4) { t = ta; x = xa; v = va; dE = da; }
	fclose(f);
	(void)v;
	*t_fin = t; *dE_fin = dE;
	return x;
}

int main(int argc, char **argv) {
	/* --- array --- */
	int voti[8] = {7, 4, 9, 6, 10, 5, 8, 6};
	controllo("media voti = 55/8", media(voti, 8), 6.875, 1e-12);
	ordina(voti, 8);
	controllo("ordina: minimo", voti[0], 4, 0);
	controllo("ordina: massimo", voti[7], 10, 0);
	int ok_ord = 1; for (int i = 0; i < 7; i++) if (voti[i] > voti[i + 1]) ok_ord = 0;
	controllo("ordina: non decrescente", ok_ord, 1, 0);

	/* --- vettori (calcolo a mano: (1,2,3)x(4,5,6) = (-3,6,-3)) --- */
	struct vec a = {1, 2, 3}, b = {4, 5, 6};
	struct vec pv = xvec(a, b), po = ovec(a, b);
	controllo("xvec x", pv.x, -3, 0); controllo("xvec y", pv.y, 6, 0); controllo("xvec z", pv.z, -3, 0);
	controllo("ovec somma = prodotto scalare 32", po.x + po.y + po.z, 32, 0);

	/* --- Fourier: seno con 7 periodi su n=100 campioni: picco a k=7 --- */
	{
		int n = 100; double km = 0, vmax = 0;
		for (double k = 0; k < 20; k += 0.01) {
			double x = 0, y = 0;
			for (int i = 0; i < n; i++) trsf(k, i, n, sin(7 * 2.0 * M_PI * i / n), &x, &y);
			double mod = sqrt(x * x + y * y);
			if (mod > vmax) { vmax = mod; km = k; }
		}
		controllo("trsf: picco a k=7 (passo 0.01)", km, 7.0, 1e-2);
		controllo("trsf: ampiezza = n/2 = 50", vmax, 50.0, 1e-3);
	}

	/* --- integratori su x''=-x, x(0)=1, v(0)=0, T=2pi: soluzione x=cos(t) --- */
	{
		double t_fin, dE;
		RK4(0, 1, 0, 0.01, 2 * M_PI, 1, acc_arm, en_arm, "/tmp/_rk4.txt");
		double x = leggi_ultima_riga_x("/tmp/_rk4.txt", &t_fin, &dE);
		controllo("RK4: x(t_fin) = cos(t_fin)", x, cos(t_fin), 1e-6);
		controllo("RK4: energia conservata", dE, 0.0, 1e-6);
		VER(0, 1, 0, 0.01, 2 * M_PI, 1, acc_arm, en_arm, "/tmp/_ver.txt");
		x = leggi_ultima_riga_x("/tmp/_ver.txt", &t_fin, &dE);
		controllo("VER: x(t_fin) = cos(t_fin)", x, cos(t_fin), 1e-3);
		EC(0, 1, 0, 0.01, 2 * M_PI, 1, acc_arm, en_arm, "/tmp/_ec.txt");
		x = leggi_ultima_riga_x("/tmp/_ec.txt", &t_fin, &dE);
		controllo("EC: x(t_fin) = cos(t_fin) (ordine 1)", x, cos(t_fin), 2e-2);
		E(0, 1, 0, 0.01, 2 * M_PI, 1, acc_arm, en_arm, "/tmp/_e.txt");
		x = leggi_ultima_riga_x("/tmp/_e.txt", &t_fin, &dE);
		controllo("E: l'energia cresce (Eulero esplicito: fattore (1+dt^2)^n, dE ~ 0.065)", dE > 0.05 && dE < 0.08, 1, 0);
	}

	/* --- integratori con i nomi dei campi e valori predefiniti (stessi nomi di funzione, argomenti non 9) --- */
	{
		double t_fin, dE, tn, dEn;
		RK4(0, 1, 0, 0.01, 2 * M_PI, 1, acc_arm, en_arm, "/tmp/_rk4.txt");
		double x9 = leggi_ultima_riga_x("/tmp/_rk4.txt", &t_fin, &dE);
		RK4(.x = 1, .v = 0, .dt = 0.01, .T = 2 * M_PI, .f = acc_arm, .en = en_arm, .nome = "/tmp/_rk4n.txt");
		double xn = leggi_ultima_riga_x("/tmp/_rk4n.txt", &tn, &dEn);
		controllo("RK4 con i nomi = RK4 con 9 argomenti (x finale)", xn, x9, 1e-12);
		controllo("RK4 con i nomi = RK4 con 9 argomenti (t finale)", tn, t_fin, 1e-12);
		/* solo x e f: t=0, v=0, dt=0.01, T=10, p=1, energia costante, file "RK4.txt" */
		RK4(.x = 1, .f = acc_arm);
		double x10 = leggi_ultima_riga_x("RK4.txt", &tn, &dEn);
		controllo("RK4 predefiniti: arriva a T=10 con passo 0.01", tn, 10.0, 0.0101);
		controllo("RK4 predefiniti: x(t) = cos(t) (errore RK4 a t=10 circa 2e-5)", x10, cos(tn), 1e-4);
		controllo("RK4 predefiniti: energia costante, colonna 4 = 0", dEn, 0.0, 0.0);
		remove("RK4.txt");
		VER(.x = 1, .f = acc_arm); EC(.x = 1, .f = acc_arm); E(.x = 1, .f = acc_arm);
		double xv = leggi_ultima_riga_x("verlet.txt", &tn, &dEn);
		controllo("VER predefiniti: file verlet.txt, x(t) = cos(t)", xv, cos(tn), 1e-3);
		FILE *fc = fopen("cromer.txt", "r"), *fe = fopen("eulero.txt", "r");
		controllo("EC ed E predefiniti: scrivono cromer.txt ed eulero.txt", fc != NULL && fe != NULL, 1, 0);
		if (fc) fclose(fc);
		if (fe) fclose(fe);
		remove("verlet.txt"); remove("cromer.txt"); remove("eulero.txt");
		remove("/tmp/_rk4n.txt");
	}

	/* --- Game of Life: blinker e blocco --- */
	{
		unsigned char g[25] = {0}, h[25] = {0}, k[25] = {0};
		g[2 * 5 + 1] = g[2 * 5 + 2] = g[2 * 5 + 3] = 1;
		int vive = step(g, h, 5, 5, 0);
		controllo("Life blinker: 3 vive", vive, 3, 0);
		controllo("Life blinker: verticale", h[1 * 5 + 2] && h[2 * 5 + 2] && h[3 * 5 + 2] && !h[2 * 5 + 1], 1, 0);
		step(h, k, 5, 5, 0);
		controllo("Life blinker: periodo 2", memcmp(g, k, 25), 0, 0);
		unsigned char bl[25] = {0}, bl2[25];
		bl[1 * 5 + 1] = bl[1 * 5 + 2] = bl[2 * 5 + 1] = bl[2 * 5 + 2] = 1;
		step(bl, bl2, 5, 5, 0);
		controllo("Life blocco stabile", memcmp(bl, bl2, 25), 0, 0);
		unsigned char gr[30]; srand(7);
		init_casuale_esatta(gr, 30, 11);
		int s = 0; for (int i = 0; i < 30; i++) s += gr[i];
		controllo("init_casuale_esatta: 11 vive", s, 11, 0);
		unsigned char t3[9] = {1, 1, 0, 0, 0, 0, 1, 0, 0};
		controllo("count_neighbors toroidale angolo", count_neighbors(t3, 3, 3, 0, 0, 1), 2, 0);
		controllo("count_neighbors bordo chiuso angolo", count_neighbors(t3, 3, 3, 0, 0, 0), 1, 0);
	}

	/* --- fit di potenza: Y = 3 L^2 -> esponente 2; fit_lineare_fss su dati esatti --- */
	{
		double L[5] = {8, 16, 32, 64, 128}, Y[5];
		fit_pot_t fp_; fit_fss_t ff_;
		for (int i = 0; i < 5; i++) Y[i] = 3.0 * L[i] * L[i];
		fit_potenza_log(5, L, Y, &fp_);
		controllo("fit_potenza_log esponente", fp_.esponente, 2.0, 1e-9);
		double nu = nu_teorico(2), pcs[5];
		for (int i = 0; i < 5; i++) pcs[i] = 0.5927 + 0.8 * pow(L[i], -1.0 / nu);
		fit_lineare_fss(5, L, pcs, NULL, 1.0 / nu, &ff_);
		controllo("fit_lineare_fss pc_inf", ff_.pc_inf, 0.5927, 1e-9);
		controllo("fit_lineare_fss ampiezza", ff_.amp, 0.8, 1e-9);
		controllo("fit_lineare_fss chi quadro ridotto = 0 su dati esatti", ff_.chi2_red, 0.0, 1e-9);
		controllo("nu_teorico(2) = 4/3", nu, 4.0 / 3.0, 1e-12);
		controllo("pc_teorico(3)", pc_teorico(3), 0.311608, 1e-12);
		controllo("pc_teorico(8) = 1/(2D-1)", pc_teorico(8), 1.0 / 15.0, 1e-12);
	}

	/* --- numeri casuali: media di rng_uniforme ~ 0.5, rimescola e' una permutazione --- */
	{
		rng_t r; rng_inizializza(&r, 42);
		double s = 0; int N = 200000;
		for (int i = 0; i < N; i++) s += rng_uniforme(&r);
		controllo("rng_uniforme: media ~ 0.5", s / N, 0.5, 5e-3);
		uint32_t ord[50]; for (int i = 0; i < 50; i++) ord[i] = (uint32_t)i;
		rimescola(ord, 50, 3);
		int vis[50] = {0}, perm = 1, mosso = 0;
		for (int i = 0; i < 50; i++) { vis[ord[i]]++; if (ord[i] != (uint32_t)i) mosso = 1; }
		for (int i = 0; i < 50; i++) if (vis[i] != 1) perm = 0;
		controllo("rimescola: e' una permutazione", perm, 1, 0);
		controllo("rimescola: ha cambiato l'ordine", mosso, 1, 0);
	}

	/* --- percolazione: i tre algoritmi devono coincidere --- */
	{
		uint32_t L = 64; rng_t r; rng_inizializza(&r, 12345);
		uint8_t *g = malloc((size_t)L * L); ws_t w; risultato_t res[3];
		ws_alloca(&w, L);
		for (int a = 0; a < 3; a++) ris_alloca(&res[a], (size_t)L * L);
		algoritmo_fn alg[3] = {alg_burning_bfs, alg_4puntatori, alg_union_find};
		int tutti_uguali = 1, percola_uguale = 1;
		FILE *fd = (argc > 1 && !strcmp(argv[1], "dump")) ? fopen("/tmp/_perc_dump.txt", "w") : NULL;
		for (int prova = 0; prova < 20; prova++) {
			double p_occ = 0.50 + 0.01 * prova;
			genera_reticolo(g, L, p_occ, &r);
			for (int a = 0; a < 3; a++) { ris_azzera(&res[a]); alg[a](g, &w, &res[a]); }
			for (int a = 1; a < 3; a++) {
				if (res[a].n_cluster != res[0].n_cluster || res[a].max_cluster != res[0].max_cluster) tutti_uguali = 0;
				if (memcmp(res[a].ns, res[0].ns, ((size_t)L * L + 1) * sizeof(uint64_t)) != 0) tutti_uguali = 0;
				if (res[a].percola != res[0].percola) percola_uguale = 0;
			}
			if (fd) {
				fprintf(fd, "%u %d %llu %u\n", L, res[0].percola, (unsigned long long)res[0].n_cluster, res[0].max_cluster);
				for (size_t i = 0; i < (size_t)L * L; i++) fprintf(fd, "%d", g[i]);
				fprintf(fd, "\n");
			}
		}
		if (fd) fclose(fd);
		controllo("3 algoritmi: stessa distribuzione n_s, n_cluster, max", tutti_uguali, 1, 0);
		controllo("3 algoritmi: stesso verdetto di percolazione", percola_uguale, 1, 0);
		/* caso a mano: riga intera occupata percola; riga isolata no */
		uint32_t L4 = 4; ws_t w4; risultato_t r4; ws_alloca(&w4, L4); ris_alloca(&r4, 16);
		uint8_t colonna[16] = {0,1,0,0, 0,1,0,0, 0,1,0,0, 0,1,0,0};
		uint8_t riga[16]    = {0,0,0,0, 1,1,1,1, 0,0,0,0, 0,0,0,0};
		for (int a = 0; a < 3; a++) {
			ris_azzera(&r4); alg[a](colonna, &w4, &r4);
			controllo("colonna intera percola alto-basso", r4.percola, 1, 0);
			controllo("colonna: 1 cluster di taglia 4", r4.n_cluster == 1 && r4.max_cluster == 4, 1, 0);
			ris_azzera(&r4); alg[a](riga, &w4, &r4);
			controllo("riga orizzontale NON percola alto-basso", r4.percola, 0, 0);
		}
		free(g); ws_libera(&w); ws_libera(&w4);
		for (int a = 0; a < 3; a++) ris_libera(&res[a]);
		ris_libera(&r4);
	}

	/* --- tempo --- */
	{
		double t0 = ora_secondi(); SLEEP_MS(20); double dt = ora_secondi() - t0;
		controllo("ora_secondi misura ~0.02 s di attesa", dt >= 0.019 && dt < 0.2, 1, 0);
	}

	printf("Controlli verificati (giusto passa E alterato fallisce): %d su %d\n", n_ok, n_tot);
	return n_ok == n_tot ? 0 : 1;
}
