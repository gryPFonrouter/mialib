/*
 * reticolo.h - reticolo D-dimensionale; attivo solo con #define MIALIB_RETICOLO prima di includere (eser6, eser8)
 */
#ifndef MIALIB_RETICOLO_H
#define MIALIB_RETICOLO_H

#include "../base/comune.h"

/* ===================================================================== */
/* 9. RETICOLO D-DIMENSIONALE (eser6/gasret.c, eser8/init_grid.h)        */
/*    Attivo solo con  #define MIALIB_RETICOLO  prima di includere.      */
/*    Cella con coordinate c[0..D-1] -> indice q = sum_i c[i]*L^i        */
/* ===================================================================== */
#ifdef MIALIB_RETICOLO

#ifndef L
#define L 70
#endif

#ifndef D
#define D 3
#endif

#ifndef p
#define p 0.10
#endif

// potenza intera a^b
static int powint(int a, int b){
	int c=1;
	for(int i=0;i<b;i++)
		c*=a;
	return c;
}

// azzera un array di int di lunghezza l
static void i0(int *a,int l){
	for(int i=0;i<l;i++)
		a[i]=0;
}

// stampa ricorsiva della griglia D-dimensionale (versione fedele all'originale)
//   pr(Q, D, c)      stampa " o " (occupata: Q[q][0] != 0) oppure " . " (libera)   [equivale a v=-1]
//   pr(Q, D, c, v)   v=-1: come sopra; v>=0: stampa invece direttamente il valore Q[q][v] di ogni cella
// Q puo' avere un numero qualsiasi di colonne (Q[][1], Q[][3], Q[][D+2]...): il numero di colonne lo ricava da sola
// la macro (sizeof), quindi nella definizione non serve scrivere Q[][v] (v e' la colonna da stampare, non la larghezza
// di Q). pr_param e' la funzione vera, con il numero di colonne come secondo argomento. Con o/. (v=-1) pr guarda
// solo Q[q][0]; se v e' fuori dalle colonne di Q ( v>=ncol ) scrive un errore su stderr e non stampa.
// c = array di D int di lavoro. Nell'originale le potenze di L stavano in un array globale l[]: qui si usa powint(L,i).
static void pr_param(int *Q, int ncol, int d, int *c, int v){
	if(v>=ncol){
		fprintf(stderr,"pr: v=%d fuori dalle colonne di Q (ci sono %d colonne: v da 0 a %d, oppure -1)\n",v,ncol,ncol-1);
		return;
	}
	for(int i=0;i<d;i++)
	    printf("* ");
	printf("#d=%d \t\t",d);
	d--;
	if(d>0){
		for(int j=0;j<L;j++){
			c[d]=j;
			for(int i=0;i<d;i++)
	  			printf("\n");
			printf("#j=%d",j);
	  	  	pr_param(Q,ncol,d,c,v);
	  	}
	}else{
	for(int j=0;j<L;j++){
			int q=0;												//indice lineare
			c[d]=j;
			for(int i=0;i<D;i++){
    			q+=c[i]*powint(L,i);
    		}
		    if(v>=0) printf(" %d ",Q[q*ncol+v]);
		    else if(Q[q*ncol]) printf(" o ");
		    else printf(" . ");
		}
	}
}

#define pr_3(Q, d, c) pr_param((int*)(Q), (int)(sizeof((Q)[0])/sizeof(int)), (d), (c), -1)
#define pr_4(Q, d, c, v) pr_param((int*)(Q), (int)(sizeof((Q)[0])/sizeof(int)), (d), (c), (v))
#define GET_PR(_1, _2, _3, _4, NAME, ...) NAME
#define pr(...) GET_PR(__VA_ARGS__, pr_4, pr_3, 0)(__VA_ARGS__)

/* Le init_* riempiono Q[cella][0] = 1 (Q e' un array di int[3]; vedi eser8/init_grid.h) */

/* [Qualsiasi D] Riempimento casuale uniforme con densita' p su tutta la griglia D-dimensionale */
static void init_random(int (*Q)[3]) {
	int N = 1;
	for (int j = 0; j < D; j++) N *= L;
	int target = (int)(p * N);
	for (int i = 0; i < target; i++) {
		int q;
		do {
			q = 0;
			for (int j = 0; j < D; j++) {
				q = q * L + (lrand48() % L);
			}
		} while (Q[q][0]);
		Q[q][0] = 1;
	}
}

