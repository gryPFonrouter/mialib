/*
 * gas.h - gas reticolare a esclusione in D dimensioni (eser6/gasret.c, gasret0.c, gasret1.c, gasretF.c, gasretV.c, gasretL.c)
 *
 * N particelle su un reticolo periodico di lato L in D dimensioni; ogni cella contiene al piu' una particella.
 * Cella con coordinate c[0..D-1] -> indice lineare q = sum c[i]*L^i. Q[q]=1 se occupata.
 * O[n*D+j] = coordinata j della particella n.
 * Q, O e il contatore delle mosse rifiutate stanno dentro gas_t (campi Q, O, rifiutate): nei miei programmi erano
 * sempre gli stessi array e un contatore, quindi non servono come argomenti. Si scrive:
 *     gas_t g = {2, 100, 300, 0.05, V_guscio, NULL, NULL, NULL, 0};   srand48(1);   genera_oggetti(&g);   (alloca Q e O)
 *     for(long t=0;t<T;t++) passo_gas(&g);   ...   stampa_statistica_rifiuti(&g,T);   gas_libera(&g);
 *
 * Nei miei programmi D, L, N, T, k, r erano #define e V, f funzioni globali. GENERALIZZATE: stanno nella
 * struttura gas_t (campi dim, lato, npart, k; puntatori V e F facoltativi). I campi hanno nomi lunghi
 * perche' le macro L, D, p di reticolo.h romperebbero quelli corti.
 *
 * Usa lrand48 (srand48(seme) prima, come negli originali).
 */
#ifndef MIALIB_GAS_H
#define MIALIB_GAS_H

#include "../base/comune.h"

/* ===================================================================== */
/* 11. GAS RETICOLARE (eser6)                                            */
/* ===================================================================== */

typedef struct gas_s gas_t;
struct gas_s {
	int dim;      /* dimensioni D */
	int lato;     /* lato L del reticolo */
	int npart;    /* numero di particelle N */
	double k;     /* intensita' del potenziale/campo */
	double (*V)(const gas_t *g, const int *c);                  /* potenziale in c (NULL: nessuno, mosse uniformi) */
	void (*F)(const gas_t *g, const int *c, double *fv);        /* campo di forza fv[0..D-1] in c (NULL: nessuno) */
	int *Q;       /* occupazione: L^D int, 1 = cella occupata (li alloca genera_oggetti; NULL all'inizio) */
	int *O;       /* posizioni: N*D int, O[n*D+j] = coordinata j della particella n (idem) */
	long rifiutate;   /* mosse rifiutate finora (lo aggiornano passo_gas e passo_gas_pesato) */
};

// numero di celle L^D (look-up della potenza: era powint(L,D) / l[D])
static int gas_siti(const gas_t *g){
	int c=1;
	for(int i=0;i<g->dim;i++)
		c*=g->lato;
	return c;
}

// indice lineare della particella con coordinate c
static int gas_indice(const gas_t *g, const int *c){
	int q=0,pot=1;
	for(int j=0;j<g->dim;j++){
		q+=c[j]*pot;
		pot*=g->lato;
	}
	return q;
}

// libera Q e O (dopo l'ultimo uso del gas)
static void gas_libera(gas_t *g){
	free(g->Q); free(g->O);
	g->Q=NULL; g->O=NULL;
}

// posizionamento casuale di npart particelle senza sovrapposizione: alloca Q (L^D celle) e O (N*D) se servono,
// azzera Q, riempie O e azzera il contatore delle mosse rifiutate
static void genera_oggetti(gas_t *g){
	int q=0,rc=0,pot;
	if(!g->Q) g->Q=(int*)calloc((size_t)gas_siti(g),sizeof(int));
	if(!g->O) g->O=(int*)malloc(sizeof(int)*(size_t)g->npart*g->dim);
	if(!g->Q || !g->O){ fprintf(stderr,"genera_oggetti: memoria esaurita\n"); gas_libera(g); return; }
	int *Q=g->Q, *O=g->O;
	g->rifiutate=0;
	for(int i=0;i<gas_siti(g);i++)
		Q[i]=0;
	for(int i=0;i<g->npart;i++){
		do{
			q=0;pot=1;
			for(int j=0;j<g->dim;j++){
				rc=lrand48()%g->lato;
				O[i*g->dim+j]=rc;
				q+=rc*pot;
				pot*=g->lato;
			}
		}while(Q[q]);
		Q[q]=1;
	}
}

// sposta la particella n lungo l'asse i di s=+1 o -1 (condizioni periodiche) se la cella e' libera; restituisce 1 se la mossa e' rifiutata
static int gas_muovi(const gas_t *g, int n, int i, int s){
	int *Q=g->Q, *O=g->O;
	int q=gas_indice(g,O+n*g->dim);
	int co=(g->lato+O[n*g->dim+i]+s)%g->lato;
	int pot=1;
	for(int j=0;j<i;j++) pot*=g->lato;
	int d=q+(co-O[n*g->dim+i])*pot;
	if(Q[d]) return 1;
	Q[q]=0;
	O[n*g->dim+i]=co;
	Q[d]=1;
	return 0;
}

