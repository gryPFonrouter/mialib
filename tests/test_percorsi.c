/* Controlla che i vecchi percorsi degli header (prima del riordino in cartelle) e i nuovi diano le stesse cose.
   Compilare: gcc -std=c11 -Wall -Wextra -Iinclude tests/test_percorsi.c -o test_percorsi -lm  (attesi: 19 vecchi + 19 nuovi percorsi, exit 0) */
#include <mialib/comune.h>
#include <mialib/piattaforma.h>
#include <mialib/array.h>
#include <mialib/vettori.h>
#include <mialib/fourier.h>
#include <mialib/rng.h>
#include <mialib/benchmark.h>
#include <mialib/terminale.h>
#include <mialib/life.h>
#include <mialib/numeri.h>
#include <mialib/integratori.h>
#include <mialib/oscillatori.h>
#include <mialib/nbody.h>
#include <mialib/casuale.h>
#include <mialib/gas.h>
#include <mialib/cluster.h>
#include <mialib/percolazione.h>
#include <mialib/lifed.h>
#include <mialib/reticolo.h>
/* gli stessi file con i percorsi nuovi: i guard evitano doppie definizioni, quindi se i rimandi sono giusti compila */
#include <mialib/base/comune.h>
#include <mialib/base/piattaforma.h>
#include <mialib/base/array.h>
#include <mialib/base/vettori.h>
#include <mialib/base/fourier.h>
#include <mialib/base/rng.h>
#include <mialib/base/benchmark.h>
#include <mialib/base/terminale.h>
#include <mialib/base/life.h>
#include <mialib/eser2/numeri.h>
#include <mialib/eser3/integratori.h>
#include <mialib/eser3/oscillatori.h>
#include <mialib/eser4/nbody.h>
#include <mialib/eser5/casuale.h>
#include <mialib/eser6/gas.h>
#include <mialib/eser7/cluster.h>
#include <mialib/eser7/percolazione.h>
#include <mialib/eser8/lifed.h>
#include <mialib/eser8/reticolo.h>
#include <mialib/mialib.h>
int main(void){
	int v[3] = {3, 1, 2};
	ordina(v, 3);
	int ok = (v[0] == 1 && v[2] == 3 && ccr(12345) == 5 && gas_siti(&(gas_t){2, 4, 1, 0, NULL, NULL, NULL, NULL, 0}) == 16);
	printf("percorsi vecchi e nuovi: %s\n", ok ? "OK" : "ERRORE");
	return ok ? 0 : 1;
}