/* [2D] Pattern Acorn (7 celle) sul piano z = 0 */
static void init_acorn(int (*Q)[3]) {
	if (D < 2 || L < 10) return;
	int cx = L / 2, cy = L / 2;
	int acorn[7][2] = {
		{-2, -1},
		{ 0,  0},
		{-3,  1}, {-2, 1}, {1, 1}, {2, 1}, {3, 1}
	};
	for (int i = 0; i < 7; i++) {
		Q[(cy + acorn[i][1]) * L + (cx + acorn[i][0])][0] = 1;
	}
}

/* [2D] Gosper Glider Gun singolo sul piano z = 0 */
static void init_glider_gun(int (*Q)[3], int offset) {
	int o = offset > 0 ? offset : 100;
	if (D < 2 || o + 37 >= L || o + 10 >= L) return;
	int gun[36][2] = {
		{1,5},{1,6},{2,5},{2,6},
		{11,5},{11,6},{11,7},{12,4},{12,8},{13,3},{13,9},{14,3},{14,9},
		{15,6},{16,4},{16,8},{17,5},{17,6},{17,7},{18,6},
		{21,3},{21,4},{21,5},{22,3},{22,4},{22,5},{23,2},{23,6},
		{25,1},{25,2},{25,6},{25,7},
		{35,3},{35,4},{36,3},{36,4}
	};
	for (int i = 0; i < 36; i++) {
		Q[(o + gun[i][1]) * L + (o + gun[i][0])][0] = 1;
	}
}

/* [2D] Cornice quadrata vuota sul piano z = 0 */
static void init_frame(int (*Q)[3], int semilato) {
	if (D < 2) return;
	int cx = L / 2, cy = L / 2;
	if (semilato <= 0) semilato = 120;
	if (semilato >= cx) semilato = cx - 1;
	if (semilato <= 0) return;
	for (int d_pos = -semilato; d_pos <= semilato; d_pos++) {
		Q[(cy - semilato) * L + (cx + d_pos)][0] = 1;
		Q[(cy + semilato) * L + (cx + d_pos)][0] = 1;
		Q[(cy + d_pos) * L + (cx - semilato)][0] = 1;
		Q[(cy + d_pos) * L + (cx + semilato)][0] = 1;
	}
}

/* [Qualsiasi D] Ipercubo pieno (quadrato in 2D, cubo in 3D, ipercubo in ND) centrato nella griglia */
static void init_hypercube(int (*Q)[3], int semilato) {
	if (semilato <= 0) semilato = 6;
	if (2 * semilato + 1 > L) semilato = (L - 1) / 2;
	if (semilato < 0) return;
	int lato = 2 * semilato + 1;
	int vol = 1;
	for (int j = 0; j < D; j++) {
		vol *= lato;
	}
	for (int idx = 0; idx < vol; idx++) {
		int tmp = idx;
		int q = 0;
		int stride = 1;
		for (int j = 0; j < D; j++) {
			int coord = (L / 2 - semilato) + (tmp % lato);
			tmp /= lato;
			q += coord * stride;
			stride *= L;
		}
		Q[q][0] = 1;
	}
}

/* [3D] Ottaedro cavo a 6 celle: Still Life esatto (100% stabile) in B5/S45 */
static void init_octahedron_still(int (*Q)[3]) {
	if (D < 3 || L < 5) return;
	int c = L / 2;
	int base = 0, stride = L * L * L;
	for (int j = 3; j < D; j++) {
		base += c * stride;
		stride *= L;
	}
	int dirs[6][3] = {
		{ 1, 0, 0}, {-1, 0, 0},
		{ 0, 1, 0}, { 0,-1, 0},
		{ 0, 0, 1}, { 0, 0,-1}
	};
	for (int i = 0; i < 6; i++) {
		int x = c + dirs[i][0];
		int y = c + dirs[i][1];
		int z = c + dirs[i][2];
		Q[base + (z * L + y) * L + x][0] = 1;
	}
}

static const int glider3d_bays[10][3] = {
	{-1, 0, 0}, {-1, 1, 0}, { 0,-1, 0}, { 0, 2, 0}, { 1, 0, 0},
	{ 1, 1, 0}, { 0, 0, 1}, { 0, 1, 1}, { 1, 0, 1}, { 1, 1, 1}
};

static const int gosper_gun[36][2] = {
	{1,5},{1,6},{2,5},{2,6}, {11,5},{11,6},{11,7},{12,4},{12,8},{13,3},{13,9},{14,3},{14,9},
	{15,6},{16,4},{16,8},{17,5},{17,6},{17,7},{18,6},
	{21,3},{21,4},{21,5},{22,3},{22,4},{22,5},{23,2},{23,6},
	{25,1},{25,2},{25,6},{25,7}, {35,3},{35,4},{36,3},{36,4}
};

