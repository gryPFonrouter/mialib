/*
 * oscillatori.h - accelerazioni ed energie di oscillatore armonico e pendolo, con smorzamento e forzante (eser3/eser3.c, eser3n.c, eser3lab.c)
 *
 * Da usare con gli integratori di integratori.h (EC, E, VER, RK4): sono gia' nella forma acc_fn / en_fn.
 *   RK4(0, 1, 0, 0.01, 30, 1, osc_acc_pendolo, osc_en_pendolo, "rk4.txt");
 *
 * Nei miei programmi i parametri g, o, m, A, G, l, forz erano #define e una variabile globale. Qui sono i campi della
 * variabile globale osc (come gli originali: la funzione di accelerazione non ha altri argomenti), da cambiare prima di integrare:
 *   osc.o = 2.0; osc.forz = 1;
 */
#ifndef MIALIB_OSCILLATORI_H
#define MIALIB_OSCILLATORI_H

#include "../base/comune.h"

/* ===================================================================== */
/* 14. OSCILLATORI (eser3)                                               */
/* ===================================================================== */

typedef struct {
	double g;     /* accelerazione di gravita' (9.80665) */
	double o;     /* pulsazione propria omega (3.0) */
	double m;     /* massa (10) */
	double A;     /* coefficiente di smorzamento viscoso (0.3; 0 = nessuno) */
	double G;     /* ampiezza della forzante (3.0) */
	double l;     /* pulsazione della forzante (3.0) */
	int forz;     /* 1 = forzante attiva, 0 = spenta */
	double mu;    /* parametro di Van der Pol (1) */
} osc_t;

static osc_t osc = {9.80665, 3.0, 10, 0.3, 3.0, 3.0, 0, 1};

// smorzamento viscoso: -A*v
static double osc_sm(double v){ return -v*osc.A; }

// forzante periodica (attiva solo se osc.forz=1): forz*(-G/m)*cos(l*t)
static double osc_F(double t){ return osc.forz*(-osc.G/osc.m)*cos(osc.l*t); }

// accelerazione di richiamo del pendolo: -o^2 sin(th)
static double osc_phi(double th){ return (-osc.o*osc.o)*sin(th); }

// accelerazione di richiamo dell'oscillatore armonico: -o^2 y
static double osc_ohi(double y){ return (-osc.o*osc.o)*y; }

// accelerazione totale del pendolo (richiamo + forzante + smorzamento): forma acc_fn(x,v,t) per gli integratori
static double osc_acc_pendolo(double th, double v, double t){ return osc_phi(th) + osc_F(t) + osc_sm(v); }

// accelerazione totale dell'oscillatore armonico (richiamo + forzante + smorzamento)
static double osc_acc_armonico(double y, double v, double t){ return osc_ohi(y) + osc_F(t) + osc_sm(v); }

// oscillatore di Van der Pol: (mu - mu x^2) v - x, al posto di richiamo + forzante + smorzamento (mu=1 nell'originale)
static double osc_acc_vdp(double x, double v, double t){ (void)t; return osc.mu*(1-x*x)*v-x; }

// energia del pendolo, in unita' adimensionalizzate con g/o^2: forma en_fn(x,v)
static double osc_en_pendolo(double th, double w){ return 0.5*osc.m*(osc.g*osc.g/(osc.o*osc.o*osc.o*osc.o))*w*w + osc.m*osc.g*(osc.g/(osc.o*osc.o))*(1-cos(th)); }

// energia dell'oscillatore armonico: 1/2 m v^2 + 1/2 m o^2 y^2
static double osc_en_armonico(double y, double v){ return 0.5*osc.m*v*v + 0.5*(osc.m*osc.o*osc.o)*y*y; }

#endif /* MIALIB_OSCILLATORI_H */
