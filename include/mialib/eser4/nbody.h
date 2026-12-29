/*
 * nbody.h - gravitazione di N corpi in D dimensioni (eser4/orbite.c, orbitem.c, orbites.c)
 *
 * Nei miei programmi O (numero di corpi), D (dimensioni), G, dt, T, p, d e le masse M erano #define e
 * un array globale. GENERALIZZATE: stanno in una struttura ncorpi_t passata per puntatore
 * (con nomi lunghi: nc, dim, mass, ogni, dcoll, perche' le macro L, D, p di reticolo.h romperebbero i campi D e p).
 * Le funzioni R, acc, en, E, EC, VER, RK4 hanno il suffisso _n (N corpi) per non scontrarsi con
 * quelle dell'oscillatore (integratori.h).
 *
 * Gli stati x[] e v[] hanno O*D elementi: x[i*D+q] e' la coordinata q del corpo i.
 */
#ifndef MIALIB_NBODY_H
#define MIALIB_NBODY_H

#include "../base/comune.h"

/* ===================================================================== */
/* 10. N CORPI (eser4: orbite.c, orbitem.c, orbites.c)                   */
/* ===================================================================== */

typedef struct {
	int nc;           /* numero di corpi (O negli originali) */
	int dim;          /* dimensioni, 2 o 3 (D negli originali) */
	const double *mass; /* masse, nc elementi (M negli originali) */
	double G;         /* costante gravitazionale (6.6743e-11) */
	double dt;        /* passo */
	double T;         /* tempo finale */
	int ogni;         /* scrive su file ogni "ogni" passi (p negli originali) */
	double dcoll;     /* sotto questa distanza stampa "collision!", 0 = mai (d negli originali) */
	double raggio;    /* le coppie piu' lontane non si attraggono, 0 = si attraggono sempre */
} ncorpi_t;

// distanza tra i corpi i e j (stampa "collision!" se sotto s->dcoll)
static double R_n(const ncorpi_t *s, const double *x, int i, int j){
	double r2=0;
	for(int q=0;q<s->dim;q++)
		r2+=pow(x[i*s->dim+q]-x[j*s->dim+q],2);
	if(r2<s->dcoll*s->dcoll)
		printf("collision!");
	return sqrt(r2);
}

// accelerazioni gravitazionali C (O*D) su ogni corpo (somma sulle coppie i!=j); attrattive.
// SEGNO CORRETTO: nel primo programma (orbite.c) era +=, cioe' repulsivo; le versioni successive (orbitem.c) hanno -= come qui
static void acc_n(const ncorpi_t *s, double *C, const double *x){
	for(int i=0;i<s->nc;i++){
		for(int q=0;q<s->dim;q++){
			C[i*s->dim+q]=0;
			for(int j=0;j<s->nc;j++){
				if (i != j){
					double r=R_n(s,x,i,j);
					if(s->raggio<=0 || r<s->raggio)
						C[i*s->dim+q]-=s->mass[j]*s->G*(x[i*s->dim+q]-x[j*s->dim+q])/pow(r,3);
				}
			}
		}
	}
}

// distanze di tutte le coppie: r[i*(i-1)/2+j] con j<i (nc*(nc-1)/2 elementi)
static void distanze_n(const ncorpi_t *s, double *r, const double *x){
	for(int i=0;i<s->nc;i++)
		for(int j=0;j<i;j++){
			double r2=0;
			for(int q=0;q<s->dim;q++)
				r2+=pow(x[i*s->dim+q]-x[j*s->dim+q],2);
			r[i*(i-1)/2+j]=sqrt(r2);
		}
}

// incontri ravvicinati (funzione C dei programmi): finche' una coppia e' sotto s->dcoll ricorda in h la distanza minima;
// quando si riallontana stampa "collision! r_min=..." e azzera. h (nc*(nc-1)/2) va azzerato all'inizio; r viene da distanze_n.
// Restituisce quanti incontri si sono chiusi in questa chiamata.
static int collisioni_n(const ncorpi_t *s, double *h, double t, const double *r){
	int c=0;
	for(int i=0;i<s->nc;i++)
		for(int j=0;j<i;j++){
			int ij=i*(i-1)/2+j;
			if(r[ij]>s->dcoll){
				if(h[ij]!=0){
					printf("collision! r_min=%lf tra %d e %d al t=%lf\n",h[ij],j,i,t);
					c++;
				}
				h[ij]=0;
			}else
				h[ij]=r[ij]>h[ij]&&h[ij]!=0?h[ij]:r[ij];
		}
	return c;
}