/* indice di partenza del volume 3D centrale quando D > 3 (le altre coordinate stanno a L/2) */
static int base_3d(void) {
	int c = L / 2;
	int base = 0, stride = L * L * L;
	for (int j = 3; j < D; j++) {
		base += c * stride;
		stride *= L;
	}
	return base;
}

/* accende la cella (x,y,z) del volume 3D centrale */
static void cella_3d(int (*Q)[3], int x, int y, int z) {
	Q[base_3d() + (z * L + y) * L + x][0] = 1;
}

/* accende n celle date come spostamenti dal centro */
static void forma_3d(int (*Q)[3], const int (*forma)[3], int n) {
	int c = L / 2;
	for (int i = 0; i < n; i++)
		cella_3d(Q, c + forma[i][0], c + forma[i][1], c + forma[i][2]);
}

/* [2D] Caleidoscopio planare a simmetria ottagonale (8-fold) sul piano z = 0 */
static void init_kaleidoscope(int (*Q)[3], int raggio) {
	if (D < 2) return;
	int cx = L / 2, cy = L / 2;
	if (raggio <= 0) raggio = 80;
	if (raggio >= cx) raggio = cx - 1;
	if (raggio <= 0) return;
	for (int i = 0; i < 600; i++) {
		int dx = lrand48() % raggio;
		int dy = lrand48() % raggio;
		int sym[8][2] = {
			{ cx + dx, cy + dy }, { cx - dx, cy + dy }, { cx + dx, cy - dy }, { cx - dx, cy - dy },
			{ cx + dy, cy + dx }, { cx - dy, cy + dx }, { cx + dy, cy - dx }, { cx - dy, cy - dx }
		};
		for (int s = 0; s < 8; s++)
			Q[sym[s][1] * L + sym[s][0]][0] = 1;
	}
}

/* [2D] Doppio Gosper Glider Gun contrapposto sul piano z = 0 */
static void init_double_glider_gun(int (*Q)[3], int offset) {
	int o = offset > 0 ? offset : 1;
	if (D < 2 || o + 37 >= L || o + 10 >= L) return;
	for (int i = 0; i < 36; i++) {
		int gx = o + gosper_gun[i][0];
		int gy = o + gosper_gun[i][1];
		Q[gy * L + gx][0] = 1;
		Q[(L - 1 - gx) * L + (L - 1 - gy)][0] = 1;
	}
}

/* [3D] Caleidoscopio volumetrico a simmetria ottaedrica completa (48-fold) */
static void init_kaleidoscope_3d(int (*Q)[3], int raggio) {
	if (D < 3) return;
	int c = L / 2;
	if (raggio <= 0) raggio = 8;
	if (raggio > c) raggio = c;
	if (raggio <= 0) return;
	for (int i = 0; i < 95; i++) {
		int dx = lrand48() % raggio;
		int dy = lrand48() % raggio;
		int dz = lrand48() % raggio;
		int perm[6][3] = {
			{ dx, dy, dz }, { dx, dz, dy }, { dy, dx, dz },
			{ dy, dz, dx }, { dz, dx, dy }, { dz, dy, dx }
		};
		for (int p_idx = 0; p_idx < 6; p_idx++)
			for (int sx = -1; sx <= 1; sx += 2)
				for (int sy = -1; sy <= 1; sy += 2)
					for (int sz = -1; sz <= 1; sz += 2)
						cella_3d(Q, c + sx * perm[p_idx][0], c + sy * perm[p_idx][1], c + sz * perm[p_idx][2]);
	}
}

/* [3D] Guscio sferico cavo (genera onde radiali concentriche) */
static void init_spherical_shell(int (*Q)[3], int raggio) {
	if (D < 3) return;
	int c = L / 2;
	if (raggio <= 0) raggio = L / 4;
	if (raggio >= c - 1) raggio = c - 2;
	if (raggio <= 1) return;
	int min_d2 = (2 * raggio - 1) * (2 * raggio - 1);
	int max_d2 = (2 * raggio + 1) * (2 * raggio + 1);
	for (int z = c - raggio - 1; z <= c + raggio + 1; z++)
		for (int y = c - raggio - 1; y <= c + raggio + 1; y++)
			for (int x = c - raggio - 1; x <= c + raggio + 1; x++) {
				int dx = x - c, dy = y - c, dz = z - c;
				int d2_4 = 4 * (dx * dx + dy * dy + dz * dz);
				if (d2_4 >= min_d2 && d2_4 <= max_d2) cella_3d(Q, x, y, z);
			}
}

