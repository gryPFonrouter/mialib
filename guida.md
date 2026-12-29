# Guida a `mialib` (C e Python)

Le due librerie raccolgono le mie funzioni principali dai 116 programmi del progetto "Librerie".
Nomi, stile e commenti sono quelli originali. Le copie ripetute sono fuse in una.
Ogni libreria è divisa in cartelle come i miei programmi (sezione 1); un file "ombrello" le riunisce tutte.
Dove ho dovuto generalizzare c'è la dicitura **GENERALIZZATA** (vedi sezione 5).

I nomi dei file di origine sono abbinamenti **non verificati** (i documenti non riportano il nome del file).

## Installazione

**Python** (3.10 o più recente; sotto-libreria `errori` richiede anche il tuo `my_lib_santanastasio.py`, vedi sotto):

```bash
pip install mialib-grypfonrouter            # base: numpy + matplotlib
pip install "mialib-grypfonrouter[all]"     # con scipy e opencv (può non installarsi, vedi tabella)
pip install "mialib-grypfonrouter[all-headless]"  # con scipy e opencv senza finestre (server, Linux senza schermo, Docker)
```

Poi `import mialib as m`. Con `[all-headless]` (o `[pixel-headless]`) la pixel art funziona senza schermo: `mostra_risultati` usa matplotlib al posto delle finestre OpenCV. Non installare insieme `opencv-python` e `opencv-python-headless`.
Se `errori` manca di `my_lib_santanastasio.py` (non è su PyPI), `import mialib` funziona lo stesso e dà solo un avviso.
Il file del corso viene cercato in ordine: normale `import` (cartella corrente o `PYTHONPATH`) → variabile `MIALIB_SANTANASTASIO_PATH` (file `.py` o cartella) → `~/.config/mialib/` → `~/.local/share/mialib/` → `~/Documents/`.

**C** (solo header): scarica la cartella `include/mialib/` e compila con `-I`:

```bash
git clone https://github.com/gryPFonrouter/mialib.git mialib
cc -std=c11 -I mialib/include prog.c -o prog -lm      # senza installare nulla
```

Poi nel programma `#include <mialib/mialib.h>`. Per installarli: `sudo make install` (in `/usr/local`) oppure senza sudo `make install PREFIX="$HOME/.local"` (poi `-I$HOME/.local/include`).

### Piattaforme

| Sistema | Python | C | Stato |
|---|---|---|---|
| **Linux** | `pip` (se dice *externally-managed*: `python3 -m venv ~/v && ~/v/bin/pip install …`) | gcc/clang, `-lm` | C **provato** (gcc, clang, `-std=c99/c11/gnu99`, `-Wpedantic`, ASan/UBSan); Python **provato** |
| **macOS** | `pip3 install …` | clang, `-lm` | **non provato** (codice senza funzioni specifiche di Linux) |
| **Windows** | `py -m pip install …` | MinGW: `gcc -std=c11 -I mialib/include prog.c -o prog.exe -lm`; MSVC: `cl /I mialib\include prog.c` | **non provato**: `terminale.h` usa `Sleep`, `QueryPerformanceCounter` e ANSI di Windows |
| **iPad/iPhone a-Shell** | `pip install mialib-grypfonrouter` (**non** `[all]`: opencv non ha pacchetto per a-Shell); `import mialib` **provato** sull'iPad | `clang -std=c11 -I mialib/include prog.c -o prog.wasm -lm` poi `wasm prog.wasm`; clonare con `lg2 clone https://github.com/gryPFonrouter/mialib.git mialib` (con il nome finale, altrimenti resta `.git`) | errore `wasm lacks signal support`: risolto; **provato su iPad con a-Shell** (0.1.1: clone, `clang`, `wasm`, `media` funziona) |
| **Termux (Android)** | `pip install …` | `pkg install clang make git` | **non provato** |

In a-Shell non c'è `printf` come comando e il terminale rovina l'incolla multiriga: per creare un file usa `python3 -c 'open("prova.c","w").write("...")'` oppure l'editor (`vim`).

Note C su sistemi senza segnali (WASI/a-Shell): `<signal.h>` non viene incluso e `registra_sigint()` non fa nulla (si ferma con Ctrl+C normale). Con `-D_WASI_EMULATED_SIGNAL` e `-lwasi-emulated-signal` i segnali tornano. Per escludere tutto `terminale.h`: `#define MIALIB_NO_TERMINALE` prima di includere `mialib.h`.

## 1. Come si usano