// energia totale (cinetica + potenziale gravitazionale); K (O elementi) riceve l'energia cinetica di ogni corpo, puo' essere NULL
static double en_n(const ncorpi_t *s, double *K, const double *x, const double *v){
	double E=0;
	for(int i=0;i<s->nc;i++){
		double Ki=0;
		for(int q=0;q<s->dim;q++)
			Ki+=0.5*s->mass[i]*pow(v[i*s->dim+q],2);
		if(K) K[i]=Ki;
		for(int j=0;j<s->nc;j++)
			if (i != j)
				E-=0.5*s->G*s->mass[i]*s->mass[j]/R_n(s,x,i,j);
		E+=Ki;
	}
	return E;
}

// scrive per ogni corpo: t, coordinate, velocita', (E-E0)/E0
static void scrivi_ncorpi(const ncorpi_t *s, FILE *fp, double t, const double *x, const double *v, double dE){
	for(int i=0;i<s->nc;i++){
		fprintf(fp, "%lf", t);
		for(int q=0;q<s->dim;q++) fprintf(fp, " \t %lf", x[i*s->dim+q]);
		for(int q=0;q<s->dim;q++) fprintf(fp, " \t %lf", v[i*s->dim+q]);
		fprintf(fp, " \t %lf \n", dE);
	}
}

// integratore Eulero-Cromer (v poi x); scrive su nome ogni s->ogni passi. x e v (O*D) sono modificati.
// NOTA: nell'originale E0 veniva ricalcolata a ogni passo (la colonna era la variazione per passo); qui e' rispetto all'energia iniziale
static void EC_n_param(const ncorpi_t *s, double t, double *x, double *v, const char *nome){
	FILE* fp = fopen( nome,"w");
	if(!fp) return;
	int N=s->nc*s->dim;
	long n=0;
	double *C=malloc(sizeof(double)*N);
	double E0=en_n(s,NULL,x,v);
	while (t<s->T){
		double E=en_n(s,NULL,x,v);
		if(n++%s->ogni==0)
			scrivi_ncorpi(s,fp,t,x,v,(E-E0)/E0);
		acc_n(s,C,x);
		for(int i=0;i<N;i++) v[i]=v[i]+C[i]*s->dt;
		for(int i=0;i<N;i++) x[i]=x[i]+v[i]*s->dt;
		t=n*s->dt;
	}
	free(C);
	fclose (fp);
}

// integratore di Eulero (x con v vecchia, poi acc su xt, poi v)
static void E_n_param(const ncorpi_t *s, double t, double *x, double *v, const char *nome){
	FILE* fp = fopen( nome,"w");
	if(!fp) return;
	int N=s->nc*s->dim;
	long n=0;
	double *C=malloc(sizeof(double)*N);
	double *xt=malloc(sizeof(double)*N);
	double E0=en_n(s,NULL,x,v);
	while (t<s->T){
		double E=en_n(s,NULL,x,v);
		if(n++%s->ogni==0)
			scrivi_ncorpi(s,fp,t,x,v,(E-E0)/E0);
		for(int i=0;i<N;i++) xt[i]=x[i];
		for(int i=0;i<N;i++) x[i]=x[i]+v[i]*s->dt;
		acc_n(s,C,xt);
		for(int i=0;i<N;i++) v[i]=v[i]+C[i]*s->dt;
		t=n*s->dt;
	}
	free(C); free(xt);
	fclose (fp);
}