/* [3D] Toro (superficie tubolare ad anello) */
static void init_torus_3d(int (*Q)[3], int raggio_maggiore) {
	if (D < 3) return;
	int c = L / 2;
	int R = raggio_maggiore > 0 ? raggio_maggiore : L / 4;
	int r_tube = 2;
	if (R + r_tube + 1 >= c) R = c - r_tube - 2;
	if (R <= r_tube) return;
	int bound = R + r_tube + 1;
	for (int z = c - r_tube - 1; z <= c + r_tube + 1; z++)
		for (int y = c - bound; y <= c + bound; y++)
			for (int x = c - bound; x <= c + bound; x++) {
				double dx = x - c, dy = y - c, dz = z - c;
				double radial = sqrt(dx * dx + dy * dy) - R;
				double dist_tube = sqrt(radial * radial + dz * dz);
				if (dist_tube >= 1.4 && dist_tube <= 2.5) cella_3d(Q, x, y, z);
			}
}

/* [3D] Doppia elica lungo l'asse Z con pioli periodici */
static void init_helix_3d(int (*Q)[3], int raggio) {
	if (D < 3 || L < 12) return;
	int c = L / 2;
	int R = raggio > 0 ? raggio : L / 6;
	if (R >= c - 2) R = c - 3;
	if (R <= 1) return;
	for (int z = 2; z < L - 2; z++) {
		double theta = z * 0.35;
		for (int strand = 0; strand < 2; strand++) {
			double ang = theta + strand * M_PI;
			int sx = c + (int)round(R * cos(ang));
			int sy = c + (int)round(R * sin(ang));
			for (int dy = 0; dy <= 1; dy++)
				for (int dx = 0; dx <= 1; dx++)
					cella_3d(Q, sx + dx, sy + dy, z);
		}
		if (z % 4 == 0)
			for (int s = -R; s <= R; s++)
				cella_3d(Q, c + (int)round(s * cos(theta)), c + (int)round(s * sin(theta)), z);
	}
}

/* [3D] Reticolo cristallino di nuclei simmetrici (onde di interferenza) */
static void init_crystal_lattice_3d(int (*Q)[3], int passo) {
	if (D < 3 || L < 10) return;
	int step = passo > 3 ? passo : 12;
	static const int seed_pts[8][3] = {
		{ 1, 0, 0}, {-1, 0, 0}, { 0, 1, 0}, { 0,-1, 0},
		{ 0, 0, 1}, { 0, 0,-1}, { 1, 1, 1}, {-1,-1,-1}
	};
	for (int cz = 4; cz <= L - 5; cz += step)
		for (int cy = 4; cy <= L - 5; cy += step)
			for (int cx = 4; cx <= L - 5; cx += step)
				for (int i = 0; i < 8; i++)
					cella_3d(Q, cx + seed_pts[i][0], cy + seed_pts[i][1], cz + seed_pts[i][2]);
}

/* un glider 3D con centro in (ox, L/2, L/2) */
static void metti_glider_3d(int (*Q)[3], int ox) {
	int c = L / 2;
	for (int i = 0; i < 10; i++)
		cella_3d(Q, ox + glider3d_bays[i][0], c + glider3d_bays[i][1], c + glider3d_bays[i][2]);
}

/* [3D] Glider 3D di Carter Bays (10 celle, periodo 4, verso -X in B5/S45) */
static void init_glider_3d(int (*Q)[3], int start_x) {
	if (D < 3 || L < 10) return;
	int ox = start_x > 1 ? start_x : L - 8;
	if (ox + 1 >= L) ox = L - 2;
	metti_glider_3d(Q, ox);
}

/* [3D] Collisione centrale di 6 glider dalle direzioni +-X, +-Y, +-Z */
static void init_glider_collision_3d(int (*Q)[3], int dist) {
	if (D < 3 || L < 16) return;
	int c = L / 2;
	int d = dist > 3 ? dist : 14;
	if (d > c - 4) d = c - 4;
	if (d < 4) return;
	for (int i = 0; i < 10; i++) {
		int gx = glider3d_bays[i][0], gy = glider3d_bays[i][1], gz = glider3d_bays[i][2];
		cella_3d(Q, c + d + gx, c + gy,     c + gz);       /* +X -> -X */
		cella_3d(Q, c - d - gx, c + 1 - gy, c + gz);       /* -X -> +X */
		cella_3d(Q, c + 1 - gy, c + d + gx, c + gz);       /* +Y -> -Y */
		cella_3d(Q, c + gy,     c - d - gx, c + gz);       /* -Y -> +Y */
		cella_3d(Q, c + gz,     c + gy,     c + d + gx);   /* +Z -> -Z */
		cella_3d(Q, c + gz,     c + 1 - gy, c - d - gx);   /* -Z -> +Z */
	}
}

