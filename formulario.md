# Formulario di `mialib`

Per ogni funzione: la riga di dichiarazione, **cosa inserire in ogni posto** (nell'ordine), **cosa fa** e una chiamata di esempio.
Gli argomenti con `=` (Python) sono facoltativi. In C gli argomenti marcati OUT sono indirizzi dove la funzione scrive il risultato.
Per sapere quali file e formati usano le funzioni dei grafici e delle animazioni vedi la guida (`guida.md`).


# PARTE C - libreria C (header-only)

> Si usa con  #include <mialib/mialib.h>  (tutto, nessun percorso da scrivere) oppure un solo header, es. #include <mialib/eser3/integratori.h>; il vecchio nome #include <mialib/integratori.h> funziona ancora. Compilare: gcc -std=c11 -Iinclude prog.c -o prog -lm. Gli array di dimensione indicata dalla funzione li prepari tu (malloc/calloc o array statico). Le sezioni seguono le cartelle di include/mialib/, ordinate come i miei programmi: base, eser2, eser3, ... eser8.

### Cartella `base/`

## 1. Array di interi (array.h)  [base/]

```
double media(int v[], int n)
```
| Posto | Cosa inserire |
|---|---|
| `v` | array di int di cui fare la media |
| `n` | quanti elementi ha v |

**Cosa fa:** Restituisce la media aritmetica dei primi n elementi.

**Esempio:** `int v[]={3,1,2}; double m = media(v,3);   /* m = 2.0 */`

```
void ordina(int v[], int n)
```
| Posto | Cosa inserire |
|---|---|
| `v` | array da ordinare (viene modificato) |
| `n` | quanti elementi ha v |

**Cosa fa:** Ordina v in modo crescente (bubble sort).

**Esempio:** `ordina(v,3);`

```
void stampa(int v[], int n)
```
| Posto | Cosa inserire |
|---|---|
| `v` | array da stampare |
| `n` | quanti elementi ha v |

**Cosa fa:** Scrive gli elementi di v sullo schermo, separati da spazio.

**Esempio:** `stampa(v,3);`


## 2. Vettori 3D (vettori.h)  [base/]

```
struct vec { double x,y,z; }   struct vec xvec(struct vec a, struct vec b)
```
| Posto | Cosa inserire |
|---|---|
| `a` | primo vettore (campi x, y, z) |
| `b` | secondo vettore |

**Cosa fa:** Prodotto vettoriale a x b. Restituisce un struct vec.

**Esempio:** `struct vec a={1,0,0}, b={0,1,0}; struct vec c = xvec(a,b);   /* c = (0,0,1) */`

```
struct vec ovec(struct vec a, struct vec b)
```
| Posto | Cosa inserire |
|---|---|
| `a` | primo vettore |
| `b` | secondo vettore |

**Cosa fa:** Prodotto componente per componente (x*x, y*y, z*z). La somma delle tre componenti e' il prodotto scalare.

**Esempio:** `struct vec p = ovec(a,b); double scalare = p.x+p.y+p.z;`


## 3. Fourier (fourier.h)  [base/]

```
void trsf(double k, int i, int n, double fi, double *x, double *y)
```
| Posto | Cosa inserire |
|---|---|
| `k` | frequenza da calcolare (numero di oscillazioni su n campioni) |
| `i` | indice del campione che stai aggiungendo (0..n-1) |
| `n` | numero totale di campioni |
| `fi` | valore del campione i, cioe' f(i) |
| `x` | indirizzo (&x) della parte reale: ci viene sommato il contributo |
| `y` | indirizzo (&y) della parte immaginaria: ci viene sommato il contributo |

**Cosa fa:** Aggiunge a (*x,*y) il contributo del campione i alla trasformata di frequenza k. Si azzerano x e y, poi si chiama trsf per ogni i da 0 a n-1. Modulo = sqrt(x*x+y*y).

**Esempio:** `double x=0,y=0; for(int i=0;i<n;i++) trsf(k,i,n,f[i],&x,&y);`


## 4. Numeri casuali (rng.h)  [base/]

```
typedef struct { uint64_t s[4]; } rng_t;   void rng_inizializza(rng_t *r, uint64_t seme)
```
| Posto | Cosa inserire |
|---|---|
| `r` | indirizzo del generatore (&r) |
| `seme` | numero qualsiasi: lo stesso seme da' la stessa sequenza |

**Cosa fa:** Prepara il generatore xoshiro256** (il seme e' mescolato con splitmix64).

**Esempio:** `rng_t r; rng_inizializza(&r, 12345);`

```
uint64_t rng_prossimo(rng_t *r)   double rng_uniforme(rng_t *r)
```
| Posto | Cosa inserire |
|---|---|
| `r` | generatore gia' inizializzato |

**Cosa fa:** rng_prossimo: intero a 64 bit casuale. rng_uniforme: numero casuale in [0,1).

**Esempio:** `double u = rng_uniforme(&r);`

```
uint64_t splitmix64(uint64_t *stato)
```
| Posto | Cosa inserire |
|---|---|
| `stato` | indirizzo di un uint64 che viene aggiornato |

**Cosa fa:** Un numero casuale a 64 bit; serve a partire da un solo seme.

```
void rimescola(uint32_t *order, int n, uint64_t se)
```
| Posto | Cosa inserire |
|---|---|
| `order` | array di n interi senza segno da rimescolare |
| `n` | quanti elementi |
| `se` | seme |

**Cosa fa:** Rimescolo di Fisher-Yates dell'ordine (es. dei siti di un reticolo).

**Esempio:** `for(int i=0;i<n;i++) ord[i]=i; rimescola(ord,n,1);`


## 5. Benchmark (benchmark.h)  [base/]

```
double benchmark_matrix(int n)
```
| Posto | Cosa inserire |
|---|---|
| `n` | lato delle matrici (l'originale usava 1200) |

**Cosa fa:** Moltiplica due matrici n x n; stampa e restituisce i secondi.

**Esempio:** `benchmark_matrix(1200);`

```
double benchmark_math(long n)
```
| Posto | Cosa inserire |
|---|---|
| `n` | numero di iterazioni (l'originale usava 10 milioni) |

**Cosa fa:** Ciclo di sin*cos+sqrt; stampa e restituisce i secondi.

**Esempio:** `benchmark_math(10000000);`


## 6. Terminale, piattaforma, tempo (terminale.h, piattaforma.h)  [base/]

```
int ask_int(const char *prompt, int default_val, int min_val, int max_val)
```
| Posto | Cosa inserire |
|---|---|
| `prompt` | testo da mostrare |
| `default_val` | valore preso se premi solo Invio |
| `min_val` | minimo accettato |
| `max_val` | massimo accettato |

**Cosa fa:** Chiede un intero e ripete finche' e' nell'intervallo.

**Esempio:** `int L = ask_int("Lato", 64, 2, 1000);`

```
double ask_double(const char *prompt, double default_val, double min_val, double max_val)
```
| Posto | Cosa inserire |
|---|---|
| `(come ask_int, con numeri double)` |  |

**Cosa fa:** Chiede un numero decimale e ripete finche' e' nell'intervallo.

```
int ask_bool(const char *prompt, int default_val)   char ask_char(const char *prompt, char default_val)
```
| Posto | Cosa inserire |
|---|---|
| `prompt` | testo da mostrare |
| `default_val` | valore preso con Invio (1/0 per ask_bool; un carattere per ask_char) |

**Cosa fa:** Chiedono si/no (restituisce 1 o 0) oppure un carattere.

```
void handle_sigint(int sig)   volatile int running
```
| Posto | Cosa inserire |
|---|---|
| `sig` | numero del segnale (lo passa il sistema) |

**Cosa fa:** Gestore di Ctrl+C: mette running a 0. Di solito non si chiama a mano: usa registra_sigint() e fai while(running){...}.

```
void enable_ansi(void)   void registra_sigint(void)   void trim_newline(char *s)   double ora_secondi(void)   SLEEP_MS(ms)
```
| Posto | Cosa inserire |
|---|---|
| `s` | stringa da cui togliere \n finale (trim_newline) |
| `ms` | millisecondi di pausa (SLEEP_MS) |

**Cosa fa:** enable_ansi: attiva i colori ANSI (serve solo su Windows). registra_sigint: Ctrl+C mette running=0 (senza segnali, come su a-Shell, non fa nulla). ora_secondi: tempo monotonico in secondi (per cronometrare). Macro di piattaforma: MIALIB_OS_WINDOWS / WASI / MACOS / LINUX, MIALIB_HAS_SIGNALS.

**Esempio:** `double t0=ora_secondi(); /* ... */ printf("%f s\n", ora_secondi()-t0);`


## 7. Life 2D su griglia piatta (life.h)  [base/]

> grid e' un array di rows*cols unsigned char (0 = morta, 1 = viva), cella (r,c) = grid[r*cols+c].

```
void init_casuale_esatta(unsigned char *grid, int total, int particles)
```
| Posto | Cosa inserire |
|---|---|
| `grid` | array di total byte (viene riempito) |
| `total` | numero di celle (rows*cols) |
| `particles` | quante celle vive, esattamente |

**Cosa fa:** Posizioni casuali (chiama srand() prima).

**Esempio:** `init_casuale_esatta(g, 64*64, 800);`

```
int count_neighbors(const unsigned char *grid, int rows, int cols, int r, int c, int wrap)
```
| Posto | Cosa inserire |
|---|---|
| `grid` | griglia |
| `rows` | numero di righe |
| `cols` | numero di colonne |
| `r` | riga della cella |
| `c` | colonna della cella |
| `wrap` | 1 = bordi toroidali (si richiude), 0 = bordi chiusi |

**Cosa fa:** Restituisce quanti degli 8 vicini sono vivi.

```
int step(const unsigned char *grid, unsigned char *next, int rows, int cols, int wrap)
```
| Posto | Cosa inserire |
|---|---|
| `grid` | griglia attuale (non modificata) |
| `next` | griglia dove scrive il passo successivo (stessa dimensione) |
| `rows` | righe |
| `cols` | colonne |
| `wrap` | 1 toroidale, 0 chiusa |

**Cosa fa:** Un passo di Life (regola B3/S23). Restituisce il numero di celle vive.

**Esempio:** `n = step(g, g2, 64, 64, 1);   /* poi scambia g e g2 */`


### Cartella `eser2/`

## 8. Numeri (numeri.h)  [eser2/]

```
long long primi(long long c, long long *d)
```
| Posto | Cosa inserire |
|---|---|
| `c` | cerca i primi fino a c compreso |
| `d` | array di long long dove vengono scritti (basta pi(c) elementi; per essere sicuri c elementi) |

**Cosa fa:** Stampa i primi trovati e restituisce quanti sono.

**Esempio:** `long long d[100]; long long n = primi(100, d);   /* n = 25 */`

```
int ccr(long long n)
```
| Posto | Cosa inserire |
|---|---|
| `n` | numero intero (anche negativo) |

**Cosa fa:** Restituisce quante cifre decimali ha n (ricorsiva).

**Esempio:** `ccr(12345) = 5`

```
long long base_a_10(int b, int n, const int *cifre)
```
| Posto | Cosa inserire |
|---|---|
| `b` | base di partenza (es. 2) |
| `n` | quante cifre hai |
| `cifre` | array con le cifre, la piu' significativa per prima |

**Cosa fa:** Converte da base b a base 10 (Horner).

**Esempio:** `int c[]={1,0,1,1}; base_a_10(2,4,c) = 11`

```
int base_da_10(long long s, int l, int *cifre)
```
| Posto | Cosa inserire |
|---|---|
| `s` | numero in base 10 |
| `l` | base di arrivo (>= 2) |
| `cifre` | array di almeno 64 int dove scrive le cifre (la prima e' la piu' significativa) |

**Cosa fa:** Restituisce quante cifre ha scritto.

**Esempio:** `int c[64]; int n = base_da_10(11,2,c);   /* n=4, c = 1 0 1 1 */`

```
long periodo_lcg(long a, long b, long m, long seed)
```
| Posto | Cosa inserire |
|---|---|
| `a` | moltiplicatore |
| `b` | incremento |
| `m` | modulo |
| `seed` | valore iniziale |

**Cosa fa:** Periodo della successione x -> (a*x+b) % m partendo da seed.

**Esempio:** `periodo_lcg(7,7,10,7) = 4`


### Cartella `eser3/`

## 9. Integratori di x'' = f(x,v,t) (integratori.h)  [eser3/]

> Quattro funzioni con la stessa firma: EC (Eulero-Cromer), E (Eulero), VER (Verlet), RK4 (Runge-Kutta 4). Servono due funzioni tue: acc_fn (accelerazione) ed en_fn (energia), vedi oscillatori.h per quelle gia' pronte.

```
typedef double (*acc_fn)(double x, double v, double t);   typedef double (*en_fn)(double x, double v);
```
| Posto | Cosa inserire |
|---|---|
| `x, v, t` | posizione, velocita', tempo in cui calcolare |

**Cosa fa:** acc_fn restituisce l'accelerazione x''; en_fn restituisce l'energia totale (serve solo per la colonna 4 del file).

**Esempio:** `double f(double x,double v,double t){ return -x; }   double en(double x,double v){ return 0.5*v*v+0.5*x*x; }`

```
RK4(t, x, v, dt, T, p, f, en, nome)       oppure       RK4(.x=..., .v=..., .f=..., ...)
```
| Posto | Cosa inserire |
|---|---|
| `t` | tempo iniziale |
| `x` | posizione iniziale |
| `v` | velocita' iniziale |
| `dt` | passo di integrazione (piu' piccolo = piu' preciso) |
| `T` | tempo finale |
| `p` | scrive una riga sul file ogni p passi (1 = tutti) |
| `f` | funzione accelerazione (tipo acc_fn) |
| `en` | funzione energia (tipo en_fn) |
| `nome` | nome del file di uscita, tra virgolette, es. "rk4.txt" |

**Cosa fa:** Integra da t a T e scrive una riga per passo salvato: "t  x  v  (E-E0)/E0" (E0 = energia iniziale; sei decimali). Stessa firma e stesso file per EC, E e VER.

**Esempio:** `RK4(0, 1, 0, 0.01, 6.28, 1, f, en, "rk4.txt");`

**Chiamata con i nomi (valori predefiniti):** se non scrivi esattamente 9 argomenti, scrivi i nomi dei campi, in qualsiasi ordine, e salti quelli che vanno bene predefiniti. Stessa cosa per EC, E e VER. In questo modo `RK4(.x=1, .f=f)` funziona.

| Campo | Se non lo scrivi vale |
|---|---|
| `.t` | 0 |
| `.x` | 0 (di solito va scritto) |
| `.v` | 0 |
| `.dt` | 0.01 (anche se scrivi 0) |
| `.T` | 10 (anche se scrivi 0) |
| `.p` | 1 (anche se scrivi 0) |
| `.f` | obbligatorio (accelerazione) |
| `.en` | energia costante: la colonna 4 del file vale 0 |
| `.nome` | "eulero.txt" (E), "cromer.txt" (EC), "verlet.txt" (VER), "RK4.txt" (RK4): i nomi che legge mialib.eser3.grafici.grafico_confronto_integratori |

**Esempio:** `RK4(.x=1, .v=0, .dt=0.001, .T=6.28, .f=f, .en=en);   /* scrive RK4.txt */`

```
void EC(...)  void E(...)  void VER(...)
```
| Posto | Cosa inserire |
|---|---|
| `(tutti)` | uguali a RK4: t, x, v, dt, T, p, f, en, nome (oppure i nomi dei campi, con i valori predefiniti di RK4) |

**Cosa fa:** EC = Eulero-Cromer (v prima, poi x), E = Eulero semplice (instabile: l'energia cresce), VER = Verlet (energia stabile). Ottime per confrontare i metodi sullo stesso problema.

**Esempio:** `EC(0,1,0,0.01,6.28,1,f,en,"cromer.txt");`


## 10. Oscillatori pronti per gli integratori (oscillatori.h)  [eser3/]

> Parametri in una struttura globale osc, modificabile: osc.g=9.80665, osc.o=3 (omega), osc.m=10, osc.A=0.3 (smorzamento), osc.G=3 (ampiezza forzante), osc.l=3 (frequenza forzante), osc.forz=0 (1 = forzante accesa), osc.mu=1 (Van der Pol).

```
double osc_acc_pendolo(double th, double v, double t)
```
| Posto | Cosa inserire |
|---|---|
| `th` | angolo (rad) |
| `v` | velocita' angolare |
| `t` | tempo (serve alla forzante) |

**Cosa fa:** Accelerazione del pendolo: -omega^2 sin(th) + forzante - A*v. Passala come f a EC/E/VER/RK4.

**Esempio:** `RK4(0,1,0,0.01,30,1, osc_acc_pendolo, osc_en_pendolo, "pend.txt");`

```
double osc_acc_armonico(double y, double v, double t)
```
| Posto | Cosa inserire |
|---|---|
| `y` | posizione |
| `v` | velocita' |
| `t` | tempo |

**Cosa fa:** Oscillatore armonico (smorzato/forzato a scelta): -omega^2 y + forzante - A*v.

**Esempio:** `osc.forz=1; RK4(0,1,0,0.01,30,1, osc_acc_armonico, osc_en_armonico, "arm.txt");`

```
double osc_acc_vdp(double x, double v, double t)
```
| Posto | Cosa inserire |
|---|---|
| `x` | posizione |
| `v` | velocita' |
| `t` | tempo (non usato) |

**Cosa fa:** Oscillatore di Van der Pol: mu(1-x^2)v - x. Ampiezza del ciclo limite circa 2.

**Esempio:** `RK4(0,0.5,0,0.01,50,1, osc_acc_vdp, osc_en_armonico, "vdp.txt");`

```
double osc_en_pendolo(double th, double w)   double osc_en_armonico(double y, double v)
```
| Posto | Cosa inserire |
|---|---|
| `th (o y)` | angolo (o posizione) |
| `w (o v)` | velocita' |

**Cosa fa:** Energia totale (cinetica + potenziale) per la colonna 4 del file. Passale come en agli integratori.

```
double osc_sm(double v)   double osc_F(double t)   double osc_phi(double th)   double osc_ohi(double y)
```
| Posto | Cosa inserire |
|---|---|
| `v / t / th / y` | velocita' / tempo / angolo / posizione |

**Cosa fa:** Pezzi usati dalle funzioni sopra: smorzamento -A*v, forzante, richiamo del pendolo -omega^2 sin(th), richiamo armonico -omega^2 y.


### Cartella `eser4/`

## 11. N corpi gravitazionali (nbody.h)  [eser4/]

> Una struttura ncorpi_t descrive il sistema: ncorpi_t s = { nc, dim, mass, G, dt, T, ogni, dcoll }. Gli stati x e v sono array di nc*dim double: x[i*dim+q] = coordinata q del corpo i.

```
typedef struct { int nc; int dim; const double *mass; double G; double dt; double T; int ogni; double dcoll; } ncorpi_t
```
| Posto | Cosa inserire |
|---|---|
| `nc` | numero di corpi |
| `dim` | dimensioni (2 o 3) |
| `mass` | array di nc masse |
| `G` | costante gravitazionale (6.6743e-11 in unita' SI; 1.0 in unita' ridotte) |
| `dt` | passo di integrazione |
| `T` | tempo finale |
| `ogni` | scrive ogni "ogni" passi |
| `dcoll` | sotto questa distanza stampa "collision!" (0 = mai) |

**Esempio:** `double M[3]={1,1,1}; ncorpi_t s = {3, 2, M, 1.0, 0.001, 5.0, 10, 0};`

```
RK4_n(s, t, x, v)       RK4_n(s, t, x, v, nome)       (macro; la funzione vera e' RK4_n_param con 5 argomenti)
```
| Posto | Cosa inserire |
|---|---|
| `s` | indirizzo (&s) della struttura del sistema |
| `t` | tempo iniziale |
| `x` | posizioni iniziali (nc*dim valori); vengono modificate |
| `v` | velocita' iniziali (nc*dim valori); vengono modificate |
| `nome` | facoltativo: file di uscita (se non lo scrivi: "RK4.txt", i nomi che legge mialib.eser4.grafici.grafico_orbite) |

**Cosa fa:** Integra il sistema fino a s->T. Ogni riga del file: tempo, coordinate, velocita' di UN corpo, (E-E0)/E0; nc righe per istante. Il file si legge in Python con mialib.eser4.grafici.carica_orbite / grafico_orbite.

**Esempio:** `double x[6]={1,0,-.5,.866,-.5,-.866}, v[6]={0,.7,-.606,-.35,.606,-.35}; RK4_n(&s,0,x,v,"RK4.txt");`

```
EC_n(...)  E_n(...)  VER_n(...)
```
| Posto | Cosa inserire |
|---|---|
| `(tutti)` | uguali a RK4_n: s, t, x, v [, nome]; nome predefinito "cromer.txt" (EC_n), "eulero.txt" (E_n), "verlet.txt" (VER_n) |

**Cosa fa:** Eulero-Cromer, Eulero, velocity-Verlet per N corpi.

```
void acc_n(const ncorpi_t *s, double *C, const double *x)
```
| Posto | Cosa inserire |
|---|---|
| `s` | sistema |
| `C` | array di nc*dim double dove scrive le accelerazioni |
| `x` | posizioni |

**Cosa fa:** Accelerazioni gravitazionali (attrattive) su ogni corpo.

```
double en_n(const ncorpi_t *s, double *K, const double *x, const double *v)
```
| Posto | Cosa inserire |
|---|---|
| `s` | sistema |
| `K` | array di nc double che riceve l'energia cinetica di ogni corpo (o NULL se non serve) |
| `x` | posizioni |
| `v` | velocita' |

**Cosa fa:** Restituisce l'energia totale (cinetica + potenziale).

```
double R_n(const ncorpi_t *s, const double *x, int i, int j)   void scrivi_ncorpi(const ncorpi_t *s, FILE *fp, double t, const double *x, const double *v, double dE)
```
| Posto | Cosa inserire |
|---|---|
| `i, j` | indici dei due corpi |
| `fp / t / dE` | file aperto / tempo / variazione relativa di energia da scrivere |

**Cosa fa:** Distanza tra i corpi i e j; scrittura di un istante (nc righe) su file.


### Cartella `eser5/`

## 12. Random walk (casuale.h)  [eser5/]

> Producono i file letti in Python da grafico_random_walk_1D / _2D. Argomenti: nome del file, numero di passi, e (facoltativi) seme ed eventuale "ogni". Nel random walk con lrand48 il passo usa il bit alto di lrand48(): nell'originale lrand48()%2 usava il bit piu' basso e solo seed mod 4 dava camminate diverse.

```
random_walk_lrand48(nome, passi [, seed])       (macro; la funzione vera ha sempre tutti gli argomenti: random_walk_lrand48_param)
```
| Posto | Cosa inserire |
|---|---|
| `nome` | file di uscita |
| `passi` | numero di passi della camminata |
| `seed` | facoltativo (predefinito 0): seme di srand48 |

**Cosa fa:** Una camminata 1D (passo +1 o -1). Scrive per ogni passo "j  x  x^2".

**Esempio:** `random_walk_lrand48("random_walk.txt", 10000, 0);`

```
random_walk_ensemble_lcg(nome, passi [, seed])
```
| Posto | Cosa inserire |
|---|---|
| `nome` | file di uscita |
| `passi` | numero di passi |
| `seed` | facoltativo (predefinito 1): seme del generatore congruenziale (camminatore i parte da seed+i) |

**Cosa fa:** Media su 5000 camminatori (MIALIB_NCAMMINATORI): scrive "t  <x>  <x^2>". Verifica <x^2> = t.

**Esempio:** `random_walk_ensemble_lcg("random_walk.txt", 1000, 1);`

```
random_walk_ensemble_lcg_2D(nome, passi [, seed [, ogni]])
```
| Posto | Cosa inserire |
|---|---|
| `nome` | file di uscita |
| `passi` | numero di passi |
| `seed` | facoltativo (predefinito 1): seme |
| `ogni` | facoltativo (predefinito 1): scrive una riga ogni "ogni" passi (1 = tutti) |

**Cosa fa:** Come sopra in 2D: "t  <x>  <y>  <r^2>". Verifica <r^2> = 2t.

**Esempio:** `random_walk_ensemble_lcg_2D("random_walk2.txt", 1000, 1, 1);`


### Cartella `eser6/`

## 13. Gas reticolare a esclusione (gas.h)  [eser6/]
> Una struttura gas_t descrive il gas e contiene anche gli array: gas_t g = { dim, lato, npart, k, V, F, NULL, NULL, 0 }; gli ultimi tre campi (Q, O, rifiutate) partono vuoti e li gestisce la libreria. V (potenziale) e F (campo di forza) sono puntatori a funzione facoltativi (NULL = nessuno). g.Q = array di L^D int (1 = cella occupata); g.O = array di npart*dim int: O[n*dim+j] = coordinata j della particella n; g.rifiutate = mosse rifiutate finora. Q e O nei tuoi programmi erano sempre gli stessi array e il contatore un solo numero: per questo non sono piu' argomenti delle funzioni.

```
typedef struct gas_s { int dim; int lato; int npart; double k; V; F; int *Q; int *O; long rifiutate; } gas_t
```
| Posto | Cosa inserire |
|---|---|
| `dim` | dimensioni D |
| `lato` | lato L (reticolo periodico) |
| `npart` | numero di particelle N |
| `k` | intensita' del potenziale o del campo |
| `V` | funzione potenziale: V_sella, V_parabolico, V_guscio, oppure NULL |
| `F` | funzione campo di forza: f_rotore, oppure NULL |
| `Q, O, rifiutate` | scrivi sempre NULL, NULL, 0: li riempie genera_oggetti |

**Esempio:** `gas_t g = {2, 100, 300, 0.05, V_guscio, NULL, NULL, NULL, 0};`  (gli ultimi tre valori sono Q, O, rifiutate: sempre NULL, NULL, 0; con -Wextra se ne scrivi meno il compilatore avvisa)

```
void genera_oggetti(gas_t *g)   void gas_libera(gas_t *g)
```
| Posto | Cosa inserire |
|---|---|
| `g` | gas (&g) |

**Cosa fa:** genera_oggetti alloca Q (L^D int) e O (npart*dim int) la prima volta, mette npart particelle in celle diverse a caso (srand48(seme) prima) e azzera g.rifiutate; se lo richiami riusa gli array. gas_libera li libera alla fine.

**Esempio:** `srand48(1); genera_oggetti(&g);  /* ... */  gas_libera(&g);`

```
int passo_gas(gas_t *g)
```
| Posto | Cosa inserire |
|---|---|
| `g` | gas gia' preparato con genera_oggetti |

**Cosa fa:** Sceglie particella, asse e verso a caso; rifiuta se la cella e' occupata. Somma i rifiuti in g.rifiutate e restituisce 1 se questa mossa e' stata rifiutata, 0 se eseguita.

**Esempio:** `for(long t=0;t<T;t++) passo_gas(&g);`

```
int passo_gas_pesato(gas_t *g)
```
| Posto | Cosa inserire |
|---|---|
| `g` | gas preparato |

**Cosa fa:** Come passo_gas, ma la direzione e' scelta con pesi atan(lavoro del campo + V-V')/pi + 1/2: segue V e F. Max 8 dimensioni.

```
int gas_siti(const gas_t *g)   int gas_indice(const gas_t *g, const int *c)
```
| Posto | Cosa inserire |
|---|---|
| `g` | gas |
| `c` | coordinate di una cella (dim valori) |

**Cosa fa:** Numero di celle L^D; indice lineare della cella c.

```
int gas_muovi(const gas_t *g, int n, int i, int s)
```
| Posto | Cosa inserire |
|---|---|
| `g` | gas |
| `n` | particella |
| `i` | asse |
| `s` | +1 o -1 |

**Cosa fa:** Prova la mossa; restituisce 1 se rifiutata (non tocca g.rifiutate: lo fanno passo_gas e passo_gas_pesato).

```
double V_sella(const gas_t *g, const int *c)   double V_parabolico(...)   double V_guscio(...)   void f_rotore(const gas_t *g, const int *c, double *fv)
```
| Posto | Cosa inserire |
|---|---|
| `g` | gas (servono lato e k) |
| `c` | coordinate della cella |
| `fv` | array di dim double che riceve il campo (f_rotore) |

**Cosa fa:** Potenziali di esempio (sella, parabola radiale, guscio) e campo rotore intorno al centro. Da mettere nei campi V ed F di gas_t.

```
void scrivi_posizioni(const gas_t *g, FILE *fp)   void stampa_posizioni(const gas_t *g)   void stampa_statistica_rifiuti(const gas_t *g, long T)
```
| Posto | Cosa inserire |
|---|---|
| `g` | gas |
| `fp` | file aperto in scrittura |
| `T` | passi totali fatti |

**Cosa fa:** scrivi_posizioni: un frame = D righe (una per coordinata) di N valori + riga vuota (letto da mialib.eser6.animazioni.anima_gas). stampa_posizioni: a schermo. stampa_statistica_rifiuti: frazione accettata (da g.rifiutate) contro quella teorica 1-(N-1)/(L^D-1).

### Cartella `eser7/`

## 14. Cluster di percolazione in D dimensioni (cluster.h)  [eser7/]

> retd_t g = { dim, lato, riflettente }: riflettente=0 bordi periodici, 1 bordi chiusi. occ[q]=1 se il sito e' occupato; et[q] = etichetta del cluster (indice piu' piccolo del cluster; i siti vuoti non contano).

```
typedef struct { int dim; int lato; int riflettente; } retd_t   int retd_siti(const retd_t *g)
```
| Posto | Cosa inserire |
|---|---|
| `dim` | dimensioni D |
| `lato` | lato L |
| `riflettente` | 0 periodico, 1 riflettente |

**Cosa fa:** retd_siti restituisce L^D, la lunghezza degli array occ, et, dimc.

```
int retd_vicino(const retd_t *g, int q, int h, int s)
```
| Posto | Cosa inserire |
|---|---|
| `g` | reticolo |
| `q` | indice del sito |
| `h` | asse (0..dim-1) |
| `s` | 0 = indietro, 1 = avanti |

**Cosa fa:** Indice del vicino di q lungo l'asse h, oppure -1 se non esiste (bordo riflettente).

```
void riempi_casuale(const retd_t *g, int *occ, int N)
```
| Posto | Cosa inserire |
|---|---|
| `g` | reticolo |
| `occ` | array di L^D int (azzerato e riempito) |
| `N` | numero di siti da occupare (distinti) |

**Cosa fa:** Occupazione casuale (srand48(seme) prima). Densita' p = N / L^D.

```
int etichetta_minimo(const retd_t *g, const int *occ, int *et)
```
| Posto | Cosa inserire |
|---|---|
| `g` | reticolo |
| `occ` | siti occupati |
| `et` | array di L^D int che riceve le etichette |

**Cosa fa:** Etichetta i cluster propagando il minimo tra i vicini finche' non cambia piu' nulla. Restituisce il numero di iterazioni.

```
void etichetta_puntatori(const retd_t *g, const int *occ, int *et)   int radice_puntatori(int *C, int x)
```
| Posto | Cosa inserire |
|---|---|
| `g, occ, et` | come sopra |
| `C` | array dei puntatori (uno per sito) / x: sito di cui cercare la radice |

**Cosa fa:** Stesse etichette di etichetta_minimo, in un solo passaggio (union con compressione del cammino).

```
void dimensioni_cluster(const retd_t *g, const int *occ, const int *et, int *dimc)
```
| Posto | Cosa inserire |
|---|---|
| `g, occ, et` | come sopra |
| `dimc` | array di L^D int: dimc[etichetta] = numero di siti del cluster (0 per le etichette che non sono radice) |

**Cosa fa:** Dimensione di ogni cluster.

```
int cluster_attraversanti(const retd_t *g, const int *occ, const int *et, int *es)
```
| Posto | Cosa inserire |
|---|---|
| `g, occ, et` | come sopra |
| `es` | array di L^D int che riceve le etichette dei cluster che toccano la faccia 0 e la faccia L-1 di almeno un asse |

**Cosa fa:** Restituisce quanti sono (senza ripetizioni).

```
double S_cluster(const retd_t *g, const int *dimc, const int *es, int nes)
```
| Posto | Cosa inserire |
|---|---|
| `g` | reticolo |
| `dimc` | dimensioni dei cluster |
| `es` | cluster attraversanti (da escludere) |
| `nes` | quanti sono (valore restituito da cluster_attraversanti) |

**Cosa fa:** S = somma s^2 n_s / somma s n_s sui cluster finiti. 0 se non ce ne sono.

**Esempio:** `int nes = cluster_attraversanti(&g,occ,et,es); double S = S_cluster(&g,dimc,es,nes);`


## 15. Percolazione: valori noti e fit (percolazione.h)  [eser7/]

```
double nu_teorico(int dim)   double pc_teorico(int dim)
```
| Posto | Cosa inserire |
|---|---|
| `dim` | dimensioni (1..6) |

**Cosa fa:** nu e soglia pc teorici/numerici (2D: 4/3 e 0.592746).

**Esempio:** `pc_teorico(3) = 0.311608`

```
typedef struct { double pc_inf, err_pc_inf, amp, chi2_red; } fit_fss_t   void fit_lineare_fss(int n, const double *L_vals, const double *y_vals, const double *err_vals, double inv_nu, fit_fss_t *r)
```
| Posto | Cosa inserire |
|---|---|
| `n` | numero di punti |
| `L_vals` | lati L usati |
| `y_vals` | pc(L) misurati |
| `err_vals` | incertezze (NULL = pesi uguali) |
| `inv_nu` | 1/nu da usare (es. 1.0/nu_teorico(2)) |
| `r` | indirizzo (&r) di un fit_fss_t: ci vengono scritti pc_inf (pc estrapolata a L infinito), err_pc_inf (sua incertezza), amp (ampiezza a in pc(L) = pc_inf + a L^(-1/nu)), chi2_red (chi quadro ridotto) |

**Cosa fa:** Fit lineare pesato di pc(L) contro L^(-1/nu).

**Esempio:** `fit_fss_t r; fit_lineare_fss(5, L, pcs, NULL, 1.0/nu_teorico(2), &r);   printf("%f +/- %f\n", r.pc_inf, r.err_pc_inf);`

```
typedef struct { double esponente, err_esponente; } fit_pot_t   void fit_potenza_log(int n, const double *L_vals, const double *Y_vals, fit_pot_t *r)
```
| Posto | Cosa inserire |
|---|---|
| `n` | numero di punti |
| `L_vals` | lati L |
| `Y_vals` | grandezza (solo valori > 0) |
| `r` | indirizzo (&r) di un fit_pot_t: ci vengono scritti esponente (della legge Y = c L^esponente) ed err_esponente (sua incertezza) |

**Cosa fa:** Retta in scala log-log.

## 16. Percolazione 2D: tre algoritmi (con #define MIALIB_PERCOLAZIONE prima dell'include)  [eser7/]

> Non combinare con MIALIB_RETICOLO. Reticolo = array g di L*L uint8_t (1 = occupato).

```
void genera_reticolo(uint8_t *g, uint32_t L, double p, rng_t *r)
```
| Posto | Cosa inserire |
|---|---|
| `g` | array di L*L byte |
| `L` | lato |
| `p` | probabilita' di occupazione |
| `r` | generatore (rng_t gia' inizializzato) |

**Cosa fa:** Riempie g.

```
bool ris_alloca(risultato_t *r, size_t N)   void ris_azzera(risultato_t *r)   void ris_libera(risultato_t *r)   void ris_registra(risultato_t *r, uint32_t s)
```
| Posto | Cosa inserire |
|---|---|
| `r` | risultato (&res) |
| `N` | numero di siti (L*L) |
| `s` | taglia di un cluster da registrare |

**Cosa fa:** risultato_t contiene ns[s] (quanti cluster di taglia s), n_cluster, max_cluster, percola. alloca/azzera/libera gestiscono la memoria; registra aggiunge un cluster.

```
bool ws_alloca(ws_t *w, uint32_t L)   void ws_libera(ws_t *w)
```
| Posto | Cosa inserire |
|---|---|
| `w` | area di lavoro (&w) riusabile |
| `L` | lato |

**Cosa fa:** Alloca/libera i vettori di lavoro degli algoritmi.

```
void alg_burning_bfs(const uint8_t *g, ws_t *w, risultato_t *res)   void alg_4puntatori(...)   void alg_union_find(...)
```
| Posto | Cosa inserire |
|---|---|
| `g` | reticolo |
| `w` | area di lavoro (ws_alloca) |
| `res` | risultato (ris_alloca; viene azzerato e riempito) |

**Cosa fa:** Tre algoritmi diversi con lo stesso risultato: burning/BFS, quattro puntatori, union-find. typedef algoritmo_fn permette di sceglierne uno a runtime.

**Esempio:** `alg_union_find(g,&w,&res); printf("%llu cluster, max %u, percola %d\n", (unsigned long long)res.n_cluster, res.max_cluster, res.percola);`


### Cartella `eser8/`

## 17. Reticolo D-dimensionale (con #define MIALIB_RETICOLO prima dell'include)  [eser8/]

> Definisci prima L (lato), D (dimensioni) e, se serve, p (densita', default 0.10) come nei miei programmi; il reticolo e' int Q[L^D][3].

```
int powint(int a, int b)   void i0(int *a, int l)
```
| Posto | Cosa inserire |
|---|---|
| `a, b` | base ed esponente |
| `a, l` | array da azzerare e sua lunghezza |

**Cosa fa:** Potenza intera; azzeramento di un array.

```
pr(Q, d, c)   pr(Q, d, c, v)      (macro; la funzione vera e' void pr_param(int *Q, int ncol, int d, int *c, int v))
```
| Posto | Cosa inserire |
|---|---|
| `Q` | griglia con un numero qualsiasi di colonne (Q[][1], Q[][3], Q[][D+2]...); il numero di colonne lo ricava pr da sola, non va scritto |
| `d` | dimensioni da stampare (chiama con d = D) |
| `c` | array di D int di lavoro |
| `v` | facoltativo (default -1): -1 = stampa " o " (Q[q][0] diverso da 0) o " . "; v da 0 in su = stampa invece il valore Q[q][v] di ogni cella (v e' l'indice della colonna: con Q[][3] vale 0, 1 o 2; se v e' fuori dalle colonne di Q, pr scrive un errore e non stampa) |

**Cosa fa:** Stampa ricorsiva della griglia D-dimensionale, fedele alla mia versione originale (con #d=, #j= e gli a capo). Il numero di colonne di Q lo ricava la macro da sola (sizeof), quindi la stessa pr va bene per Q[][1] e per Q[][3].

**Esempio:** `int c[D]; pr(Q,D,c);   pr(Q,D,c,0);   pr(Q,D,c,2);`  (o e punti / valori di Q[q][0] / valori di Q[q][2])

```
void init_grid_param(int (*Q)[3], int mode, int param)
```
| Posto | Cosa inserire |
|---|---|
| `Q` | griglia da riempire |
| `mode` | modo come in init_grid |
| `param` | parametro del modo (0 se non serve) |

**Cosa fa:** La funzione vera dietro la macro init_grid; init_grid(Q,mode) la chiama con param = 0.

```
void init_grid(Q, mode)   void init_grid(Q, mode, param)
```
| Posto | Cosa inserire |
|---|---|
| `Q` | griglia int (*Q)[3] da riempire |
| `mode` | 0 random (densita' p), 2 acorn, 3 glider gun di Gosper, 4 cornice, 7 ipercubo pieno centrale, 8 ottaedro cavo (3D) |
| `param` | facoltativo: offset (modo 3) o semilato (modi 4 e 7) |

**Cosa fa:** Configurazioni iniziali per il Life. Le singole init_random, init_acorn, init_glider_gun(Q,offset), init_frame(Q,semilato), init_hypercube(Q,semilato), init_octahedron_still(Q) si possono chiamare anche da sole.

**Esempio:** `init_grid(Q,7,2);`


## 18. Life in D dimensioni (lifed.h, usa retd_t di cluster.h)  [eser8/]

> Reticolo di lato L e D dimensioni: indice q = somma c[i]*L^i. Stato = array di L^D int (0/1). retd_t g = { dim, lato, riflettente }.

```
void life_riempi(const retd_t *g, int *stato, double prob)
```
| Posto | Cosa inserire |
|---|---|
| `g` | reticolo (&g) |
| `stato` | array di L^D int (viene azzerato e riempito) |
| `prob` | frazione di celle vive (es. 0.3): ne mette (int)(prob*L^D), distinte |

**Cosa fa:** Riempimento casuale (srand48(seme) prima).

**Esempio:** `retd_t g = {2, 64, 0}; life_riempi(&g, st, 0.3);`

```
int life_passo(const retd_t *g, int *stato, int *cambi)
```
| Posto | Cosa inserire |
|---|---|
| `g` | reticolo |
| `stato` | stato attuale, aggiornato sul posto |
| `cambi` | array di L^D int che conta quante volte ogni cella ha cambiato stato (o NULL) |

**Cosa fa:** Un passo con vicinato di Moore (3^D - 1 celle), regola: viva se (vicini | stato) == 3 (in 2D = B3/S23). Restituisce quante celle sono cambiate.

```
int life_vive(const retd_t *g, const int *stato)
```
| Posto | Cosa inserire |
|---|---|
| `g` | reticolo |
| `stato` | stato |

**Cosa fa:** Numero di celle vive.

```
int life_evolvi(const retd_t *g, int *stato, int T, int *cambi)
```
| Posto | Cosa inserire |
|---|---|
| `g` | reticolo |
| `stato` | stato iniziale (aggiornato) |
| `T` | numero massimo di passi |
| `cambi` | contatore cambi per cella (o NULL) |

**Cosa fa:** Evolve fino a T passi e si ferma se lo stato torna uguale a una copia salvata (stato fermo o periodico) o se tutto e' morto. Restituisce i passi fatti.

```
void life_scrivi_frame(const retd_t *g, FILE *fp, const int *valori)
```
| Posto | Cosa inserire |
|---|---|
| `g` | reticolo |
| `fp` | file aperto in scrittura (fopen) |
| `valori` | L^D valori da scrivere (di solito lo stato, poi i cambi) |

**Cosa fa:** Scrive un frame: L^(D-1) righe di L valori e una riga vuota. Per l'animazione scrivi prima lo stato e poi i cambi, a ogni passo; si legge con mialib.eser8.animazioni.carica_life / anima_life.

**Esempio:** `life_scrivi_frame(&g,fp,st); life_scrivi_frame(&g,fp,ch);`


## 19. Funzioni interne (non da chiamare di solito)

> rotl64 (rotazione di bit, per rng.h), lista_fondi, uf_trova, uf_unisci (pezzi di alg_4puntatori e alg_union_find), mialib_srand48 / mialib_lrand48 (su Windows sostituiscono srand48/lrand48: le macro srand48 e lrand48 le chiamano da sole; non provato su Windows).


# PARTE P - libreria Python (pacchetto mialib)

> Si usa con  import mialib as m  (tutto) oppure  from mialib.termo import propaga  (una parte). Servono numpy e matplotlib (scipy per fit e fit_cost, opencv per la pixel art). Gli argomenti con "=" sono facoltativi: se non li scrivi vale il valore indicato.


> Le sezioni seguono le sottocartelle del pacchetto, ordinate come i miei programmi (base, eser1 ... eser8, termo, pixel). Non serve scrivere nessuna cartella: import mialib as m e poi m.funzione(...). I vecchi nomi continuano a funzionare (from mialib.termo import propaga, from mialib.grafici import grafico_orbite, ...).

### Sottocartella `base/`

## 20. Terminale (mialib.base.terminale, vecchio nome mialib.terminale)

```
ask_int(prompt, default, min_val, max_val)   ask_float(prompt, default, min_val, max_val)
```
| Posto | Cosa inserire |
|---|---|
| `prompt` | testo da mostrare |
| `default` | valore preso con Invio |
| `min_val` | minimo accettato |
| `max_val` | massimo accettato |

**Cosa fa:** Chiedono un numero e ripetono finche' e' valido (ask_float accetta la virgola).

**Esempio:** `n = m.ask_int("Lato", 64, 2, 1000)`

```
ask_bool(prompt, default)   ask_char(prompt, default)
```
| Posto | Cosa inserire |
|---|---|
| `prompt` | testo |
| `default` | True/False oppure un carattere, preso con Invio |

**Cosa fa:** Domanda si/no o un carattere.


## 21. Life 2D (mialib.base.life, vecchio nome mialib.life)

```
init_grid(rows, cols, particles)
```
| Posto | Cosa inserire |
|---|---|
| `rows` | numero di righe |
| `cols` | numero di colonne |
| `particles` | quante celle vive |

**Cosa fa:** Restituisce una griglia (lista di liste) con celle vive in posizioni casuali.

```
count_neighbors(grid, r, c, rows, cols, wrap)
```
| Posto | Cosa inserire |
|---|---|
| `grid` | griglia |
| `r, c` | riga e colonna della cella |
| `rows, cols` | dimensioni |
| `wrap` | True = bordi toroidali, False = chiusi |

**Cosa fa:** Vicini vivi (8).

```
step(grid, rows, cols, wrap)
```
| Posto | Cosa inserire |
|---|---|
| `grid` | griglia attuale |
| `rows, cols` | dimensioni |
| `wrap` | True toroidale, False chiusa |

**Cosa fa:** Un passo di Life (B3/S23). Restituisce (nuova griglia, numero di vive).

**Esempio:** `g, vive = m.step(g, 50, 50, True)`


## 22. Benchmark (mialib.base.benchmark, vecchio nome mialib.benchmark)

```
benchmark_matrix(n=1200)   benchmark_math(n=10000000)
```
| Posto | Cosa inserire |
|---|---|
| `n` | lato delle matrici / numero di iterazioni |

**Cosa fa:** Come in C: stampano e restituiscono i secondi.

**Esempio:** `m.benchmark_matrix(200)`

### Sottocartella `eser1/`

## 23. Cartelle, lettura dati e grafici di k e dt (mialib.eser1.grafici)

> mostra=True apre la finestra e salva il png; mostra=False salva soltanto (utile senza schermo). Tutte restituiscono la figura (o una lista di figure).

```
grafico_k_dt(metodi=(("eulero","E"),("cromer","C")), lista_k=(1,5,10), lista_dt_str=("10","05","01"), cartella_dati="output_dati", cartella_grafici="output_grafici", mostra=False)
```
| Posto | Cosa inserire |
|---|---|
| `metodi` | coppie (nome, prefisso dei png) |
| `lista_k` | valori di k |
| `lista_dt_str` | valori di dt come testo usato nei nomi dei file ("10" = 0.10) |
| `cartella_dati` | dove stanno <metodo>Dati_<dt>_<kk>.txt |
| `cartella_grafici` | dove salvare i png |
| `mostra` | True apre le finestre |

**Cosa fa:** Per ogni metodo: traiettoria, energia e fasi, con k fisso al variare di dt e con dt fisso al variare di k. Con i valori predefiniti salva 36 grafici e restituisce 36.

```
carica_dati(nome_file, cartella="output_dati")   creazione_cartelle(dati="output_dati", grafici="output_grafici")
```
| Posto | Cosa inserire |
|---|---|
| `nome_file` | file a 4 colonne (t, x, v, E) |
| `cartella` | cartella in cui sta |
| `dati, grafici` | cartelle da creare se mancano |

**Cosa fa:** carica_dati restituisce 4 liste (t, x, v, E) ignorando righe vuote e commenti. creazione_cartelle le crea.

### Sottocartella `eser3/`

## 24. Confronto tra integratori (mialib.eser3.grafici)

> mostra=True apre la finestra e salva il png; mostra=False salva soltanto (utile senza schermo). Tutte restituiscono la figura (o una lista di figure).

```
grafico_confronto_integratori(file=("eulero.txt","cromer.txt","verlet.txt","RK4.txt"), titolo="Oscillatore", mostra=True)
```
| Posto | Cosa inserire |
|---|---|
| `file` | file a 4 colonne (t, x, v, dE) scritti da EC/E/VER/RK4 (integratori.h), uno per metodo |
| `titolo` | testo davanti ai titoli |
| `mostra` | True apre la finestra |

**Cosa fa:** Tre figure che confrontano i metodi: posizione, spazio delle fasi, energia. Etichetta = nome del file. Salva confronto_x.png, confronto_fase.png, confronto_E.png.

```
grafico_confronto_2x3(sistemi=(("pendolo","ps"),("oscillatore","oa")), metodi=("verlet","cromer","RK4"), mostra=True)
```
| Posto | Cosa inserire |
|---|---|
| `sistemi` | coppie (nome nel titolo, suffisso del file): legge <metodo>_<suffisso>.txt |
| `metodi` | quali metodi disegnare |
| `mostra` | True apre la finestra |

**Cosa fa:** Una figura con una riga per sistema e tre colonne: angolo(t), fase, energia. Salva confronto_completo.png.

### Sottocartella `eser4/`

## 25. Orbite (mialib.eser4.grafici)

> mostra=True apre la finestra e salva il png; mostra=False salva soltanto (utile senza schermo). Tutte restituiscono la figura (o una lista di figure).

```
carica_orbite(nome, nc)
```
| Posto | Cosa inserire |
|---|---|
| `nome` | file con nome completo (es. "RK4.txt") scritto da EC_n/E_n/VER_n/RK4_n |
| `nc` | numero di corpi |

**Cosa fa:** Restituisce (t, x, v, dE): x e v hanno forma (nc, istanti, dim).

```
grafico_orbite(nome, nc=3, mostra=True)
```
| Posto | Cosa inserire |
|---|---|
| `nome` | nome del file SENZA .txt (es. "RK4", "verlet", "cromer", "eulero") |
| `nc` | numero di corpi |
| `mostra` | True apre la finestra |

**Cosa fa:** Traiettorie nel piano (x,y); "." = inizio, "x" = fine. Salva Orbite_<nome>.png.

**Esempio:** `m.grafico_orbite("RK4", 3)`

### Sottocartella `eser5/`

## 26. Random walk (mialib.eser5.grafici)

> mostra=True apre la finestra e salva il png; mostra=False salva soltanto (utile senza schermo). Tutte restituiscono la figura (o una lista di figure).

```
grafico_random_walk_1D(file="random_walk.txt", mostra=True)
```
| Posto | Cosa inserire |
|---|---|
| `file` | file a 3 colonne (t, x, x^2) di random_walk_lrand48 / random_walk_ensemble_lcg |
| `mostra` | True apre la finestra |

**Cosa fa:** Due figure: x(t) e x^2(t) in scala log. Salva randomx.png e randomx2.png.

**Esempio:** `m.grafico_random_walk_1D()`

```
grafico_random_walk_2D(file="random_walk2.txt", mostra=True)
```
| Posto | Cosa inserire |
|---|---|
| `file` | file a 4 colonne (t, x, y, r^2) di random_walk_ensemble_lcg_2D |
| `mostra` | True apre la finestra |

**Cosa fa:** Tre figure: <x>, <y> con sqrt(t); <r^2> in log-log; <r^2> lineare. Salva randomxy.png, randomx2l2.png, randomx22.png.

### Sottocartella `eser6/`

## 27. Animazione del gas reticolare (mialib.eser6.animazioni)

```
carica_gasret(file="gasret.txt", D=2)   anima_gas(file="gasret.txt", L=100, mostra=True)
```
| Posto | Cosa inserire |
|---|---|
| `file` | file di scrivi_posizioni (gas.h) |
| `D` | dimensioni del gas (righe per frame) |
| `L` | lato del reticolo (decide i limiti degli assi) |
| `mostra` | True anima in una finestra |

**Cosa fa:** carica_gasret restituisce un array (frame, D, N). anima_gas disegna un quadratino colorato per particella (solo 2D), stampa i frame al secondo e restituisce i frame.

**Esempio:** `m.anima_gas("gasret.txt", L=100)`

### Sottocartella `eser7/`

## 28. Percolazione: analisi (mialib.eser7.percolazione, vecchio nome mialib.percolazione)

```
nelder_mead(func, x0, steps, max_iter=350, tol=1e-9)
```
| Posto | Cosa inserire |
|---|---|
| `func` | funzione da minimizzare: riceve un array |
| `x0` | punto di partenza |
| `steps` | passi iniziali del simplesso (uno per variabile) |
| `max_iter` | iterazioni massime |
| `tol` | tolleranza di arresto |

**Cosa fa:** Minimizzazione di Nelder-Mead scritta a mano. Restituisce (punto, valore).

```
dispersione_collapse_S(params, curve_list, prior=None)
```
| Posto | Cosa inserire |
|---|---|
| `params` | (pc, nu, gamma/nu) da provare |
| `curve_list` | lista di tuple (L, p, S, P_inf, R), ognuna ordinata per p |
| `prior` | (pc, nu, gamma/nu) di riferimento per un piccolo vincolo, o None |

**Cosa fa:** Dispersione delle curve S(p,L) riscalate: piu' e' piccola, meglio collassano. Si minimizza con nelder_mead.

```
dispersione_collapse_P(bnu_c, pc_c, nu_c, curve_list, bnu_prior=None)
```
| Posto | Cosa inserire |
|---|---|
| `bnu_c` | beta/nu da provare (e' l'unico parametro ottimizzato) |
| `pc_c` | pc fissata |
| `nu_c` | nu fissato |
| `curve_list` | come sopra |
| `bnu_prior` | beta/nu di riferimento, o None |

**Cosa fa:** Come sopra per P_inf(p,L). Tabelle: init_by_dim (esponenti di partenza per D=2..5) e teoria_db (pc, nu, gamma, beta, df, tau).


## 29. S(p) e stima di pc (mialib.eser7.grafici)

> mostra=True apre la finestra e salva il png; mostra=False salva soltanto (utile senza schermo). Tutte restituiscono la figura (o una lista di figure).

```
grafico_S_pc(file="pc.txt", mostra=True)
```
| Posto | Cosa inserire |
|---|---|
| `file` | file a 2 colonne (p, S) |
| `mostra` | True apre la finestra |

**Cosa fa:** Disegna S(p), stima pc dal massimo e lo stampa. Restituisce (pc, S_max). Salva S(p).png.


## 30. Cluster di percolazione (mialib.eser7.animazioni)

```
carica_cluster(file="cluster.txt")
```
| Posto | Cosa inserire |
|---|---|
| `file` | file con un frame ogni L righe di etichette (0 = vuoto); riga facoltativa "# p Pperc chi" |

**Cosa fa:** Restituisce (frame, (p, Pperc, chi)); la terna e' (None, None, None) se manca.

```
cluster_percolanti(conf)   colora_cluster(conf, colori=None)   riepilogo_cluster(conf, nome="cluster")
```
| Posto | Cosa inserire |
|---|---|
| `conf` | un frame (matrice L x L di etichette) |
| `colori` | tabella di colori (None = casuale con seme 1) |
| `nome` | testo per il riepilogo |

**Cosa fa:** cluster_percolanti: etichette che toccano due bordi opposti. colora_cluster: immagine RGB (bianco vuoti, colori i cluster, rosso i percolanti, nero etichetta -1). riepilogo_cluster: stampa e restituisce (numero cluster, taglie, percolanti).

```
anima_cluster(file="cluster.txt", pausa=0.1, mostra=True)
```
| Posto | Cosa inserire |
|---|---|
| `file` | file di cluster |
| `pausa` | secondi tra un frame e il successivo |
| `mostra` | True anima in una finestra |

**Cosa fa:** Mostra i cluster frame per frame (etichette e griglia se L <= 20), stampa il riepilogo dell'ultimo frame e salva configurazioni.png.

### Sottocartella `eser8/`

## 31. Game of Life 2D/3D: animazioni e GIF (mialib.eser8.animazioni)

```
carica_life(file="life.txt", D=2)
```
| Posto | Cosa inserire |
|---|---|
| `file` | file scritto con life_scrivi_frame (stato e cambi alternati) |
| `D` | dimensioni (2 o 3) |

**Cosa fa:** Restituisce (stati, cambi): array (frame, L, ..., L).

```
render_life(st, ch, prev)   anima_life(file="life.txt", pausa=0.001, mostra=True)
```
| Posto | Cosa inserire |
|---|---|
| `st` | stato del frame (L,L) |
| `ch` | cambi cumulativi |
| `prev` | stato del frame precedente |
| `file` | file life.txt 2D |
| `pausa` | secondi tra frame |
| `mostra` | True anima in una finestra |

**Cosa fa:** render_life colora un frame (cambi in inferno, vive ciano, nate bianche). anima_life anima e salva life_stop.png. Restituisce i frame.

```
render_life_3d(ax, st, ch, prev)   anima_life_3d(file="life.txt", pausa=0.05, mostra=True)
```
| Posto | Cosa inserire |
|---|---|
| `ax` | assi 3D (fig.add_subplot(projection="3d")) |
| `st, ch, prev` | cubi (L,L,L) |
| `file, pausa, mostra` | come anima_life |

**Cosa fa:** Versione 3D con voxel; anima_life_3d salva life_stop_3d.png.

```
leggi_life_bin(file="life.bin")
```
| Posto | Cosa inserire |
|---|---|
| `file` | file binario: intestazione di 3 int32 (L, D, w), poi i frame (w=0 bit impacchettati, w=1 int32) |

**Cosa fa:** Restituisce (frame, L, D, w).

```
life_gif(file="life.bin", gif="life.gif", step=1, scale=2, delay=20)
```
| Posto | Cosa inserire |
|---|---|
| `file` | life.bin |
| `gif` | nome della GIF da creare |
| `step` | 1 = tutti i frame, 2 = uno ogni due, ... |
| `scale` | ingrandimento dei pixel |
| `delay` | millisecondi per frame |

**Cosa fa:** Crea una GIF animata (palette inferno; se D > 2 la fetta centrale) e salva life_stop.png. Richiede Pillow. Restituisce i frame.

**Esempio:** `m.life_gif()`


### Sottocartella `termo/`

## 32. Risultati con incertezza e fit (mialib.termo.errori, vecchio nome mialib.errori)

> Richiede il file my_lib_santanastasio.py (la libreria del corso) nella cartella dei programmi o indicato da MIALIB_SANTANASTASIO_PATH.

```
cifre(sigma)
```
| Posto | Cosa inserire |
|---|---|
| `sigma` | incertezza (numero > 0) |

**Cosa fa:** Numero di decimali per scrivere sigma con 1 cifra significativa (2 se la prima cifra e' 1).

**Esempio:** `cifre(0.0123) = 3`

```
stampa(name, mean, sigma, unit="")
```
| Posto | Cosa inserire |
|---|---|
| `name` | nome della grandezza (testo) |
| `mean` | valore misurato |
| `sigma` | incertezza |
| `unit` | unita' di misura (testo, facoltativa) |

**Cosa fa:** Stampa "name = (valore +/- sigma) unita' [percentuale]" con le cifre giuste; segnala "compatibile con zero".

**Esempio:** `m.stampa("m", 1.99, 0.09, "u")`

```
cifre_dec(sigma, cifre=2)   stampa_cifre(nome, val, sig, unita, cifre=2)
```
| Posto | Cosa inserire |
|---|---|
| `sigma / sig` | incertezza |
| `cifre` | cifre significative da mostrare |
| `nome, val, unita` | nome, valore e unita' da stampare |

**Cosa fa:** Come cifre e stampa, versione PP5 (2 cifre significative).

```
fit(x, y, sx, sy, titolo, xl, yl, nome)
```
| Posto | Cosa inserire |
|---|---|
| `x` | array dei valori x |
| `y` | array dei valori y |
| `sx` | incertezze su x (array) |
| `sy` | incertezze su y (array) |
| `titolo` | titolo del grafico |
| `xl` | etichetta asse x |
| `yl` | etichetta asse y |
| `nome` | nome base dei file salvati (nome.png e nome_res.png) |

**Cosa fa:** Fit lineare pesato con test del chi quadro, grafico e residui normalizzati. Restituisce (m, sm, q, sq).

**Esempio:** `m_, sm, q, sq = m.fit(x,y,sx,sy,"Dati","x [u]","y [u]","fit1")`

```
fit_cost(x, y, sx, sy, titolo, xl, yl, nome, gt=None)
```
| Posto | Cosa inserire |
|---|---|
| `x, y, sx, sy, titolo, xl, yl, nome` | come fit |
| `gt` | valore atteso da disegnare come riga (None = nessuna riga) |

**Cosa fa:** Fit costante pesato (es. gamma tra piu' misure) con chi quadro e fascia a 1 sigma.

**Esempio:** `m.fit_cost(x,y,sx,sy,"gamma","prova","gamma","gam", gt=1.40)`

```
grafico_residui(x, res, titolo, xl, nome)
```
| Posto | Cosa inserire |
|---|---|
| `x` | valori x |
| `res` | residui gia' divisi per l'incertezza |
| `titolo, xl` | titolo e etichetta asse x |
| `nome` | salva nome_res.png |

**Cosa fa:** Grafico dei residui normalizzati con righe a 0, +-1, +-2, +-3.


## 33. Dati e termodinamica (mialib.termo.termo, vecchio nome mialib.termo)

```
leggi(nome)   leggi4(file)
```
| Posto | Cosa inserire |
|---|---|
| `nome / file` | percorso del file di Datastudio/Capstone (tab, virgola decimale, righe di intestazione ignorate) |

**Cosa fa:** leggi: due colonne -> (t, v). leggi4: quattro colonne -> matrice (t, P_rel, x, T).

**Esempio:** `t, v = m.leggi("dati.txt")`

```
carica_config(path="pp5_config.json")
```
| Posto | Cosa inserire |
|---|---|
| `path` | file JSON |

**Cosa fa:** Restituisce il contenuto del file come dizionario.

```
finestre_auto(t, p)
```
| Posto | Cosa inserire |
|---|---|
| `t` | array dei tempi |
| `p` | array delle pressioni |

**Cosa fa:** Trova i due salti di pressione e restituisce un dizionario di 4 finestre temporali A, B, C, D (tuple (inizio, fine)).

```
plateau(t, y, w, sigma_ris)
```
| Posto | Cosa inserire |
|---|---|
| `t` | tempi |
| `y` | valori |
| `w` | finestra (inizio, fine) in cui mediare |
| `sigma_ris` | risoluzione dello strumento |

**Cosa fa:** Restituisce (media, incertezza) di y nella finestra (deviazione standard e risoluzione in quadratura).

```
modello(v)
```
| Posto | Cosa inserire |
|---|---|
| `v` | dizionario con m, xA, xC, pA, Patm, Vcil, d, x0, TF, TC |

**Cosa fa:** Grandezze del ciclo: h, L, n, Q, eta, etaC (rendimento e rendimento di Carnot).

```
propaga(val, sig, modello=modello, chiave="eta")
```
| Posto | Cosa inserire |
|---|---|
| `val` | dizionario dei valori dei parametri |
| `sig` | dizionario delle incertezze (stesse chiavi) |
| `modello` | funzione che trasforma val nelle grandezze derivate (default: modello qui sopra) |
| `chiave` | grandezza di cui vuoi il contributo di ogni parametro alla varianza |

**Cosa fa:** Propagazione numerica delle incertezze. Restituisce (valori, sigma, frazione di varianza per parametro).

**Esempio:** `base, err, contr = m.propaga(val, sig)`

```
area_laccio(P, V)
```
| Posto | Cosa inserire |
|---|---|
| `P` | array delle pressioni lungo il ciclo |
| `V` | array dei volumi (stessa lunghezza) |

**Cosa fa:** Area del ciclo chiuso P-V (formula del laccio).

```
serie_sintetica(m=0.0753, seed=0, d=0.0325, h_max=0.0166, TF=22.0, TC=70.0, dt=0.1)
```
| Posto | Cosa inserire |
|---|---|
| `m` | massa (kg) |
| `seed` | seme del rumore |
| `d` | diametro (m) |
| `h_max` | sollevamento massimo (m) |
| `TF, TC` | temperature fredda e calda (C) |
| `dt` | passo di campionamento (s) |

**Cosa fa:** Dati simulati di un ciclo: colonne t, P_rel, x, T.

```
scrivi_se_assente(path, contenuto, modo="w")   prossimo_nome(root, descrizione, ext="txt")
```
| Posto | Cosa inserire |
|---|---|
| `path` | file da creare |
| `contenuto` | testo, oppure funzione che riceve il file aperto |
| `root` | cartella del progetto (deve avere la sottocartella dati/) |
| `descrizione` | testo che entra nel nome |
| `ext` | estensione |

**Cosa fa:** scrivi_se_assente non sovrascrive mai. prossimo_nome restituisce un nome tipo 03_1430_ciclo_m70g.txt. Costanti: R = 8.314462, G = 9.80665, CP_FACTOR = 3.5.


### Sottocartella `pixel/`

## 34. Pixel art (mialib.pixel.pixel, serve opencv; immagini = array numpy RGB)

```
quantize_colors(image, k=12)
```
| Posto | Cosa inserire |
|---|---|
| `image` | immagine (altezza, larghezza, 3) |
| `k` | numero di colori |

**Cosa fa:** Riduce l'immagine a k colori (k-means).

```
resize_to_grid(image, cols=None, rows=None)
```
| Posto | Cosa inserire |
|---|---|
| `image` | immagine |
| `cols` | pixel per riga desiderati |
| `rows` | pixel per colonna desiderati (con uno solo dei due l'altro segue le proporzioni) |

**Cosa fa:** Ridimensiona.

```
find_pixel_size(image, tolerance=15)
```
| Posto | Cosa inserire |
|---|---|
| `image` | immagine di pixel art |
| `tolerance` | differenza di colore (0-255) oltre la quale due colonne o righe vicine sono considerate diverse |

**Cosa fa:** Stima la dimensione di un "pixel" di una pixel art gia' ingrandita.

```
insert_grid(image, pixel_size, grid_color=(25,25,25), thickness=2)
```
| Posto | Cosa inserire |
|---|---|
| `image` | immagine |
| `pixel_size` | lato del pixel |
| `grid_color` | colore della griglia |
| `thickness` | spessore delle righe |

**Cosa fa:** Disegna la griglia tra i pixel.

```
scale_pixel_art(image, min_size_pixels)
```
| Posto | Cosa inserire |
|---|---|
| `image` | immagine |
| `min_size_pixels` | dimensione minima desiderata |

**Cosa fa:** Ingrandisce con numeri interi. Restituisce (immagine, fattore).

```
create_color_palette(image, square_size_inches=3, ppi=100, grid_color=(25,25,25), outline_thickness=2, max_colors_per_row=4, row_space_inches=0.5)
```
| Posto | Cosa inserire |
|---|---|
| `image` | immagine |
| `square_size_inches` | lato dei quadrati di colore |
| `ppi` | pixel per pollice |
| `grid_color` | colore da non includere |
| `outline_thickness` | spessore del contorno |
| `max_colors_per_row` | colori per riga |
| `row_space_inches` | spazio tra le righe |

**Cosa fa:** Immagine con un quadrato per ogni colore.

```
chiedi_impostazioni()   mostra_risultati(grid_image, color_palette_image)   main_pixel()
```
| Posto | Cosa inserire |
|---|---|
| `grid_image, color_palette_image` | immagini da mostrare |

**Cosa fa:** Parte interattiva (domande da terminale, finestre): main_pixel le usa tutte. Non provate.


## 35. Numeri e reti (mialib.pixel.numerica, vecchio nome mialib.numerica)

```
project_3d_to_2d(xyz, elev, azim)
```
| Posto | Cosa inserire |
|---|---|
| `xyz` | array (N,3) di punti |
| `elev` | elevazione in gradi |
| `azim` | azimut in gradi |

**Cosa fa:** Ruota e restituisce (x, z) da disegnare.

```
gelu(x)   d_gelu(z)   sigmoid(x)   layer_norm(x, eps=1e-5)
```
| Posto | Cosa inserire |
|---|---|
| `x, z` | array numpy |
| `eps` | piccolo numero contro la divisione per zero |

**Cosa fa:** Attivazione GELU, sua derivata, sigmoide, normalizzazione sull'ultimo asse.

```
soft_ramp(val, centro, pendenza)
```
| Posto | Cosa inserire |
|---|---|
| `val` | valore |
| `centro` | punto in cui vale 0.5 |
| `pendenza` | ripidita' della transizione |

**Cosa fa:** Soglia morbida (sigmoide) al posto di if/else.

```
soglia_otsu(mappa)   barra(pct, w=18)
```
| Posto | Cosa inserire |
|---|---|
| `mappa` | array float 2D |
| `pct` | percentuale 0-1 / w: larghezza della barra |

**Cosa fa:** Soglia di Otsu; barra testuale di avanzamento.


# PARTE N - funzioni aggiunte nella versione 0.4.0

## 36. Percolazione incrementale (eser7/incrementale.h)

```
perc_t percolazione_incrementale(int D, int L[, int semi[, int k[, const char *file]]])
```
| Posto | Cosa inserire |
|---|---|
| `D` | dimensioni del reticolo |
| `L` | lato |
| `semi` | quante ripetizioni (100) |
| `k` | bordo: 0 periodico, 1 chiuso (1) |
| `file` | dove scrivere le colonne p, S, P_inf, R ("pc.txt") |

**Cosa fa:** occupa i siti uno alla volta e restituisce `S_maxm`, `Sm_max`, `pc_sem`, `pc_m`, `ok`.

**Esempio:** `perc_t r = percolazione_incrementale(2, 64);`

```
int distribuzione_ns(int D, int L, double p)
```
**Cosa inserire:** dimensioni, lato, probabilità di occupazione. **Cosa fa:** scrive `ns_pc.txt` (s, n_s, errore; classi logaritmiche).

```
int benchmark_percolazione(double p, int Lmax)      /* con #define MIALIB_PERCOLAZIONE */
```
**Cosa inserire:** p e lato massimo. **Cosa fa:** misura i tre algoritmi per L = 16, 32, ... e restituisce 1 se danno lo stesso risultato.

## 37. Finite-size scaling (Python, eser7)

```
analisi_fss(file="pc_fit.txt", D=2, nu=None, mostra=True)
```
| Posto | Cosa inserire |
|---|---|
| `file` | una riga per L: `L pc_sem err_pc [pc_m S_maxm Sm_max P_inf M_inf]` (lo componi tu) |
| `D` | dimensioni |
| `nu` | esponente nu; `None` = valore teorico |

**Cosa fa:** stima pc infinito, gamma/nu, beta/nu e df, con gli errori.

```
fit_tau(file="ns_pc.txt", smin=5.0, smax=500.0, mostra=True)   -> (tau, errore)
bootstrap_collapse(curve, pc, nu, gnu, n=200, seme=42)
```
**Cosa inserire:** `fit_tau`: il file di n_s e l'intervallo di s. `bootstrap_collapse`: le curve, pc, nu, gamma/nu, numero di ricampionamenti. **Cosa fanno:** esponente di Fisher; incertezza del data collapse.

## 38. Laboratorio (Python, termo)

| Funzione | Cosa inserire | Cosa fa |
|---|---|---|
| `combina(val, sig)` | valori e incertezze | media pesata: `(media, errore, chi2, ndof, p)` |
| `monte_carlo(f, val, sig, N=100000, seme=12345)` | funzione, valori, incertezze (liste o dizionari) | `(media, deviazione)` di f |
| `fmt(val, sig, cifre=2)` | valore e incertezza | testo "v ± s" |
| `passo_quantizzazione(dati)` | le letture | `(passo, passo/√12)` |
| `fit_asintoto(t, y, frazioni=(0.5,0.75,1.0))` | tempi e valori | `(y_inf, errore statistico, errore sistematico)` |
| `righe_latex(col1, col2, ..., cifre=2)` | una colonna per argomento | righe di una tabella LaTeX |

**Esempio:** `combina([3.1, 3.2], [0.1, 0.1])`

## 39. Life (eser8)

| Funzione | Cosa inserire | Cosa fa |
|---|---|---|
| `init_grid(Q, mode[, param])` | griglia, numero del modo (0-17) | configurazione iniziale (ora ci sono tutti i modi) |
| `life_bit_set(g, riga, x)`, `life_bit_get(g, riga, x)` | riga (= y + z·L + ...) e colonna x | scrive / legge una cella |
| `life_bit_passo(g, nuova, D, L[, periodico[, n1,n2,s1,s2]])` | griglia attuale e nuova, D ≤ 5, L ≤ 64 | un passo; restituisce le celle vive |
| `life_bit_hash(g, D, L)` | griglia | impronta che non cambia con le traslazioni |
| `life_bit_rumore(g, righe, L, prob, rng)` | `righe = life_bit_righe(D,L)` | cambia celle a caso |
| `life_rumore(g, stato, prob)` | `retd_t`, stato | lo stesso per `lifed.h` |
| `xorshift64star(&stato)` | stato `uint64_t` diverso da 0 | numero casuale a 64 bit |

## 40. Testo

```
char *genera_testo(const char *file, const char *inizio[, int n[, int ordine]])      /* C; poi free */
genera_testo(sorgente, inizio="", n=None, ordine=None, seme=None)                    # Python
```
| Posto | Cosa inserire |
|---|---|
| `file` / `sorgente` | file da cui imparare (in Python anche il testo stesso) |
| `inizio` | testo di partenza |
| `n` | caratteri da generare (400; 1800 per LaTeX) |
| `ordine` | lunghezza massima del contesto (10) |

**Cosa fa:** continua il testo con una catena di Markov sui caratteri. In C per la casualità chiamare `srand`.

**Esempio:** `char *t = genera_testo("dati.txt", "Nel mezzo ");`

| Funzione | Cosa inserire | Cosa fa |
|---|---|---|
| `addestra_testo(file, ordine)`, `genera_da_modello(m, inizio, n)`, `libera_testo(m)` (C) | come sopra | per generare più volte dallo stesso file |
| `segnaposto_numeri_latex(testo)` | testo LaTeX | sostituisce i numeri con `\ph{...}` |
| `genera_latex(sorgente, inizio, max_tokens=360, temperatura=0.65, ordine=4, seme=None)` | file `.tex` e inizio | continua in LaTeX |
| `genera_relazione(sorgente, sezioni, file="nuova_relazione.tex", frontespizio="", temperatura=0.65, seme=None)` | `sezioni` = lista di `(titolo, incipit[, max_tokens])` | scrive un documento nuovo |
| `RNNCaratteri(sorgente="dati.txt", hidden_size=128, seq_length=32, learning_rate=0.1, seme=42)` | testo di addestramento | rete; poi `.addestra(n_steps=4000, stampa=800)` e `.generate(prompt, length=250, temperature=0.8)` |

## 41. Immagini (Python)

`img` = nome del file, immagine PIL o array numpy.

| Funzione | Cosa fa |
|---|---|
| `misura_immagine(img, lato=512)` | tutte le misure in un dizionario |
| `entropia(img)` | entropia dei grigi (0-8 bit) |
| `nitidezza(img)` | varianza del laplaciano × 10000 |
| `densita_bordi(img, soglia=0.09)` | % di pixel di bordo |
| `istogrammi_rgb(img)` | array 3 × 256 |
| `saturazione(img)`, `grigio(img)` | mappe per pixel |
| `colori_dominanti(img, n=12)` | colori principali con percentuale |
| `classifica_colori_percettivi(img)` | frazione per ognuno dei 12 `NOMI_COLORI` |
| `estrai_hog(img)` | 576 numeri di forma e quote delle direzioni |
| `estrai_hsv_spaziale(img)` | 256 numeri di colore su griglia 4×4 |

**Esempio:** `m.misura_immagine("foto.jpg")["nitidezza"]`

## 42. Piccole funzioni (C) e cluster

```
double fourier_picco(const double *f, int n[, double a[, double b[, double dk]]])
```
**Cosa inserire:** n campioni; intervallo di k (0, n/2) e passo (0.001). **Cosa fa:** restituisce il k con il modulo più grande.

```
int crea_cartella(const char *cartella)
```
**Cosa inserire:** il nome. **Cosa fa:** la crea; 1 se ora esiste, 0 se non si può.

```
OPERAZIONE_VETTORIALE(out, ai, bi, operazione[, n])
```
**Cosa inserire:** risultato, due vettori, espressione in `a` e `b` (indice `i`), `n` solo con i puntatori. **Esempio:** `OPERAZIONE_VETTORIALE(r, x, v, a + b * k);`

```
void distanze_n(const ncorpi_t *s, double *r, const double *x)
int  collisioni_n(const ncorpi_t *s, double *h, double t, const double *r)
```
**Cosa inserire:** parametri, `r` e `h` di `nc*(nc-1)/2` elementi (`h` azzerato), tempo, posizioni. **Cosa fanno:** distanze di tutte le coppie; stampa `r_min` quando una coppia esce da `dcoll`. Il campo `s.raggio` limita l'attrazione alle coppie più vicine (0 = tutte).

```
anima_cluster(file="cluster.txt", pausa=0.1, mostra=True, salva="configurazioni.png")   # Python
```
**Cosa inserire:** un file o una lista di file. **Cosa fa:** li anima affiancati e salva l'ultima figura.

