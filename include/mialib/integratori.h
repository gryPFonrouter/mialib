/*
 * integratori.h - Eulero-Cromer, Eulero, Verlet, Runge-Kutta 4 (eser3)
 */
#ifndef MIALIB_INTEGRATORI_H
#define MIALIB_INTEGRATORI_H

#include "comune.h"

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

// Eulero-Cromer (aggiorna prima v poi x)
static void EC(double t, double x, double v, double dt, double T, int p, acc_fn f, en_fn en, const char * nome){ FILE* fp = fopen( nome,"w");
	long n=0; double E0 = en(x,v); while (t<T){
		if(n++%p==0)
		fprintf(fp, "%lf \t %lf \t %lf \t %lf \n", t, x, v, (en(x,v)-E0)/E0);
		v= v + f(x,v,t)*dt;
		x=x + v*dt;
		t=n*dt;
	} fclose (fp); }

// Eulero esplicito
static void E(double t, double x, double v, double dt, double T, int p, acc_fn f, en_fn en, const char * nome){ FILE* fp = fopen( nome,"w");
	long n=0; double E0 = en(x,v); while (t<T){
		if(n++%p==0)
		fprintf(fp, "%lf \t %lf \t %lf \t %lf \n", t, x, v, (en(x,v)-E0)/E0);
		double xv= x;
		x=x + v*dt;
		v= v+f(xv,v,t)*dt;
		t=n*dt;
	} fclose (fp); }

// Verlet velocita'
static void  VER(double t, double x, double v, double dt, double T, int p, acc_fn f, en_fn en, const char * nome){ FILE* pf = fopen( nome,"w");
	long n=0; double E0 = en(x,v); while (t<T){
		if(n++%p==0)
		fprintf(pf, "%lf \t %lf \t %lf \t %lf \n", t, x, v, (en(x,v)-E0)/E0);
		double a0 = f(x,v,t);
		x=x + v*dt+ 0.5*f(x,v,t)*dt*dt;
		t=n*dt;
		v= v + 0.5*(f(x,v,t)+a0)*dt;
	} fclose(pf); }

// Runge-Kutta 4
static void  RK4(double t, double x, double v, double dt, double T, int p, acc_fn f, en_fn en, const char * nome){ FILE* pf = fopen( nome,"w");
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

#endif /* MIALIB_INTEGRATORI_H */
