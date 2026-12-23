/*
 * rng.h - numeri casuali xoshiro256** e rimescolo (percolazione_algoritmi.h)
 */
#ifndef MIALIB_RNG_H
#define MIALIB_RNG_H

#include "comune.h"

/* ===================================================================== */
/* 5. NUMERI CASUALI (percolazione_algoritmi.h) - xoshiro256**           */
/* ===================================================================== */

typedef struct { uint64_t s[4]; } rng_t;

static inline uint64_t rotl64(uint64_t x, unsigned k) {
	return (x << k) | (x >> (64U - k));
}

static inline uint64_t splitmix64(uint64_t *stato) {
	*stato += 0x9E3779B97F4A7C15ULL;
	uint64_t z = *stato;
	z = (z ^ (z >> 30U)) * 0xBF58476D1CE4E5B9ULL;
	z = (z ^ (z >> 27U)) * 0x94D049BB133111EBULL;
	return z ^ (z >> 31U);
}

static inline void rng_inizializza(rng_t *r, uint64_t seme) {
	for (size_t i = 0; i < 4; ++i) {
		r->s[i] = splitmix64(&seme);
	}
}

static inline uint64_t rng_prossimo(rng_t *r) {
	const uint64_t risultato = rotl64(r->s[1] * 5U, 7U) * 9U;
	const uint64_t t = r->s[1] << 17U;
	r->s[2] ^= r->s[0];
	r->s[3] ^= r->s[1];
	r->s[1] ^= r->s[2];
	r->s[0] ^= r->s[3];
	r->s[2] ^= t;
	r->s[3] = rotl64(r->s[3], 45U);
	return risultato;
}

// numero uniforme in [0,1)
static inline double rng_uniforme(rng_t *r) {
	return (double)(rng_prossimo(r) >> 11U) * (1.0 / 9007199254740992.0);
}

// Fisher-Yates con xorshift64 inizializzato da splitmix (dal main di cluster_eser7: rimescolo dell'ordine dei siti)
// GENERALIZZATA: era un blocco dentro il main; qui rimescola order[0..n-1] con il seme se
static inline void rimescola(uint32_t *order, int n, uint64_t se) {
	uint64_t rng=se+0x9e3779b97f4a7c15ULL;
	rng=(rng^(rng>>30))*0xbf58476d1ce4e5b9ULL;
	rng=(rng^(rng>>27))*0x94d049bb133111ebULL;
	rng=rng^(rng>>31);
	for(int i=n-1;i>0;i--){
		rng^=rng<<13; rng^=rng>>7; rng^=rng<<17;
		int j=(int)(((uint64_t)(uint32_t)rng*(uint32_t)(i+1))>>32);
		uint32_t tmp=order[i];
		order[i]=order[j];
		order[j]=tmp;
	}
}

// xorshift64* (dal mio cercatore di glider): stato su 64 bit, mai zero
static inline uint64_t xorshift64star(uint64_t *stato) {
	uint64_t x = *stato ? *stato : 0x9E3779B97F4A7C15ULL;
	x ^= x >> 12;
	x ^= x << 25;
	x ^= x >> 27;
	*stato = x;
	return x * 2685821657736338717ULL;
}

#endif /* MIALIB_RNG_H */
