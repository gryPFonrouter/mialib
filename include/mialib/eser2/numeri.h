/*
 * numeri.h - numeri primi, cifre, cambio di base, periodo di un generatore congruenziale
 *            (primi.c, basi.c, eser5: periodo con vettore tau)
 */
#ifndef MIALIB_NUMERI_H
#define MIALIB_NUMERI_H

#include "../base/comune.h"

/* ===================================================================== */
/* 7. NUMERI (primi.c, basi.c, eser5)                                    */
/* ===================================================================== */

// primi fino a c per divisione solo per i primi gia' trovati (con taglio d[i]^2>a); i primi sono scritti in d[0..m-1] e stampati
// restituisce m = quanti sono. GENERALIZZATA: era un blocco del main (c letto con scanf, d era un VLA di c elementi).
// d deve avere almeno c elementi (basta anche meno: pi(c) elementi)
static long long int primi(long long int c, long long int *d)
{
long long int m=1,i,a=2;
d[0]=2;
printf("%15lld ", d[0]);
while(a<=c)
{
i=0;
while(i<m && a%d[i]!=0)
{
	if(d[i]*d[i]>a)
	{
		d[m]=a;
		printf("%15lld ", d[m]);
		m++;
		break;
	}
	i++;
}
a++;
}
return m;
}

// numero di cifre decimali di un long long (ricorsiva)
static int ccr(long long n) {
    n = llabs(n);
    if (n < 10) {
        return 1;
    }
    return 1 + ccr(n / 10);
}

// da base b a base 10 (Horner, senza pow()): cifre[0..n-1] sono le cifre in base b, la prima e' la piu' significativa
// GENERALIZZATA: era un blocco del main (cifre lette con scanf)
static long long base_a_10(int b, int n, const int *cifre) {
    long long s = 0;
    for (int i = 0; i < n; i++)
    {
        s = s * b + cifre[i];
    }
    return s;
}

// da base 10 a base l (senza log(), pow() e floor()): scrive le cifre in cifre[] (la prima e' la piu' significativa) e restituisce quante sono
// GENERALIZZATA: era un blocco del main che stampava le cifre. cifre[] deve avere almeno 64 elementi (basta per ogni base l>=2)
static int base_da_10(long long s, int l, int *cifre) {
    long long pot = 1, m;
    int n = 0;
    while (pot <= s / l)
    {
        pot *= l;
    }
    while (pot > 0)
    {
        m = s / pot;
        cifre[n++] = (int)m;
        s %= pot;
        pot /= l;
    }
    return n;
}

// periodo di x -> (a*x + b) % m partendo da seed % m, con vettore tau (tau[n] = istante della prima uscita di n; 0 = mai uscito)
// GENERALIZZATA: era un blocco del main con a, b, m, seed fissi. Esempio (7,7,10) con seed 7: tau[7]=1; torna a 7 a t=5 -> periodo 4
static long periodo_lcg(long a, long b, long m, long seed){
	long t;
	long *tau = (long *)calloc((size_t)m, sizeof(long));
	long x = seed % m; t = 1;
	while (tau[x] == 0) { tau[x] = t; x = (a*x + b) % m; t++; }
	long period = t - tau[x]; free(tau);
	return period;
}

#endif /* MIALIB_NUMERI_H */
