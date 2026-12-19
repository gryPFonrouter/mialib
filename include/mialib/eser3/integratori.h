/*
 * integratori.h - Eulero-Cromer, Eulero, Verlet, Runge-Kutta 4 (eser3)
 */
#ifndef MIALIB_INTEGRATORI_H
#define MIALIB_INTEGRATORI_H

#include "../base/comune.h"

/* ===================================================================== */
/* 4. INTEGRATORI PER OSCILLATORE / PENDOLO (eser3: EC, E, VER, RK4)     */
/* ===================================================================== */
/*
 * Tutti scrivono su file (colonne: t, x, v, (E-E0)/E0) ogni p passi.
 *   t,x,v : condizioni iniziali      dt, T : passo e tempo finale     p : scrivo una riga ogni p passi
 *   f(x,v,t) : accelerazione         en(x,v) : energia                nome : file di uscita
 * GENERALIZZATA: nell'originale dt, T, p erano #define e f una funzione globale (con parametro s(x));
 * la colonna 4 e' riferita all'energia iniziale E0 come in eser3.c / eser3v.c.
 */
typedef double (*acc_fn)(double x, double v, double t);
typedef double (*en_fn)(double x, double v);

/*
 * Due modi di chiamare ognuno dei quattro integratori (stesso nome):
 *   1) come sempre, 9 argomenti nell'ordine:    RK4(t, x, v, dt, T, p, f, en, nome)
 *   2) con i nomi, in qualsiasi ordine e saltando quelli che vanno bene predefiniti:
 *                                               RK4(.x=1, .v=0, .f=f, .en=en)
 *      campo   predefinito se non lo scrivi
 *      .t      0
 *      .x      0          (di solito va scritto)
 *      .v      0
 *      .dt     0.01       (anche se scrivi 0)
 *      .T      10         (anche se scrivi 0)
 *      .p      1          (anche se scrivi 0)
 *      .f      obbligatoria (accelerazione)
 *      .en     energia costante (la colonna 4 del file vale 0)
 *      .nome   "eulero.txt" (E), "cromer.txt" (EC), "verlet.txt" (VER), "RK4.txt" (RK4): i nomi che legge mialib.grafici
 * Il modo 2 vale quando gli argomenti non sono esattamente 9 (con 9 numeri e nomi insieme usa comunque il modo 1).
 */
typedef struct { double t, x, v, dt, T; int p; acc_fn f; en_fn en; const char *nome; } integra_t;
static double integra_en_costante(double x, double v){ (void)x; (void)v; return 1.0; }

// Eulero-Cromer (aggiorna prima v poi x)
static void EC_param(double t, double x, double v, double dt, double T, int p, acc_fn f, en_fn en, const char * nome){ FILE* fp = fopen( nome,"w");
	long n=0; double E0 = en(x,v); while (t<T){
		if(n++%p==0)
		fprintf(fp, "%lf \t %lf \t %lf \t %lf \n", t, x, v, (en(x,v)-E0)/E0);
		v= v + f(x,v,t)*dt;
		x=x + v*dt;
		t=n*dt;
	} fclose (fp); }

// Eulero esplicito
static void E_param(double t, double x, double v, double dt, double T, int p, acc_fn f, en_fn en, const char * nome){ FILE* fp = fopen( nome,"w");
	long n=0; double E0 = en(x,v); while (t<T){
		if(n++%p==0)
		fprintf(fp, "%lf \t %lf \t %lf \t %lf \n", t, x, v, (en(x,v)-E0)/E0);
		double xv= x;
		x=x + v*dt;
		v= v+f(xv,v,t)*dt;
		t=n*dt;
	} fclose (fp); }

// Verlet velocita'
static void  VER_param(double t, double x, double v, double dt, double T, int p, acc_fn f, en_fn en, const char * nome){ FILE* pf = fopen( nome,"w");
	long n=0; double E0 = en(x,v); while (t<T){
		if(n++%p==0)
		fprintf(pf, "%lf \t %lf \t %lf \t %lf \n", t, x, v, (en(x,v)-E0)/E0);
		double a0 = f(x,v,t);
		x=x + v*dt+ 0.5*f(x,v,t)*dt*dt;
		t=n*dt;
		v= v + 0.5*(f(x,v,t)+a0)*dt;
	} fclose(pf); }

