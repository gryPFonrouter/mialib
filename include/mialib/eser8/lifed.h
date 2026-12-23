/*
 * lifed.h - Game of Life in D dimensioni (eser8/life.c, life_eser8.c, life_game.c)
 *
 * Reticolo di lato L in D dimensioni (retd_t di cluster.h: dim, lato, riflettente); stato[q] = 0 o 1, q = sum c[i]*L^i.
 * Regola: vicinato di Moore (3^D - 1 celle), una cella e' viva al passo dopo se (vicini vivi | stato attuale) == 3 (in 2D e' B3/S23).
 * Bordo: riflettente=0 periodico; riflettente=1 riflesso (la cella oltre il bordo e' lo specchio di quella interna: conta due volte la cella accanto).
 *
 * GENERALIZZATE: D, L, k, p, T erano #define e i blocchi stavano nel main.
 */
#ifndef MIALIB_LIFED_H
#define MIALIB_LIFED_H

#include "../base/comune.h"
#include "../eser7/cluster.h"

/* ===================================================================== */
/* 13. LIFE D-DIMENSIONALE (eser8)                                       */
/* ===================================================================== */

// riempimento casuale con (int)(p*L^D) celle vive distinte (azzera stato prima)
static void life_riempi(const retd_t *g, int *stato, double prob){
	riempi_casuale(g, stato, (int)(prob*retd_siti(g)));
}

// un passo di Life sul posto: ogni cella legge lo stato attuale (bit 0) e scrive il nuovo sul bit 1; poi si trasla (aggiornamento sincrono
// senza secondo buffer, come negli originali). cambi[n] (puo' essere NULL) conta quante volte la cella n ha cambiato stato.
// Restituisce il numero di celle che hanno cambiato stato in questo passo.
static int life_passo(const retd_t *g, int *stato, int *cambi){
	int N=retd_siti(g), M=1, ca=0;
	for(int h=0;h<g->dim;h++) M*=3;
	for(int n=0;n<N;n++){
		int g0=stato[n]&1;
		int cr=-g0;
		for(int m=0;m<M;m++){
			int d=n, tm=m, pot=1;
			for(int h=0;h<g->dim;h++){
				int q=(n/pot)%g->lato;
				int s=tm%3;
				tm/=3;
				int co;
				if(g->riflettente) co=abs((g->lato-1)-abs((q+s-1)-(g->lato-1)));
				else co=(g->lato+q+s-1)%g->lato;
				d+=(co-q)*pot;
				pot*=g->lato;
			}
			cr+=(stato[d]&1);
		}
		int g1=((cr|g0)==3);
		stato[n]|=g1<<1;
		if(cambi) cambi[n]+=g0^g1;
		ca+=g0^g1;
	}
	for(int n=0;n<N;n++)
		stato[n]>>=1;
	return ca;
}

// numero di celle vive
static int life_vive(const retd_t *g, const int *stato){
	int v=0;
	for(int n=0;n<retd_siti(g);n++) v+=stato[n]&1;
	return v;
}

// evolve per al piu' T passi e si ferma quando lo stato coincide con una copia salvata ai passi 2L, 2L+16, 2L+48, ... (stato stazionario o periodico;
// una griglia tutta morta si ferma subito). cambi (puo' essere NULL) conta i cambi di ogni cella. Restituisce i passi fatti.
static int life_evolvi(const retd_t *g, int *stato, int T, int *cambi){
	int N=retd_siti(g), nxt=2*g->lato, per=16, vca=1, t;
	int *vecchia=calloc((size_t)N,sizeof(int));
	for(t=0;t<T && vca!=0;t++){
		life_passo(g,stato,cambi);
		vca=0;
		for(int n=0;n<N;n++) vca+=stato[n]^vecchia[n];
		if(t==nxt){
			for(int n=0;n<N;n++) vecchia[n]=stato[n];
			nxt+=per;
			per+=16;
		}
	}
	free(vecchia);
	return t;
}

// scrive un frame (formato letto da mialib.animazioni): L^(D-1) righe di L valori + riga vuota
static void life_scrivi_frame(const retd_t *g, FILE *fp, const int *valori){
	int N=retd_siti(g);
	for(int r=0;r<N/g->lato;r++){
		for(int j=0;j<g->lato;j++)
			fprintf(fp,"%d \t",valori[r*g->lato+j]);
		fprintf(fp,"\n");
	}
	fprintf(fp,"\n");
}

/* rumore: inverte ogni cella con probabilita' prob (es. 0.001); restituisce quante ne ha invertite. srand48(seme) prima. */
static int life_rumore(const retd_t *g, int *stato, double prob){
	int N=retd_siti(g), n=0;
	for(int q=0;q<N;q++)
		if(lrand48()<prob*2147483648.0){
			stato[q]=!stato[q];
			n++;
		}
	return n;
}

#endif /* MIALIB_LIFED_H */