/* [3D] Methuselah asimmetrico di 9 celle */
static void init_methuselah_3d(int (*Q)[3]) {
	static const int f[9][3] = {
		{ 1, 0, 0}, {-1, 0, 0}, { 0, 1, 0}, { 0,-1, 0}, { 0, 0, 1},
		{ 0, 0,-1}, { 1, 1, 0}, { 0, 1, 1}, {-1, 0, 1}
	};
	if (D < 3 || L < 8) return;
	forma_3d(Q, f, 9);
}

/* [3D] Oscillatore a 8 celle (periodo 2 in B5/S45) */
static void init_oscillator_3d(int (*Q)[3]) {
	static const int f[8][3] = {
		{ 1, 0, 0}, {-1, 0, 0}, { 0, 1, 0}, { 0,-1, 0},
		{ 1, 0, 1}, {-1, 0, 1}, { 0, 1,-1}, { 0,-1,-1}
	};
	if (D < 3 || L < 7) return;
	forma_3d(Q, f, 8);
}

/* [3D] Batteria di glider 3D in fila lungo X (count = numero, 0 = quanti ne stanno) */
static void init_glider_gun_3d(int (*Q)[3], int count) {
	if (D < 3 || L < 12) return;
	int passo = 14;
	int max_gliders = (L - 8) / passo;
	if (max_gliders < 1) max_gliders = 1;
	int num = (count > 0 && count <= max_gliders) ? count : max_gliders;
	for (int g = 0; g < num; g++) {
		int ox = L - 6 - g * passo;
		if (ox < 4) break;
		metti_glider_3d(Q, ox);
	}
}

/*
 * mode (numerazione originale di init_grid.h):
 *  0 = [Qualsiasi D] random (densita' p)          1 = [2D] caleidoscopio ottagonale (param = raggio)
 *  2 = [2D] acorn (7 celle)                       3 = [2D] gosper glider gun (param = offset)
 *  4 = [2D] cornice quadrata (param = semilato)   5 = [3D] caleidoscopio 48-fold (param = raggio)
 *  6 = [2D] doppio gosper gun (param = offset)    7 = [Qualsiasi D] ipercubo pieno (param = semilato)
 *  8 = [3D] ottaedro cavo (still life B5/S45)     9 = [3D] guscio sferico (param = raggio)
 * 10 = [3D] toro (param = raggio maggiore)       11 = [3D] doppia elica (param = raggio)
 * 12 = [3D] reticolo di nuclei (param = passo)   13 = [3D] glider di Bays (param = x iniziale)
 * 14 = [3D] 6 glider in collisione (param = distanza)   15 = [3D] methuselah (9 celle)
 * 16 = [3D] oscillatore (periodo 2)              17 = [3D] fila di glider (param = numero)
 */
static void init_grid_param(int (*Q)[3], int mode, int param) {
	int N = 1;
	for (int j = 0; j < D; j++) N *= L;
	for (int i = 0; i < N; i++) {
		Q[i][0] = 0;
	}
	switch (mode) {
		case  0: init_random(Q); break;
		case  1: init_kaleidoscope(Q, param); break;
		case  2: init_acorn(Q); break;
		case  3: init_glider_gun(Q, param); break;
		case  4: init_frame(Q, param); break;
		case  5: init_kaleidoscope_3d(Q, param); break;
		case  6: init_double_glider_gun(Q, param); break;
		case  7: init_hypercube(Q, param); break;
		case  8: init_octahedron_still(Q); break;
		case  9: init_spherical_shell(Q, param); break;
		case 10: init_torus_3d(Q, param); break;
		case 11: init_helix_3d(Q, param); break;
		case 12: init_crystal_lattice_3d(Q, param); break;
		case 13: init_glider_3d(Q, param); break;
		case 14: init_glider_collision_3d(Q, param); break;
		case 15: init_methuselah_3d(Q); break;
		case 16: init_oscillator_3d(Q); break;
		case 17: init_glider_gun_3d(Q, param); break;
	}
}

#define init_grid_2(Q, mode) init_grid_param((Q), (mode), 0)
#define init_grid_3(Q, mode, param) init_grid_param((Q), (mode), (param))
#define GET_INIT_GRID(_1, _2, _3, NAME, ...) NAME
#define init_grid(...) GET_INIT_GRID(__VA_ARGS__, init_grid_3, init_grid_2, 0)(__VA_ARGS__)

#endif /* MIALIB_RETICOLO */

#endif /* MIALIB_RETICOLO_H */