// Runge-Kutta 4
static void  RK4_param(double t, double x, double v, double dt, double T, int p, acc_fn f, en_fn en, const char * nome){ FILE* pf = fopen( nome,"w");
	long n=0; double E0 = en(x,v); while (t<T){
		if(n++%p==0)
		fprintf(pf, "%lf \t %lf \t %lf \t %lf \n", t, x, v, (en(x,v)-E0)/E0);
		double l1= f(x,v,t);
		double k1=v;
		double l2=f(x+0.5*dt*k1,v+0.5*l1*dt,t+0.5*dt);
		double k2=v + 0.5*dt*l1;
		double l3=f(x+0.5*dt*k2,v+0.5*l2*dt,t+0.5*dt);
		double k3=v + 0.5*dt*l2;
		double l4=f(x+dt*k3,v+l3*dt,t+dt);
		double k4=v + dt*l4;

		x= x + dt*(k1+2*k2+2*k3+k4)/6;
		v= v + dt*(l1+2*l2+2*l3+l4)/6;
		t=n*dt;
	} fclose(pf); }

/* ---- le due forme di chiamata (vedi sopra) ---- */
static void integra_completa(integra_t *s, const char *nome_pred){
	if(s->dt<=0) s->dt=0.01;
	if(s->T<=0) s->T=10;
	if(s->p<=0) s->p=1;
	if(!s->en) s->en=integra_en_costante;
	if(!s->nome) s->nome=nome_pred;
}
static void EC_nomi(integra_t s){ integra_completa(&s,"cromer.txt"); EC_param(s.t,s.x,s.v,s.dt,s.T,s.p,s.f,s.en,s.nome); }
static void E_nomi(integra_t s){ integra_completa(&s,"eulero.txt"); E_param(s.t,s.x,s.v,s.dt,s.T,s.p,s.f,s.en,s.nome); }
static void VER_nomi(integra_t s){ integra_completa(&s,"verlet.txt"); VER_param(s.t,s.x,s.v,s.dt,s.T,s.p,s.f,s.en,s.nome); }
static void RK4_nomi(integra_t s){ integra_completa(&s,"RK4.txt"); RK4_param(s.t,s.x,s.v,s.dt,s.T,s.p,s.f,s.en,s.nome); }

#define MIALIB_INTEGRA_SEL(_1,_2,_3,_4,_5,_6,_7,_8,_9,N,...) N
#define EC_pos(...)    EC_param(__VA_ARGS__)
#define EC_nom(...)    EC_nomi((integra_t){__VA_ARGS__})
#define E_pos(...)     E_param(__VA_ARGS__)
#define E_nom(...)     E_nomi((integra_t){__VA_ARGS__})
#define VER_pos(...)   VER_param(__VA_ARGS__)
#define VER_nom(...)   VER_nomi((integra_t){__VA_ARGS__})
#define RK4_pos(...)   RK4_param(__VA_ARGS__)
#define RK4_nom(...)   RK4_nomi((integra_t){__VA_ARGS__})
#define EC(...)  MIALIB_INTEGRA_SEL(__VA_ARGS__, EC_pos,  EC_nom,  EC_nom,  EC_nom,  EC_nom,  EC_nom,  EC_nom,  EC_nom,  EC_nom,  EC_nom)(__VA_ARGS__)
#define E(...)   MIALIB_INTEGRA_SEL(__VA_ARGS__, E_pos,   E_nom,   E_nom,   E_nom,   E_nom,   E_nom,   E_nom,   E_nom,   E_nom,   E_nom)(__VA_ARGS__)
#define VER(...) MIALIB_INTEGRA_SEL(__VA_ARGS__, VER_pos, VER_nom, VER_nom, VER_nom, VER_nom, VER_nom, VER_nom, VER_nom, VER_nom, VER_nom)(__VA_ARGS__)
#define RK4(...) MIALIB_INTEGRA_SEL(__VA_ARGS__, RK4_pos, RK4_nom, RK4_nom, RK4_nom, RK4_nom, RK4_nom, RK4_nom, RK4_nom, RK4_nom, RK4_nom)(__VA_ARGS__)

#endif /* MIALIB_INTEGRATORI_H */