| | C | Python |
|---|---|---|
| Cartella | `include/mialib/` (header-only) | `mialib/` (pacchetto) |
| Tutto | `#include <mialib/mialib.h>` | `import mialib as m` |
| Una parte sola | `#include <mialib/eser3/integratori.h>` | `from mialib.termo import propaga` (anche `mialib.termo.termo`) |
| Compilare | `gcc -std=c11 -Iinclude prog.c -o prog -lm` | niente (cartella `mialib/` accanto ai programmi) |
| Dipendenze | solo libreria standard | `my_lib_santanastasio.py` (la tua, nella stessa cartella), numpy, matplotlib; scipy (`fit`, `fit_cost`); opencv (solo pixel art) |

**Non serve scrivere nessuna cartella.** Le cartelle ordinano soltanto i file, nell'ordine dei miei programmi (`base`, `eser2` ... `eser8`, `termo`, `pixel`). Per usare una funzione basta `#include <mialib/mialib.h>` in C e `import mialib as m` in Python, poi `m.nome_funzione(...)`. I **vecchi percorsi** (`<mialib/integratori.h>`, `mialib.grafici`, `mialib.errori`, ...) funzionano ancora: in C sono file di una riga che rimandano al nuovo, in Python sono lo stesso modulo (non una copia).

### Argomenti facoltativi e valori predefiniti

- **Funzioni uguali alle mie:** stessi argomenti dei miei programmi.
- **Funzioni ricavate dai miei programmi:** meno argomenti possibile, con gli ultimi (o i campi con nome) facoltativi, come in `init_grid(Q,mode[,param])` e `pr(Q,D,c[,v])`.
  - `RK4(t,x,v,dt,T,p,f,en,nome)` ha ancora 9 argomenti. Con altri numeri di argomenti si scrivono i campi con nome e gli altri hanno un valore predefinito: `RK4(.x=1, .f=f)` (vale per `EC`, `E`, `VER`, `RK4`).
  - `random_walk_lrand48(nome,passi[,seed])`, `random_walk_ensemble_lcg(nome,passi[,seed])`, `random_walk_ensemble_lcg_2D(nome,passi[,seed[,ogni]])`.
  - `EC_n/E_n/VER_n/RK4_n(s,t,x,v[,nome])`: senza nome scrivono `cromer.txt`, `eulero.txt`, `verlet.txt`, `RK4.txt`, quelli che leggono i grafici Python.
  - **Gas:** `Q`, `O` e il contatore dei rifiuti sono dentro `gas_t`: `genera_oggetti(&g)`, `passo_gas(&g)`, `gas_libera(&g)`. Cluster e Life in D dimensioni mantengono gli array tra gli argomenti, perché con argomenti diversi danno risultati diversi (es. due etichettature da confrontare, `cambi=NULL`).
  - `fit_lineare_fss(...,&r)` e `fit_potenza_log(...,&r)`: i risultati escono in una struttura (`fit_fss_t`, `fit_pot_t`).

### Sotto-librerie

| Cartella | C (`include/mialib/<cartella>/`) | Python (`mialib/<cartella>/`) |
|---|---|---|
| `base` | `comune`, `piattaforma` (macro e sistema), `array` (`media`, `ordina`, `stampa`), `vettori` (`xvec`, `ovec`), `fourier` (`trsf`), `rng`, `benchmark`, `terminale` (`ask_*`, Ctrl+C, `ora_secondi`), `life` (Life 2D) | `terminale` (`ask_*`), `life` (`init_grid`, `count_neighbors`, `step`), `benchmark` |
| `eser1` | | `grafici`: `creazione_cartelle`, `carica_dati`, `grafico_k_dt` |
| `eser2` | `numeri`: `primi`, `ccr`, `base_a_10`, `base_da_10`, `periodo_lcg` | |
| `eser3` | `integratori` (`EC`, `E`, `VER`, `RK4`), `oscillatori` (pendolo, armonico, Van der Pol) | `grafici`: confronto tra integratori |
| `eser4` | `nbody`: N corpi gravitazionali (`EC_n`, `E_n`, `VER_n`, `RK4_n`, `acc_n`, `en_n`) | `grafici`: `carica_orbite`, `grafico_orbite` |
| `eser5` | `casuale`: random walk 1D/2D | `grafici`: `grafico_random_walk_1D/_2D` |
| `eser6` | `gas`: gas reticolare a esclusione (`passo_gas`, potenziali, campo) | `animazioni`: `carica_gasret`, `anima_gas` |
| `eser7` | `cluster` (etichette, dimensioni, spanning, S), `percolazione` (`nu_teorico`, `pc_teorico`, fit; con `MIALIB_PERCOLAZIONE` i tre algoritmi 2D) | `percolazione` (`nelder_mead`, `dispersione_collapse_*`), `grafici` (`grafico_S_pc`), `animazioni` (cluster) |
| `eser8` | `lifed` (Life in D dimensioni), `reticolo` (solo con `MIALIB_RETICOLO`: `pr`, `init_grid`, ...) | `animazioni`: Life 2D/3D, `life.bin`, GIF |
| `testo` (**nuovo**) | `testo` (solo con la libreria C `base/testo.h`): `genera_testo`, `addestra_testo` | `markov`, `rnn_caratteri` |
| `immagini` (**nuovo**) | | `misure` (solo Python) |
| `termo` (PP4, PP5) | | `errori` (`stampa`, `cifre`, `fit`, `fit_cost`, `grafico_residui`; richiede `my_lib_santanastasio.py`), `termo` (`leggi`, `leggi4`, `modello`, `propaga`, `serie_sintetica`, file) |
| `pixel` | | `pixel` (pixel art, serve opencv), `numerica` (`project_3d_to_2d`, `gelu`, `sigmoid`, ...) |