// integratore velocity-Verlet
static void VER_n_param(const ncorpi_t *s, double t, double *x, double *v, const char *nome){
	FILE* fp = fopen( nome,"w");
	if(!fp) return;
	int N=s->nc*s->dim;
	long n=0;
	double *C=malloc(sizeof(double)*N);
	double *a0=malloc(sizeof(double)*N);
	double E0=en_n(s,NULL,x,v);
	while (t<s->T){
		double E=en_n(s,NULL,x,v);
		if(n++%s->ogni==0)
			scrivi_ncorpi(s,fp,t,x,v,(E-E0)/E0);
		acc_n(s,a0,x);
		for(int i=0;i<N;i++) x[i]=x[i] + v[i]*s->dt+ 0.5*a0[i]*s->dt*s->dt;
		t=n*s->dt;
		acc_n(s,C,x);
		for(int i=0;i<N;i++) v[i]=v[i] + 0.5*(C[i]+a0[i])*s->dt;
	}
	free(C); free(a0);
	fclose(fp);
}

// integratore Runge-Kutta 4 (k = derivate di x, l = derivate di v; xt = stati intermedi)
static void RK4_n_param(const ncorpi_t *s, double t, double *x, double *v, const char *nome){
	FILE* fp = fopen( nome,"w");
	if(!fp) return;
	int N=s->nc*s->dim;
	long n=0;
	double *w=malloc(sizeof(double)*10*N);
	double *C=w, *xt=w+N, *k1=w+2*N, *k2=w+3*N, *k3=w+4*N, *k4=w+5*N, *l1=w+6*N, *l2=w+7*N, *l3=w+8*N, *l4=w+9*N;
	double E0=en_n(s,NULL,x,v);
	double dt=s->dt;
	while (t<s->T){
		double E=en_n(s,NULL,x,v);
		if(n++%s->ogni==0)
			scrivi_ncorpi(s,fp,t,x,v,(E-E0)/E0);
		acc_n(s,C,x);
		for(int i=0;i<N;i++){ l1[i]=C[i]; k1[i]=v[i]; xt[i]=x[i]+0.5*dt*k1[i]; }
		acc_n(s,C,xt);
		for(int i=0;i<N;i++){ l2[i]=C[i]; k2[i]=v[i]+0.5*dt*l1[i]; xt[i]=x[i]+0.5*dt*k2[i]; }
		acc_n(s,C,xt);
		for(int i=0;i<N;i++){ l3[i]=C[i]; k3[i]=v[i]+0.5*dt*l2[i]; xt[i]=x[i]+dt*k3[i]; }
		acc_n(s,C,xt);
		for(int i=0;i<N;i++){ l4[i]=C[i]; k4[i]=v[i]+dt*l3[i]; }
		for(int i=0;i<N;i++){
			x[i]= x[i] + dt*(k1[i]+2*k2[i]+2*k3[i]+k4[i])/6;
			v[i]= v[i] + dt*(l1[i]+2*l2[i]+2*l3[i]+l4[i])/6;
		}
		t=n*dt;
	}
	free(w);
	fclose(fp);
}

/* nome del file di uscita facoltativo: se non lo scrivi i file si chiamano come li legge mialib.grafici
 * (cromer.txt, eulero.txt, verlet.txt, RK4.txt):   RK4_n(&s, t, x, v)   oppure   RK4_n(&s, t, x, v, "mio.txt") */
#define MIALIB_NBODY_SEL(_1,_2,_3,_4,_5,N,...) N
#define EC_n(...)  MIALIB_NBODY_SEL(__VA_ARGS__, EC_n_param,  EC_n_4, 0)(__VA_ARGS__)
#define E_n(...)   MIALIB_NBODY_SEL(__VA_ARGS__, E_n_param,   E_n_4, 0)(__VA_ARGS__)
#define VER_n(...) MIALIB_NBODY_SEL(__VA_ARGS__, VER_n_param, VER_n_4, 0)(__VA_ARGS__)
#define RK4_n(...) MIALIB_NBODY_SEL(__VA_ARGS__, RK4_n_param, RK4_n_4, 0)(__VA_ARGS__)
#define EC_n_4(s, t, x, v)  EC_n_param((s), (t), (x), (v), "cromer.txt")
#define E_n_4(s, t, x, v)   E_n_param((s), (t), (x), (v), "eulero.txt")
#define VER_n_4(s, t, x, v) VER_n_param((s), (t), (x), (v), "verlet.txt")
#define RK4_n_4(s, t, x, v) RK4_n_param((s), (t), (x), (v), "RK4.txt")

#endif /* MIALIB_NBODY_H */
