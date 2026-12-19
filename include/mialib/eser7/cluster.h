/*
 * cluster.h - cluster di siti occupati su reticolo D-dimensionale (eser7/cluster*.c: etichettatura per propagazione del
 *             minimo, unione con puntatori, dimensioni, cluster che attraversano, S)
 *
 * Reticolo di lato L in D dimensioni; sito con coordinate c[0..D-1] -> indice q = sum c[i]*L^i.
 * occ[q]=1 se occupato; et[q] = etichetta del cluster (un sito occupato ha come etichetta l'indice piu' piccolo del suo cluster).
 *
 * Nei miei programmi D, L, k, T, N erano #define e i blocchi stavano nel main. GENERALIZZATI: sono funzioni che
 * prendono una struttura retd_t (campi dim, lato, riflettente, con nomi lunghi per non scontrarsi con le macro L, D, p di reticolo.h).
 * Usa lrand48 per il riempimento (srand48(seme) prima).
 */
#ifndef MIALIB_CLUSTER_H
#define MIALIB_CLUSTER_H

#include "../base/comune.h"

/* ===================================================================== */
/* 12. CLUSTER D-DIMENSIONALI (eser7)                                    */
/* ===================================================================== */

typedef struct {
	int dim;          /* dimensioni D */
	int lato;         /* lato L */
	int riflettente;  /* k negli originali: 0 = condizioni periodiche al bordo, 1 = riflettenti (bordo chiuso) */
} retd_t;

// numero di siti L^D (look-up della potenza: l[D])
static int retd_siti(const retd_t *g){
	int c=1;
	for(int i=0;i<g->dim;i++)
		c*=g->lato;
	return c;
}

// indice del vicino di q lungo l'asse h, verso s (0: indietro, 1: avanti); -1 se non esiste (bordo riflettente)
static int retd_vicino(const retd_t *g, int q, int h, int s){
	int pot=1;
	for(int i=0;i<h;i++) pot*=g->lato;
	int qh=(q/pot)%g->lato;
	int co=qh+2*s-1;
	if(co<0||co>=g->lato){
		if(g->riflettente) return -1;
		co=(co+g->lato)%g->lato;
	}
	return q+(co-qh)*pot;
}

// riempimento casuale di N siti distinti (azzera occ prima)
static void riempi_casuale(const retd_t *g, int *occ, int N){
	int tot=retd_siti(g);
	for(int i=0;i<tot;i++)
		occ[i]=0;
	for(int i=0;i<N;i++){
		int q;
		do{
			q=0;
			int pot=1;
			for(int j=0;j<g->dim;j++){
				q+=(int)(lrand48()%g->lato)*pot;
				pot*=g->lato;
			}
		}while(occ[q]);
		occ[q]=1;
	}
}

// etichettatura per propagazione del minimo: all'inizio et[i]=i; ripete finche' qualche etichetta cambia ogni sito occupato prende
// l'etichetta piu' piccola tra la sua e quelle dei vicini occupati. Restituisce il numero di iterazioni fatte.
// CORRETTA: negli originali la propagazione avveniva anche tra siti vuoti (g0=0) e il ciclo era fissato su D=2
static int etichetta_minimo(const retd_t *g, const int *occ, int *et){
	int tot=retd_siti(g), ca=1, t=0;
	for(int i=0;i<tot;i++)
		et[i]=i;
	while(ca!=0){
		ca=0;
		for(int i=0;i<tot;i++){
			if(!occ[i]) continue;
			for(int h=0;h<g->dim;h++){
				for(int s=0;s<2;s++){
					int d=retd_vicino(g,i,h,s);
					if(d<0||!occ[d]) continue;
					ca+=(et[d]!=et[i]);
					int m=(et[d]<et[i])?et[d]:et[i];
					et[i]=m;
					et[d]=m;
				}
			}
		}
		t++;
	}
	return t;
}

// ricerca della radice di un sito con compressione del cammino (puntatori: cluster+ = padre)
static int radice_puntatori(int *C, int x){
	int r=x;
	while(C[r]!=r) r=C[r];
	while(C[x]!=r){ int n=C[x]; C[x]=r; x=n; }
	return r;
}

// etichettatura con puntatori (union): ogni sito occupato punta alla radice del suo cluster, con la radice sempre l'indice piu' piccolo.
// Stesso risultato di etichetta_minimo ma in un solo passaggio (eser7: cluster_eser7p*.c, pcDsf.c)
static void etichetta_puntatori(const retd_t *g, const int *occ, int *et){
	int tot=retd_siti(g);
	for(int i=0;i<tot;i++)
		et[i]=i;
	for(int i=0;i<tot;i++){
		if(!occ[i]) continue;
		for(int h=0;h<g->dim;h++){
			int d=retd_vicino(g,i,h,1);
			if(d<0||!occ[d]) continue;
			int a=radice_puntatori(et,i), b=radice_puntatori(et,d);
			if(a<b) et[b]=a; else if(b<a) et[a]=b;
		}
	}
	for(int i=0;i<tot;i++)
		et[i]=radice_puntatori(et,i);
}

// dimensione di ogni cluster: dimc[etichetta] = numero di siti (dimc ha L^D elementi; 0 per le etichette che non sono radice)
static void dimensioni_cluster(const retd_t *g, const int *occ, const int *et, int *dimc){
	int tot=retd_siti(g);
	for(int i=0;i<tot;i++)
		dimc[i]=0;
	for(int i=0;i<tot;i++)
		dimc[et[i]]+=occ[i]?1:0;
}

// cluster che attraversano il reticolo: etichette (senza ripetizioni) presenti sia sulla faccia 0 sia sulla faccia L-1 di almeno un asse.
// Le scrive in es (L^D elementi bastano) e restituisce quante sono.
static int cluster_attraversanti(const retd_t *g, const int *occ, const int *et, int *es){
	int tot=retd_siti(g), c=0, pot=1;
	char *faccia0=malloc((size_t)tot), *visto=calloc((size_t)tot,1);
	for(int h=0;h<g->dim;h++){
		for(int i=0;i<tot;i++) faccia0[i]=0;
		for(int i=0;i<tot;i++)
			if(occ[i] && (i/pot)%g->lato==0) faccia0[et[i]]=1;
		for(int i=0;i<tot;i++)
			if(occ[i] && (i/pot)%g->lato==g->lato-1 && faccia0[et[i]] && !visto[et[i]]){
				visto[et[i]]=1;
				es[c++]=et[i];
			}
		pot*=g->lato;
	}
	free(faccia0); free(visto);
	return c;
}

// S = sum s^2 n_s / sum s n_s sui cluster finiti (n_s = numero di cluster di taglia s); i cluster in es[0..nes-1] (attraversanti) sono esclusi.
// 0 se non ci sono cluster finiti
static double S_cluster(const retd_t *g, const int *dimc, const int *es, int nes){
	int tot=retd_siti(g);
	double Sv=0,Sm=0;
	for(int i=0;i<tot;i++){
		int s=dimc[i];
		if(s<=0) continue;
		int att=0;
		for(int u=0;u<nes;u++) if(es[u]==i) att=1;
		if(att) continue;
		Sv+=(double)s*s;
		Sm+=(double)s;
	}
	return (Sm>0)?(Sv/Sm):0.0;
}

#endif /* MIALIB_CLUSTER_H */