Il file `mialib.h` (C) e il pacchetto `mialib` (Python) riuniscono tutto. I nomi dei programmi di origine sono abbinamenti non verificati.

Se manca `my_lib_santanastasio.py`, `import mialib` funziona lo stesso ma dà un avviso e `errori` non viene caricata.

Blocchi opzionali del C, da definire **prima** dell'`#include`:

- `#define MIALIB_RETICOLO` attiva il reticolo D-dimensionale (`powint`, `i0`, `pr`, `init_grid`). Definisce le macro `L`, `D`, `p`, come nei miei programmi.
- `#define MIALIB_PERCOLAZIONE` attiva i tre algoritmi di percolazione 2D.
- Non usarli insieme: la macro `L` rovina i parametri `L` della percolazione.
- Gli header nuovi (eser) non usano mai `L`, `D`, `p` come nomi (campi `dim`, `lato`, `nc`, ...): si possono usare anche con `MIALIB_RETICOLO`.

Esempio C:

```c
#define MIALIB_PERCOLAZIONE
#include <mialib/mialib.h>
int main(void){
    uint32_t L = 64; rng_t r; rng_inizializza(&r, 12345);
    uint8_t *g = malloc((size_t)L*L); ws_t w; risultato_t res;
    ws_alloca(&w, L); ris_alloca(&res, (size_t)L*L);
    genera_reticolo(g, L, 0.5927, &r);
    alg_union_find(g, &w, &res);
    printf("cluster %llu, massimo %u, percola %d\n", (unsigned long long)res.n_cluster, res.max_cluster, res.percola);
}
```

Esempio Python (fit lineare pesato con incertezze):

```python
import numpy as np, mialib as m
x = np.array([1., 2., 3., 4.]); y = np.array([2.1, 3.9, 6.2, 7.8]); sd = np.full(4, 0.2)
mm, sm, c, sc, cov, rho = m.lin_fit(x, y, sd, verbose=False)
m.stampa("m", mm, sm, "u")          # stampa  m = (1.99 +/- 0.09 ) u [4.5%]
```

## 2. Libreria C (`include/mialib/`)

| Sezione | Funzioni | Cosa fanno | Origine probabile |
|---|---|---|---|
| Array | `media(int v[], int n)`, `ordina(v,n)` (bubble sort), `stampa(v,n)` | media, ordinamento, stampa di un array di int | `funzioni_array.c` |
| Vettori | `struct vec {x,y,z}`, `xvec(a,b)`, `ovec(a,b)` | prodotto vettoriale; prodotto componente per componente (la somma dà lo scalare) | `struct.c` |
| Fourier | `trsf(k,i,n,fi,&x,&y)` | aggiunge il contributo del campione `i` alla trasformata di frequenza `k`; modulo = `sqrt(x*x+y*y)` | `fourier.c` |
| Integratori | `EC`, `E`, `VER`, `RK4` (Eulero-Cromer, Eulero, Verlet, Runge-Kutta 4) | integrano `x''=f(x,v,t)` e scrivono su file `t x v (E-E0)/E0` ogni `p` passi | `eser3/*.c` |
| Casuali | `rng_t`, `rng_inizializza`, `rng_prossimo`, `rng_uniforme`, `splitmix64`, `rimescola` | xoshiro256** con seme splitmix64; uniforme in [0,1); rimescolo Fisher-Yates | `percolazione_algoritmi.h`, `cluster_eser7*.c` |
| Terminale | `ask_int`, `ask_double`, `ask_bool`, `ask_char`, `trim_newline`, `enable_ansi`, `handle_sigint` + `running`, `SLEEP_MS`, **NUOVA** `registra_sigint()` | input con valore predefinito e controllo dell'intervallo; ANSI e Ctrl+C | `game_of_life.c` |
| Piattaforma | `MIALIB_OS_WINDOWS/WASI/MACOS/LINUX`, `MIALIB_HAS_SIGNALS` (in `piattaforma.h`, **NUOVO**) | rilevano il sistema e se i segnali ci sono; non cambiano le altre funzioni | non dai miei programmi |
| Tempo | `ora_secondi()` | tempo monotonico in secondi | `benchmark_tempi.c` |
| Life 2D | `count_neighbors`, `step`, `init_casuale_esatta` | regola B3/S23, bordi toroidali (`wrap=1`) o chiusi | `game_of_life.c` |
| Percolazione (analisi) | `nu_teorico(D)`, `pc_teorico(D)`, `fit_lineare_fss(...)`, `fit_potenza_log(...)` | valori noti per D=1..6; fit `pc(L)=pc_inf + a L^(-1/nu)`; fit di leggi di potenza in scala log-log | `cluster_eser7*.c` |
| `MIALIB_RETICOLO` | `powint`, `i0`, `pr(Q,D,c[,v])`, `init_random`, `init_acorn`, `init_glider_gun`, `init_frame`, `init_hypercube`, `init_octahedron_still`, `init_grid(Q,mode[,param])` | reticolo D-dim: indice `q = sum c[i]*L^i`; stampa ricorsiva (con `v>=0` stampa il valore `Q[q][v]` al posto di `o` e `.`; senza `v` o con `v=-1` stampa `o` e `.`; `Q` può avere qualsiasi numero di colonne); configurazioni iniziali del Life | `eser6/gasret*.c`, `init_grid.h` |
| `MIALIB_PERCOLAZIONE` | `genera_reticolo`, `ris_alloca/azzera/registra/libera`, `ws_alloca/libera`, `alg_burning_bfs`, `alg_4puntatori`, `alg_union_find`, `typedef algoritmo_fn` | tre algoritmi con la stessa interfaccia: `alg(g,&ws,&risultato)` | `percolazione_algoritmi.h` |

