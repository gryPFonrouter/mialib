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

/*
 * mode (numerazione originale di init_grid.h; qui solo i modi che ho portato nella libreria):
 * 0 = [Qualsiasi D] random (densita' p)
 * 2 = [2D]          acorn (7 celle)
 * 3 = [2D]          gosper glider gun singolo (param = offset)
 * 4 = [2D]          cornice quadrata (param = semilato)
 * 7 = [Qualsiasi D] ipercubo pieno centrale (param = semilato)
 * 8 = [3D]          ottaedro cavo a 6 celle (Still Life stabile in B5/S45)
 * Gli altri modi (1,5,6,9..17: caleidoscopi, doppio gun, guscio sferico, toro, elica, reticolo,
 * glider 3D, collisione, methuselah, oscillatore, batteria di glider) restano nel file originale init_grid.h.
 */
static void init_grid_param(int (*Q)[3], int mode, int param) {
	int N = 1;
	for (int j = 0; j < D; j++) N *= L;
	for (int i = 0; i < N; i++) {
		Q[i][0] = 0;
	}
	switch (mode) {
		case  0: init_random(Q); break;
		case  2: init_acorn(Q); break;
		case  3: init_glider_gun(Q, param); break;
		case  4: init_frame(Q, param); break;
		case  7: init_hypercube(Q, param); break;
		case  8: init_octahedron_still(Q); break;
	}
}

#define init_grid_2(Q, mode) init_grid_param((Q), (mode), 0)
#define init_grid_3(Q, mode, param) init_grid_param((Q), (mode), (param))
#define GET_INIT_GRID(_1, _2, _3, NAME, ...) NAME
#define init_grid(...) GET_INIT_GRID(__VA_ARGS__, init_grid_3, init_grid_2, 0)(__VA_ARGS__)

#endif /* MIALIB_RETICOLO */

#endif /* MIALIB_RETICOLO_H */
