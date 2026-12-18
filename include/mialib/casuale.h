/*
 * casuale.h - random walk (eser5/random_walk.c, random_walk2.c, random.c)
 */
#ifndef MIALIB_CASUALE_H
#define MIALIB_CASUALE_H

#include "comune.h"

/* ===================================================================== */
/* 8. RANDOM WALK (eser5)                                                */
/* ===================================================================== */

#define MIALIB_NCAMMINATORI 5000   /* camminatori dell'ensemble (nell'originale 5000 fissi) */

// random walk 1D con lrand48: scrive su nome una riga per passo "j \t x \t x^2" (L passi, seme seed)
// GENERALIZZATA: L, seed e il nome del file erano #define e una stringa nel main
static void random_walk_lrand48(const char *nome, long long passi, long seed){
FILE* fp = fopen(nome,"w");
if(!fp) return;
srand48(seed);
long long int x=0;
for(long long int j=0;j<passi;j++){
x+=2*(lrand48()%2)-1;
fprintf(fp,"%lld \t %lld \t %lld \n",j,x,x*x);
}
fclose(fp);
}

// ensemble di camminatori 1D con generatore moltiplicativo r*=a (a = 1181783487276652981, r iniziale = seed+i),
// scrive "t \t <x> \t <x^2>" (medie sull'ensemble) per ognuno dei L passi
// GENERALIZZATA: L, seed e nome erano #define/stringa. CORRETTA: nell'originale f=(double)(r/IRM) era una divisione intera
// con overflow di long long con segno (comportamento indefinito, passo quasi sempre +1); qui r e' senza segno
// e f = r/2^64 e' uniforme in [0,1)
static void random_walk_ensemble_lcg(const char *nome, long long passi, long seed){
FILE *pf=fopen(nome,"w");
if(!pf) return;
const uint64_t a = 1181783487276652981ULL;
uint64_t r[MIALIB_NCAMMINATORI];
long long y[MIALIB_NCAMMINATORI];
double my=0,my2=0;
for (int i=0; i<MIALIB_NCAMMINATORI;i++){
y[i]=0;
r[i]=(uint64_t)(seed+i);
}
for (long long i=0; i<passi;i++){
fprintf(pf, "%lld \t %lf \t %lf \n",i,my,my2);
my2=0;
my=0;
for (int j=0; j<MIALIB_NCAMMINATORI;j++){
	r[j]*=a;
	double f=(double)(r[j]>>11)*(1.0/9007199254740992.0);
	y[j]= (f > 0.5) ? y[j]+1:y[j]-1;
	my+=y[j]/(double)MIALIB_NCAMMINATORI;
	my2+=y[j]*y[j]/(double)MIALIB_NCAMMINATORI;
}
}
fclose(pf);
}

// come sopra ma 2D (due estrazioni per camminatore): scrive ogni p passi "t \t <x> \t <y> \t <r^2>"
// CORRETTA come sopra; inoltre nell'originale my2 usava una divisione intera (perdeva la parte frazionaria)
static void random_walk_ensemble_lcg_2D(const char *nome, long long passi, long seed, int ogni){
FILE *pf=fopen(nome,"w");
if(!pf) return;
const uint64_t a = 1181783487276652981ULL;
uint64_t r[MIALIB_NCAMMINATORI];
long long y[2][MIALIB_NCAMMINATORI];
double my0=0,my1=0,my2=0;
for (int i=0; i<MIALIB_NCAMMINATORI;i++){
y[0][i]=0;
y[1][i]=0;
r[i]=(uint64_t)(seed+i);
}
for (long long i=0; i<passi;i++){
if(i%ogni==0)
fprintf(pf, "%lld \t %lf \t %lf \t %lf \n",i,my0,my1,my2);
my0=0;
my1=0;
my2=0;
for (int j=0; j<MIALIB_NCAMMINATORI;j++){
		r[j]*=a;
		double f=(double)(r[j]>>11)*(1.0/9007199254740992.0);
		y[0][j]= (f > 0.5) ? y[0][j]+1:y[0][j]-1;
		r[j]*=a;
		f=(double)(r[j]>>11)*(1.0/9007199254740992.0);
		y[1][j]= (f > 0.5) ? y[1][j]+1:y[1][j]-1;
		my0+=((double)y[0][j]/MIALIB_NCAMMINATORI);
		my1+=((double)y[1][j]/MIALIB_NCAMMINATORI);
		my2+=(double)(y[0][j]*y[0][j]+y[1][j]*y[1][j])/MIALIB_NCAMMINATORI;
  }
}
fclose(pf);
}

#endif /* MIALIB_CASUALE_H */