| Numeri (**NUOVO**, eser) | `primi(c,d)`, `ccr(n)`, `base_a_10(b,n,cifre)`, `base_da_10(s,l,cifre)`, `periodo_lcg(a,b,m,seed)` | numeri primi fino a `c`; numero di cifre; cambi di base; periodo di un generatore congruenziale | `eser2/*.c` |
| Casuale (**NUOVO**) | `random_walk_lrand48(nome,passi[,seed])`, `random_walk_ensemble_lcg(nome,passi[,seed])`, `random_walk_ensemble_lcg_2D(nome,passi[,seed[,ogni]])` | camminate casuali: una sola, o medie su 5000 camminatori; file di testo per i grafici | `eser5/random*.c` |
| Benchmark (**NUOVO**) | `benchmark_matrix(n)`, `benchmark_math(n)` | tempo di una moltiplicazione di matrici e di un ciclo sin·cos+sqrt; stampano e restituiscono i secondi | `benchmark.c` |
| N corpi (**NUOVO**) | `ncorpi_t`, `acc_n`, `en_n`, `scrivi_ncorpi`, `EC_n`, `E_n`, `VER_n`, `RK4_n` (`s,t,x,v[,nome]`) | gravità tra `nc` corpi in `dim` dimensioni; stessi integratori, una riga per corpo e istante | `eser4/orbite*.c` |
| Gas reticolare (**NUOVO**) | `gas_t`, `genera_oggetti(&g)`, `gas_libera(&g)`, `passo_gas(&g)`, `passo_gas_pesato`, `V_sella`, `V_parabolico`, `V_guscio`, `f_rotore`, `scrivi_posizioni`, `stampa_posizioni`, `stampa_statistica_rifiuti` | particelle a esclusione su reticolo periodico, con potenziale/campo facoltativi | `eser6/gasret*.c` |
| Cluster D-dim (**NUOVO**) | `retd_t`, `riempi_casuale`, `etichetta_minimo`, `etichetta_puntatori`, `dimensioni_cluster`, `cluster_attraversanti`, `S_cluster` | etichettatura dei cluster, dimensioni, cluster che attraversano, S | `eser7/cluster*.c` |
| Life D-dim (**NUOVO**) | `life_riempi`, `life_passo`, `life_vive`, `life_evolvi`, `life_scrivi_frame` | Life in D dimensioni (vicinato di Moore, regola B3/S23), arresto automatico, frame su file | `eser8/life*.c` |
| Oscillatori (**NUOVO**) | `osc` (parametri), `osc_acc_pendolo`, `osc_acc_armonico`, `osc_acc_vdp`, `osc_en_pendolo`, `osc_en_armonico` | funzioni `f` ed `en` pronte per `EC/E/VER/RK4` | `eser3/*.c` |

Firma degli integratori: `EC(t,x,v,dt,T,p,f,en,"file.txt")`, con `double f(double x,double v,double t)` e `double en(double x,double v)`. Con i nomi dei campi e i valori predefiniti: `EC(.x=1, .f=f)`.

Esempio (oscillatore armonico):