// un passo di dinamica uniforme: sceglie particella, asse e verso a caso, rifiuta se la cella e' occupata.
// aggiunge a g->rifiutate le mosse rifiutate; restituisce 1 se questa mossa e' stata rifiutata, 0 se eseguita
static int passo_gas(gas_t *g){
	int n=lrand48()%g->npart;
	int rc=lrand48()%g->dim;
	int s=2*(lrand48()%2)-1;
	int r=gas_muovi(g,n,rc,s);
	g->rifiutate+=r;
	return r;
}

// campo/potenziale di esempio: sella (x-L/2)*(y-L/2)*k (gasret0.c)
static double V_sella(const gas_t *g, const int *c){
	return (double)((c[0]-g->lato/2)*(c[1]-g->lato/2))*g->k;
}

// potenziale parabolico radiale ((x-L/2)^2+(y-L/2)^2)*k (gasret1.c)
static double V_parabolico(const gas_t *g, const int *c){
	return (double)((c[0]-g->lato/2)*(c[0]-g->lato/2)+(c[1]-g->lato/2)*(c[1]-g->lato/2))*g->k;
}

// potenziale a guscio (|r|-L/(2 sqrt2))^2*k intorno al centro (gasretV.c, gasretL.c)
static double V_guscio(const gas_t *g, const int *c){
	int x=c[0]-g->lato/2;
	int y=c[1]-g->lato/2;
	double sqr=sqrt((double)(x*x+y*y))-g->lato/(2*sqrt(2.0));
	return sqr*sqr*g->k;
}

// campo di forza (rotore) intorno al centro del reticolo: fv[0]=-y*r2, fv[1]=x*r2, le altre componenti 0 (gasretV.c, gasretL.c)
static void f_rotore(const gas_t *g, const int *c, double *fv){
	int x=c[0]-g->lato/2;
	int y=c[1]-g->lato/2;
	int r2=x*x+y*y;
	for(int q=0;q<g->dim;q++)
		fv[q]=(q==0)?(double)(-y)*r2:(q==1)?(double)x*r2:0;
}

// un passo pesato da potenziale g->V e campo g->F: sceglie la particella n, calcola per ogni direzione (asse i, verso s) il peso
// atan(lavoro del campo + V(c)-V(c'))/pi + 1/2 (sempre in (0,1)), sceglie la direzione con un numero casuale tra gli intervalli cumulati
// e muove se la cella e' libera. Aggiorna g->rifiutate; restituisce 1 se la mossa e' stata rifiutata, 0 se eseguita.
// CORRETTA: negli originali il peso era (int)(atan(..)/M_PI+1)*r (troncava a 0 o r) e q non veniva azzerato tra le particelle
static int passo_gas_pesato(gas_t *g){
	int n=lrand48()%g->npart;
	int *c=g->O+n*g->dim;
	int dim=g->dim;
	double M[2*8+1], fv[8];
	double v=g->V?g->V(g,c):0;
	if(g->F) g->F(g,c,fv); else for(int q=0;q<dim;q++) fv[q]=0;
	M[0]=0;
	for(int q=0;q<dim;q++){
		for(int s=0;s<2;s++){
			int cq=c[q];
			c[q]=(g->lato+c[q]+2*s-1)%g->lato;
			double vt=g->V?g->V(g,c):0;
			c[q]=cq;
			M[2*q+s+1]=M[2*q+s]+atan((2*s-1)*fv[q]+(v-vt))/M_PI+0.5;
		}
	}
	double rc=lrand48()/2147483648.0*M[2*dim];
	int scelta=2*dim-1;
	for(int i=0;i<2*dim;i++){
		if(M[i]<=rc && rc<M[i+1]){ scelta=i; break; }
	}
	int r=gas_muovi(g,n,scelta/2,2*(scelta%2)-1);
	g->rifiutate+=r;
	return r;
}

// scrive un frame: D righe (una per coordinata) di N valori + riga vuota (formato letto da anima_gas di mialib.grafici)
static void scrivi_posizioni(const gas_t *g, FILE *fp){
	const int *O=g->O;
	for(int j=0;j<g->dim;j++){
		for(int n=0;n<g->npart;n++){
			fprintf(fp,"%d \t",O[n*g->dim+j]);
		}
		fprintf(fp,"\n");
	}
	fprintf(fp,"\n");
}

// stampa a schermo le posizioni (una particella per riga)
static void stampa_posizioni(const gas_t *g){
	const int *O=g->O;
	for(int n=0;n<g->npart;n++){
		for(int j=0;j<g->dim;j++){
			printf("%d \t",O[n*g->dim+j]);
		}
		printf("\n");
	}
}

// frazione di mosse accettate in T passi (con g->rifiutate rifiutate), e valore teorico 1-(N-1)/(L^D-1) (mosse uniformi)
static void stampa_statistica_rifiuti(const gas_t *g, long T){
	printf("\n\n============= #p=%lf #ps=%lf \n",(double)(T-g->rifiutate)/T,1-(g->npart-1)/(double)(gas_siti(g)-1));
}

#endif /* MIALIB_GAS_H */