```c
double f(double x,double v,double t){ return -x; }
double en(double x,double v){ return 0.5*v*v+0.5*x*x; }
RK4(0, 1, 0, 0.01, 6.28, 1, f, en, "rk4.txt");   /* x0=1, v0=0, dt=0.01, T=6.28 */
```

## 3. Libreria Python (`mialib/`)

| Sezione | Funzioni | Cosa fanno | Origine probabile |
|---|---|---|---|
| Errori e fit | `cifre(sigma)`, `stampa(name,mean,sigma,unit)`, `cifre_dec`, `stampa_cifre` | scelgono le cifre e stampano `(media +/- sigma) unità [%]` usando `PrintResult` | `PP4_*`, `PP5_*` |
| (da `my_lib_santanastasio`) | `PrintResult`, `my_mean`, `my_cov`, `my_var`, `my_line`, `y_estrapolato`, `lin_fit` | **NON sono definite in `mialib/`**: sono nella tua libreria del corso. `mialib.py` le importa soltanto, perché `stampa`, `fit` e `fit_cost` le usano | `my_lib_santanastasio.py` |
| Fit con chi² | `fit(x,y,sx,sy,titolo,xl,yl,nome)`, `fit_cost(...,gt=None)`, `grafico_residui` | fit lineare e costante con test χ², grafici e residui normalizzati salvati in PNG | `PP4_gamma.py` |
| Dati | `leggi(nome)`, `leggi4(file)`, `carica_config(path)` | lettura export Datastudio (due o quattro colonne, virgola decimale, intestazioni ignorate); JSON | `PP4_singola.py`, `PP5_core.py` |
| Termodinamica | `finestre_auto`, `plateau`, `modello`, `propaga(val,sig,modello=...,chiave="eta")`, `area_laccio(P,V)`, `serie_sintetica`, costanti `R`, `G`, `CP_FACTOR` | stati A-D del ciclo, propagazione numerica delle incertezze, area di un ciclo con la formula del laccio, dati simulati | `PP5_core.py`, `PP5_genera.py` |
| File | `scrivi_se_assente(path,contenuto)`, `prossimo_nome(root,descrizione)` | non sovrascrive; nome tipo `03_1430_ciclo_m70g.txt` | `PP5_genera.py` |
| Terminale | `ask_int`, `ask_float`, `ask_bool`, `ask_char` | come in C (accetta la virgola nei numeri) | `game_of_life.py` |
| Life 2D | `init_grid`, `count_neighbors`, `step` | regola B3/S23, bordi toroidali o chiusi | `game_of_life.py` |
| Percolazione (analisi) | `nelder_mead(func,x0,steps)`, `dispersione_collapse_S`, `dispersione_collapse_P`, tabelle `init_by_dim`, `teoria_db` | minimizzazione e data collapse per `pc`, `nu`, `gamma/nu`, `beta/nu` | `gp.py` |
| Pixel art (serve cv2) | `quantize_colors`, `resize_to_grid`, `find_pixel_size`, `insert_grid`, `scale_pixel_art`, `create_color_palette`, `chiedi_impostazioni`, `mostra_risultati`, `main_pixel` | immagine → pixel art a k colori con griglia e palette | `pixel/pixel.py` |
| Grafica / reti | `project_3d_to_2d`, `gelu`, `d_gelu`, `sigmoid`, `soft_ramp`, `layer_norm`, `soglia_otsu`, `barra` | proiezione 3D→2D; attivazioni e utilità numpy | `volume_strano.py`, `pixel/analizzatore.py` |

Esempio (propagazione delle incertezze di un ciclo):

```python
val = dict(m=0.0753, xA=0.0, xC=0.0166, pA=0.0, Patm=100.0, Vcil=6.51e-5,
           d=0.0325, x0=0.0232, TF=295.15, TC=343.15)
sig = dict(m=1e-4, xA=2e-5, xC=2e-5, pA=0.005, Patm=0.5, Vcil=4e-7,
           d=1e-4, x0=1e-4, TF=0.1, TC=0.5)
base, err, contributi = m.propaga(val, sig)    # valori, sigma, frazione di varianza di eta per parametro
```

| Grafici (**NUOVO**, `grafici.py`) | `carica_dati`, `carica_orbite`, `creazione_cartelle`, `grafico_random_walk_1D/_2D`, `grafico_orbite`, `grafico_confronto_integratori`, `grafico_confronto_2x3`, `grafico_k_dt`, `grafico_S_pc` | grafici dei file scritti dal C; ogni funzione salva il png e (con `mostra=True`) apre la finestra | `eser1/GOgrafico.py`, `eser3-5/*.py`, `gp.py` |
| Animazioni (**NUOVO**, `animazioni.py`) | `carica_gasret`, `anima_gas`, `carica_cluster`, `colora_cluster`, `cluster_percolanti`, `riepilogo_cluster`, `anima_cluster`, `carica_life`, `render_life`, `render_life_3d`, `anima_life`, `anima_life_3d`, `leggi_life_bin`, `life_gif` | animazioni di gas, cluster e Life dai file del C | `eser6/ggasret.py`, `eser7/gcluster*.py`, `eser8/glife*.py` |
| Benchmark (**NUOVO**) | `benchmark_matrix(n)`, `benchmark_math(n)` | come in C | `benchmark.py` |

Ogni argomento di ogni funzione è spiegato nel **formulario** (`formulario.md`).

## 3b. Funzioni aggiunte nella versione 0.4.0

| Dove | Funzioni | Cosa fanno |
|---|---|---|
| C `eser7/incrementale.h` | `percolazione_incrementale(D,L[,semi[,k[,file]]])`, `distribuzione_ns(D,L,p)`, `benchmark_percolazione(p,Lmax)` | occupazione sito per sito in D dimensioni, n_s, confronto dei tre algoritmi |
| Py `eser7` | `analisi_fss`, `fit_tau`, `bootstrap_collapse` | finite-size scaling. `pc_fit.txt` lo componi tu: una riga per ogni L, colonne `L pc_sem err_pc [pc_m S_maxm Sm_max P_inf M_inf]` |
| Py `termo` | `combina`, `monte_carlo`, `fmt`, `passo_quantizzazione`, `fit_asintoto`, `righe_latex` | strumenti di laboratorio (non richiedono la libreria del corso) |
| C `eser8` | tutti i 18 modi di `init_grid`, `lifebit.h` (`life_bit_passo`, `life_bit_hash`, ...), `life_rumore`, `xorshift64star` | Life |
| C `base/testo.h`, Py `testo` | `genera_testo`; Py anche `genera_latex`, `genera_relazione`, `segnaposto_numeri_latex`, `RNNCaratteri` | generatori di testo |
| Py `immagini` | `misura_immagine`, `entropia`, `nitidezza`, `densita_bordi`, `istogrammi_rgb`, `colori_dominanti`, `classifica_colori_percettivi`, `estrai_hog`, `estrai_hsv_spaziale` | misure su immagini |
| C `base` | `fourier_picco`, `crea_cartella`, `OPERAZIONE_VETTORIALE` | picco di Fourier, cartelle, operazioni componente per componente |
| C `eser4` | campo `raggio`, `distanze_n`, `collisioni_n` | raggio d'interazione e incontri ravvicinati |
| Py `eser7` | `anima_cluster([file1, file2], salva=...)` | più file affiancati |

Da sapere:

- `genera_testo` in LaTeX: nel tuo programma C, scartando una `}` non permessa, poteva uscire un carattere mai visto (per esempio `~`). Nella libreria è corretto.
- `estrai_hog`: con la formula originale i bordi orizzontali contano solo 0.5 (si dividono tra due classi). L'ho lasciata com'era.
- `ncorpi_t` ha un campo in più, `raggio` (0 = tutte le coppie si attraggono). Chi lo inizializza elencando i valori in ordine aggiunge uno `0` in fondo.

## 4. Cosa NON ho portato nelle librerie (e dove sta)

Sono programmi interi o blocchi lunghi, non funzioni riusabili. Restano nei documenti originali del progetto.

- **Percolazione completa** (`cluster_eser7*.c`, ~600 righe di union-find con puntatori e bounding-box): nella libreria c'è solo la parte riusabile (fit, valori teorici, `rimescola`, i tre algoritmi 2D).
- **Analisi di percolazione** (`gp.py`): grafici e bootstrap restano nello script. Nella libreria ci sono `nelder_mead` e le due funzioni di collasso.
- **Rete neurale delle immagini** (`pixel/analizzatore.py`, ~2000 righe) e **`motore_neurale.c`**: portate solo le funzioni di misura (`mialib.immagini`) e le funzioni numpy generiche; vocabolario e classificatore restano nel programma.
- **Ricerca di glider gun 3D** (`smart_search_gun_3d.c`) e **`glidergun.h`**: programmi specifici.
- **Generatore di relazioni**: il frontespizio con i nomi del gruppo non è nella libreria; lo passi tu a `genera_relazione`.
- **Variante del documento 20** dell'oscillatore forzato (possibili errori di battitura nelle energie).
- **Esempi didattici** (intro Python, `cin/cout`, `input_testo.py`).

## 5. Fusioni e generalizzazioni

| Cosa | Scelta |
|---|---|
| `my_lib_santanastasio` | non scritta da me: **tolta** da `mialib/` (resta solo l'`import` delle sue funzioni) |
| `leggi` | esistevano due versioni con lo stesso nome. Qui: `leggi` (due colonne) e `leggi4` (quattro colonne) |
| `stampa` | due versioni. Qui: `stampa` (cifre automatiche con `cifre`) e `stampa_cifre` (versione PP5 con `cifre_dec`) |
| `serie_sintetica` | copie uguali in `PP5_genera`, `PP5_analisi`, `PP5_grafici`: una sola |
| `ask_*` | C e Python avevano la stessa logica (`ask_double` in C = `ask_float` in Python) |
| Integratori `EC/E/VER/RK4` | **GENERALIZZATE**: `dt`, `T`, `p` e `f` erano `#define` e funzione globale; ora sono parametri. Colonna 4 = variazione rispetto all'energia iniziale |
| `trsf` | **GENERALIZZATA**: `n` e `f(i)` ora sono parametri (`n`, `fi`) |
| `fit_cost` | **GENERALIZZATA**: il valore atteso `gt` (variabile globale 1.40) è il parametro `gt=None` |
| `propaga` | **GENERALIZZATA**: `modello` e `chiave` sono parametri, con default uguali all'originale |
| `rimescola`, `init_casuale_esatta`, `area_laccio` | blocchi che stavano dentro il `main`/`analizza_serie`, estratti in funzione |
| `fit` | solo `scipy` importato dentro la funzione; ho tolto una riga ridondante (il fit veniva ripetuto con gli stessi dati) |

| Programmi eser | blocchi del `main` ripetuti in molte copie (`#define` L, D, T, k, p...) sono diventati funzioni con argomenti; `D`, `L`, `N`, `k`, `V`, `F` stanno in strutture (`gas_t`, `retd_t`, `ncorpi_t`) con nomi lunghi, per non scontrarsi con le macro di `MIALIB_RETICOLO` |
| Grafici | gli script lineari sono funzioni con valori predefiniti uguali ai nomi dei file originali; `mostra=False` per usarli senza schermo |

## 6. Problemi trovati negli originali (non copiati)

- `eser3` (documento 48, macro `opv`): non compila. Le versioni con `EC/E/VER` globali ricalcolavano `E0` a ogni passo (la colonna 4 era la variazione *per passo*, non rispetto all'energia iniziale). Nella libreria è rispetto a `E0`, come in `eser3.c` e `eser3v.c`.
- `eser7/cluster*.c`: `calloc` con dimensioni sbagliate nei documenti 59 e 60; `free(Q)` dentro un ciclo nel documento 74.
- `pr` nel documento 41 ricorre senza condizione di arresto: la versione attuale è quella tua (`d>0` come arresto); `Q[][n]` con `n` qualsiasi (la macro ricava `n` con `sizeof`) e opzione `v` per stampare `Q[q][v]` (`v=-1`: `o` e `.`).
- Random walk (`random.c`): divisione intera e overflow con segno in `my2`/`r`: **corretti** (`uint64_t`, divisione in virgola mobile).
- `orbite.c` (primo originale): il segno della forza era repulsivo; in `nbody.h` è attrattivo. L'energia iniziale `E0` veniva ricalcolata a ogni passo: ora è fissa.
- `grafico3.py`/`GOgrafico3.py`: `plot(..., s=1)` non è valido e le curve "RK4" usavano i dati di Cromer: **corretti** in `grafico_confronto_2x3`. `plt.savefig` dopo `plt.show()` salvava figure vuote: ora si salva prima.
- `grafico_orbite`: il limite degli assi era calcolato solo sul corpo 0 e con più di 9 corpi i colori andavano fuori indice: corretti.
- `PrintResult` (in `my_lib_santanastasio`, non modificata): il commento dice "cifre significative" ma `round(x, digits)` arrotonda ai **decimali**. Il nome `cifre` di `mialib.py` calcola già i decimali giusti.

## 7. Verifica

Ogni controllo è provato due volte: con il valore atteso giusto deve passare, con un valore alterato deve fallire. Sono controlli provati (eseguiti), non previsti.

| Test | Esito | Metodo diverso usato per controllare |
|---|---|---|
| `test_mialib.py` | **53 su 53** verificati (di cui 11 sui vecchi percorsi: stessa funzione, non copia) | `numpy.polyfit` (fit lineare), derivata numerica (`d_gelu`), calcolo a mano (laccio, Life, cifre) |
| `test_mialib.c` | **51 su 51** verificati (anche integratori con i nomi dei campi e valori predefiniti, fit con struttura) | soluzione analitica `cos(t)` (integratori), calcolo a mano (vettori, Life), `scipy.ndimage.label` |
| Percolazione C vs scipy | **20 su 20** reticoli concordano | cluster, massimo e percolazione ricalcolati con scipy; con dati alterati falliscono 20 su 20 |
| Blocco `MIALIB_RETICOLO` | 5 conteggi corretti | ipercubo 125, ottaedro 6, random 72, `powint`, `i0` |
| `test_eser.c` (**NUOVO**) | **115 su 115** verificati | passi di Life contro un calcolo diretto (D=2,3,4), cluster contro una ricerca in ampiezza indipendente (300 reticoli) e contro scipy (20 su 20), orbite ed energia (RK4, Verlet), medie dei random walk (<x²>≈t, <r²>≈2t), accettazione del gas contro la teoria |
| `test_eser.py` (**NUOVO**) | **37 su 37** verificati | grafici e animazioni su file sintetici e su file scritti dal C (senza schermo, backend Agg): forme, dati disegnati, file salvati, `life.bin`, GIF |

Compilazione: `gcc -Wall -Wextra -std=c11 -Iinclude` senza avvisi, nelle tre configurazioni (base, `MIALIB_RETICOLO`, `MIALIB_PERCOLAZIONE`).

Dopo il riordino in cartelle (provato, versione 0.3.0): `test_mialib.c` 51 su 51, `test_eser.c` 115 su 115, `test_reticolo.c` (`pr`: v=-1,0,1,2, v fuori colonne, Q[][1] e Q[][4]) e `test_percorsi.c` (vecchi e nuovi percorsi di tutti i 19 header) con gcc (`-std=gnu99`) e clang (`-std=c11`), tutti con `-Wall -Wextra -Wpedantic -Werror`, e con ASan + UBSan; `test_mialib.py` 53 su 53 e `test_eser.py` 37 su 37. Il test dei percorsi fallisce se si toglie un rimando. Nei test Python la libreria del corso è sostituita da un'imitazione scritta solo per la prova.

Dopo la divisione in sotto-librerie (provato): le 50 definizioni Python sono identiche alle precedenti; tutte le righe del C sono presenti nei 10 header (controllo per righe); `test_mialib.c` 43 su 43 con gcc, clang, `-O2 -std=gnu99` e ASan+UBSan; `test_mialib.py` 42 su 42 (due volte); ogni header compila da solo; blocco `MIALIB_RETICOLO` ancora 72, 125, 6, 81. Nessun nome o percorso personale nei file.

Dopo aver tolto `my_lib_santanastasio` da `mialib.py`: `test_mialib.py` rieseguito con una copia della tua libreria accanto, **42 su 42** (due esecuzioni). Senza quel file `import mialib` funziona lo stesso (solo un avviso e niente `errori`).

Ricontrollo finale (provato, prima di questa modifica): `test_mialib.py` 42 su 42 (due esecuzioni); `test_mialib.c` 43 su 43 con gcc, con clang, con `gcc -O2 -std=gnu99` e con AddressSanitizer + UBSan (nessun errore, nessuna perdita di memoria). Confronto riga per riga con le funzioni originali: le uniche differenze sono quelle volute (generalizzazioni, `static`, commento di `PrintResult`).

Pixel art provato su un'immagine casuale (solo controllo di forma e numero di colori): ridimensiona, k-means a 5 colori, scala, griglia e palette funzionano.

**Non verificati:** i grafici e le animazioni *guardati dal vivo* in una finestra (provati solo senza schermo, e ho guardato alcune immagini salvate), `main_pixel`, `mostra_risultati`, `chiedi_impostazioni` (interattivi), `lin_fit`/`fit` con `plot=True` (solo importati, grafici non guardati), `ask_*` (interattivi), `enable_ansi` su Windows.

Compatibilità (versione 0.1.1, provato): `<signal.h>` falso che dà `#error` come su a-Shell: i vecchi header **falliscono**, i nuovi compilano (con e senza `-D_WASI_EMULATED_SIGNAL`); `-std=c99/c11/gnu99 -Wall -Wextra -Wpedantic -Werror` con gcc e clang: 43 su 43; ASan+UBSan 43 su 43; ogni header da solo; `MIALIB_NO_TERMINALE`; ricerca di `my_lib_santanastasio` con file in cartella corrente, variabile d'ambiente (file e cartella), `~/.config/mialib`, `~/Documents`, percorso inesistente (avviso), file difettoso (avviso); `test_mialib.py` 42 su 42. **Provato dall'utente**: a-Shell su iPad (programma di prova con `media`). **Non provati**: Windows, macOS, Termux.

Versione 0.4.0 (provato, gcc con ASan + UBSan e `-Werror`; test C anche con `make test` con gcc e clang): `test_nuove.c` 15 su 15, `test_nuove_life.c` 46 su 46, `test_nuove_testo.c` 5 su 5, `test_nuove_varie.c` 12 su 12, `test_mialib.c` 51 su 51, `test_eser.c` 115 su 115, `test_nuove.py` 21 su 21, `test_nuove_testo.py` 23 su 23, `test_mialib.py` 53 su 53 e `test_eser.py` 37 su 37 (con un'imitazione della libreria del corso). Non provati: Windows, macOS, Termux, a-Shell, finestre dal vivo.
