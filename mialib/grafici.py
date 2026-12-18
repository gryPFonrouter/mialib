"""
mialib.grafici - grafici dei file scritti dai programmi C (eser1, eser3, eser4, eser5, eser7).

Ogni funzione ha come argomenti i valori che usavo nei miei script (nomi di file) come valori predefiniti:
basta chiamarla senza argomenti se i file hanno il nome che gli da' la libreria C.
L'ultimo argomento mostra=True apre la finestra (plt.show() come negli originali); con mostra=False
la figura viene solo salvata (utile senza schermo). Ogni funzione restituisce la figura (o la lista di figure).
"""
import os
import numpy as np
import matplotlib.pyplot as plt

__all__ = [
    "creazione_cartelle", "carica_dati", "carica_orbite",
    "grafico_random_walk_1D", "grafico_random_walk_2D",
    "grafico_orbite", "grafico_confronto_integratori", "grafico_confronto_2x3",
    "grafico_k_dt", "grafico_S_pc",
]


def _fine(fig, salva, mostra):
    """salva (se salva non e' None) e mostra la figura"""
    if salva:
        fig.savefig(salva)
    if mostra:
        plt.show()
    return fig


def creazione_cartelle(dati="output_dati", grafici="output_grafici"):
    """crea le cartelle dei dati e dei grafici se mancano (eser1/GOgrafico.py)"""
    if not os.path.exists(dati):
        os.makedirs(dati)
        print(f"Attenzione: La cartella '{dati}' è stata creata ma è vuota. Esegui prima il codice C per generare i dati.")
    if not os.path.exists(grafici):
        os.makedirs(grafici)


def carica_dati(nome_file, cartella="output_dati"):
    """legge un file di testo a 4 colonne (t, x, v, E) senza np.loadtxt; ignora righe vuote e commenti (#).
    Restituisce 4 liste: t, x, v, E (eser1/GOgrafico.py)"""
    t, x, v, E = [], [], [], []
    percorso_file = os.path.join(cartella, nome_file)
    if not os.path.exists(percorso_file):
        raise FileNotFoundError(f"File non trovato: {percorso_file}. Assicurati di aver eseguito il programma C.")
    with open(percorso_file, "r") as f:
        for riga in f:
            riga = riga.strip()
            if not riga or riga.startswith("#"):
                continue
            colonne = riga.split()
            if len(colonne) >= 4:
                t.append(float(colonne[0]))
                x.append(float(colonne[1]))
                v.append(float(colonne[2]))
                E.append(float(colonne[3]))
    return t, x, v, E


def carica_orbite(nome, nc):
    """legge un file scritto da scrivi_ncorpi/EC_n/E_n/VER_n/RK4_n (nbody.h): nc righe per ogni istante
    (una per corpo): t, coordinate, velocita', (E-E0)/E0.
    Restituisce (t, x, v, dE): t e dE lunghi T; x e v di forma (nc, T, dim)"""
    d = np.loadtxt(nome, ndmin=2)
    if d.shape[0] % nc:
        raise ValueError(f"{nome}: {d.shape[0]} righe non sono multiple di nc={nc}")
    dim = (d.shape[1] - 2) // 2
    d = d.reshape(-1, nc, d.shape[1])
    t = d[:, 0, 0]
    dE = d[:, 0, -1]
    x = d[:, :, 1:1 + dim].transpose(1, 0, 2)
    v = d[:, :, 1 + dim:1 + 2 * dim].transpose(1, 0, 2)
    return t, x, v, dE


# ---------------------------------------------------------------- random walk (eser5/random_walk.py)

def grafico_random_walk_1D(file="random_walk.txt", mostra=True):
    """x(t) e x^2(t) (scala log) di un random walk. file: 3 colonne (t, x, x^2), come scritto da
    random_walk_lrand48 / random_walk_ensemble_lcg (casuale.h). Salva randomx.png e randomx2.png"""
    t, x, x2 = np.loadtxt(file, usecols=(0, 1, 2), unpack=True)
    figure = []

    fig = plt.figure()
    plt.plot(t, x, c="r", lw=0.5, label="random x")
    plt.title("random x")
    plt.xlabel("n passo")
    plt.ylabel("x")
    plt.legend()
    plt.grid(True)
    figure.append(_fine(fig, "randomx.png", mostra))

    fig = plt.figure()
    plt.plot(t, x2, c="b", lw=0.5, label="random x2")
    plt.title("random x2")
    plt.xlabel("n passo")
    plt.ylabel("x2")
    plt.legend()
    plt.grid(True)
    plt.yscale('log')
    figure.append(_fine(fig, "randomx2.png", mostra))
    return figure


def grafico_random_walk_2D(file="random_walk2.txt", mostra=True):
    """<x>, <y> con sqrt(t) di riferimento e <r^2> (log-log e lineare). file: 4 colonne (t, x, y, r^2),
    come scritto da random_walk_ensemble_lcg_2D (casuale.h). Salva randomxy.png, randomx2l2.png, randomx22.png"""
    t, x, y, r2 = np.loadtxt(file, usecols=(0, 1, 2, 3), unpack=True)
    T = np.sqrt(t)
    figure = []

    fig = plt.figure()
    plt.plot(t, x, c="r", lw=0.5, label="random x")
    plt.plot(t, y, c="b", lw=0.5, label="random y")
    plt.plot(t, T, c="g", lw=0.5, label="sqrt(t)")
    plt.title("random (x,y)")
    plt.xlabel("n passo")
    plt.ylabel("x")
    plt.legend()
    plt.grid(True)
    figure.append(_fine(fig, "randomxy.png", mostra))

    fig = plt.figure()
    plt.plot(t, r2, c="r", lw=0.5, label="random r2")
    plt.title("random l r2")
    plt.xlabel("n passo")
    plt.ylabel("r2")
    plt.legend()
    plt.grid(True)
    plt.yscale('log')
    plt.xscale('log')
    figure.append(_fine(fig, "randomx2l2.png", mostra))

    fig = plt.figure()
    plt.plot(t, r2, c="b", lw=0.5, label="random r2")
    plt.title("random l r2")
    plt.xlabel("n passo")
    plt.ylabel("r2")
    plt.legend()
    plt.grid(True)
    figure.append(_fine(fig, "randomx22.png", mostra))
    return figure


# ---------------------------------------------------------------- orbite (eser4/orbite.py, orbiteo.py)

def grafico_orbite(nome, nc=3, mostra=True):
    """traiettorie di nc corpi nel piano (x,y) da un file di nbody.h; marker '.' = inizio, 'x' = fine.
    nome: nome del file SENZA .txt (es. "RK4", "verlet", "cromer", "eulero"); salva Orbite_<nome>.png.
    Generalizza grafico_orbite3 (3 corpi) e grafico_orbite_N (N corpi); il limite degli assi
    e' calcolato su tutti i corpi (nell'originale solo sul corpo 0)"""
    t, x, v, dE = carica_orbite(f"{nome}.txt", nc)
    l = np.abs(x[:, :, :2]).max() * 1.1
    c = ["r", "b", "g", "y", "orange", "purple", "brown", "cyan", "pink"]
    fig = plt.figure()
    plt.title(nome)
    plt.xlabel("x(m)")
    plt.ylabel("y(m)")
    plt.xlim(-l, l)
    plt.ylim(-l, l)
    plt.axis('equal')
    plt.grid(True)
    for i in range(nc):
        xi, yi = x[i, :, 0], x[i, :, 1]
        col = c[i % len(c)]  # con piu' di 9 corpi i colori si ripetono (originale: errore di indice)
        plt.scatter([xi[0]], [yi[0]], color=col, marker=".", s=50, label=f"O{i}")
        plt.plot(xi, yi, color=col, lw=0.5, label=f"traiettoria O{i}")
        plt.scatter([xi[-1]], [yi[-1]], color=col, marker="x", s=50, label=f"O{i}")
    plt.legend()
    return _fine(fig, f"Orbite_{nome}.png", mostra)


# ---------------------------------------------------------------- confronto integratori (eser3, eser4)

_METODI = [("eulero", "m", "o", "eulero"), ("cromer", "b", "2", "cromer"),
           ("verlet", "r", "1", "verlet"), ("RK4", "y", "3", "RK4")]


def grafico_confronto_integratori(file=("eulero.txt", "cromer.txt", "verlet.txt", "RK4.txt"),
                                  titolo="Oscillatore", mostra=True):
    """3 figure (posizione, spazio delle fasi, energia) che confrontano piu' integratori sullo stesso problema.
    file: lista di file a 4 colonne (t, x, v, dE) scritti da EC/E/VER/RK4 (integratori.h); l'etichetta
    di ogni curva e' il nome del file senza .txt. Salva confronto_x.png, confronto_fase.png, confronto_E.png"""
    colori = ["m", "b", "r", "y", "g", "c", "orange", "purple"]
    marker = ["o", "2", "1", "3", "4", "s", "+", "x"]
    dati = []
    for nomef in file:
        dati.append((os.path.splitext(os.path.basename(nomef))[0],
                     np.loadtxt(nomef, usecols=(0, 1, 2, 3), unpack=True)))
    figure = []
    for nome_fig, titolo_fig, ex, ey, (ix, iy) in [
            ("confronto_x.png", "confronto posizione", "tempo(s)", "x", (0, 1)),
            ("confronto_fase.png", "confronto fase", "x", "v", (1, 2)),
            ("confronto_E.png", "confronto energia", "tempo(s)", "energia(dE/E0)", (0, 3))]:
        fig = plt.figure()
        plt.title(f"{titolo} - {titolo_fig}")
        plt.xlabel(ex)
        plt.ylabel(ey)
        plt.grid(True)
        for k, (etic, d) in enumerate(dati):
            plt.scatter(d[ix], d[iy], color=colori[k % len(colori)], marker=marker[k % len(marker)],
                        s=1, label=etic)
        plt.legend()
        figure.append(_fine(fig, nome_fig, mostra))
    return figure


def _pannello(ax, titolo, xlabel, ylabel, serie):
    """un pannello: serie = lista di (x, y, colore, marker, etichetta)"""
    ax.set_title(titolo)
    ax.set_xlabel(xlabel)
    ax.set_ylabel(ylabel)
    ax.grid(True)
    for x, y, col, mk, etic in serie:
        ax.plot(x, y, color=col, marker=mk, markersize=1, label=etic)
    ax.legend()


def grafico_confronto_2x3(sistemi=(("pendolo", "ps"), ("oscillatore", "oa")),
                          metodi=("verlet", "cromer", "RK4"), mostra=True):
    """figura 2x3: una riga per sistema, colonne = posizione(t), fase, energia, con piu' integratori.
    sistemi: coppie (nome nel titolo, suffisso del file); i file letti sono <metodo>_<suffisso>.txt
    (4 colonne t, x, v, dE; es. verlet_ps.txt). Salva confronto_completo.png.
    Corregge l'originale: le curve RK4 usavano i dati di Cromer e plot(..., s=1) non e' valido"""
    colori = {"eulero": ("m", "o"), "verlet": ("r", "1"), "cromer": ("b", "2"), "RK4": ("y", "3")}
    colori2 = {"eulero": ("c", "s"), "verlet": ("g", "3"), "cromer": ("y", "4"), "RK4": ("c", "s")}
    fig, axs = plt.subplots(len(sistemi), 3, figsize=(15, 5 * len(sistemi)), squeeze=False)
    for r, (nome, suff) in enumerate(sistemi):
        tab = {m: np.loadtxt(f"{m}_{suff}.txt", usecols=(0, 1, 2, 3), unpack=True) for m in metodi}
        pal = colori if r == 0 else colori2
        def serie(ix, iy):
            return [(tab[m][ix], tab[m][iy], pal[m][0], pal[m][1], f"{m}_{nome}") for m in metodi]
        _pannello(axs[r, 0], f"{nome.capitalize()} - confronto angolo", "tempo(s)", "theta(rad)", serie(0, 1))
        _pannello(axs[r, 1], f"{nome.capitalize()} - confronto fase", "theta(rad)", "omega(rad/s)", serie(1, 2))
        _pannello(axs[r, 2], f"{nome.capitalize()} - confronto energia", "tempo(s)", "energia(dE/E0)", serie(0, 3))
    plt.tight_layout()
    return _fine(fig, "confronto_completo.png", mostra)


def grafico_k_dt(metodi=(("eulero", "E"), ("cromer", "C")), lista_k=(1, 5, 10),
                 lista_dt_str=("10", "05", "01"), cartella_dati="output_dati",
                 cartella_grafici="output_grafici", mostra=False):
    """per ogni metodo: 3 grafici (traiettoria, energia, fasi) con k fisso al variare di dt, e 3 con dt fisso
    al variare di k (eser1/GOgrafico.py). Legge <cartella_dati>/<metodo>Dati_<dt>_<kk>.txt (t, x, v, E) e
    salva i png in cartella_grafici (<prefisso><grandezza>_<dt o k>_<altro>.png). Restituisce il numero di png salvati"""
    colori = ["r", "b", "g"]
    creazione_cartelle(cartella_dati, cartella_grafici)
    lista_dt_val = [float(f"0.{s}") if len(s) == 2 else float(s) for s in lista_dt_str]
    str_dt_multipli = "-".join(lista_dt_str)
    str_k_multipli = "-".join([f"{k:02d}" for k in lista_k])
    salvati = 0
    grandezze = [("traiettoria", "Traiettoria", "Tempo (s)", "Posizione (m)", "x", "t", "x"),
                 ("energia", "Energia", "Tempo (s)", "Energia relativa (E-E0)/E0", "e", "t", "E"),
                 ("fasi", "Spazio delle fasi", "Posizione (m)", "Velocità (m/s)", "f", "x", "v")]
    for metodo_nome, prefisso in metodi:
        print(f"--- Generazione grafici per {metodo_nome.upper()} (Prefisso '{prefisso}') ---")
        # parte 1: k fisso, dt variabile; parte 2: dt fisso, k variabile
        casi = [("k", k, [(f"{metodo_nome}Dati_{dt}_{k:02d}.txt", f"dt = {v:.2f}") for dt, v in zip(lista_dt_str, lista_dt_val)],
                 f"{str_dt_multipli}_{k:02d}") for k in lista_k]
        casi += [("dt", dt, [(f"{metodo_nome}Dati_{dt}_{k:02d}.txt", f"k = {k}") for k in lista_k],
                  f"{dt}_{str_k_multipli}") for dt in lista_dt_str]
        for tipo, fisso, righe, suffisso in casi:
            dati = [(carica_dati(nf, cartella_dati), et) for nf, et in righe]
            for chiave, tit, xl, yl, pre, cx, cy in grandezze:
                fig = plt.figure()
                plt.title(f"{metodo_nome.capitalize()} - {tit} ({tipo} = {fisso})")
                plt.xlabel(xl)
                plt.ylabel(yl)
                plt.grid(True)
                for i, ((t, x, v, E), et) in enumerate(dati):
                    s = {"t": t, "x": x, "v": v, "E": E}
                    plt.plot(s[cx], s[cy], color=colori[i % len(colori)], lw=0.8, label=et)
                plt.legend()
                fig.savefig(os.path.join(cartella_grafici, f"{prefisso}{chiave}_{suffisso}.png"))
                salvati += 1
                if mostra:
                    plt.show()
                else:
                    plt.close(fig)
    return salvati


# ---------------------------------------------------------------- percolazione (eser7/gp.py)

def grafico_S_pc(file="pc.txt", mostra=True):
    """S(p) con stima di pc dal massimo. file: 2 colonne (p, S), come scritto dal programma di percolazione.
    Stampa e restituisce (pc, S_max); salva S(p).png (prima di show: nell'originale il file era vuoto)"""
    p, S = np.loadtxt(file, unpack=True)
    pc = p[np.argmax(S)]
    S_max = S[np.argmax(S)]
    print(f"pc stimato = {pc:.4f} (S_max = {S_max:.2f})")
    fig = plt.figure()
    plt.plot(p, S, "o", markersize=2)
    plt.axvline(pc, color="green", linestyle="-", label=f"pc stimato ({pc:.4f})")
    plt.xlabel("p")
    plt.ylabel("S(p)")
    plt.legend()
    plt.grid(True)
    _fine(fig, "S(p).png", mostra)
    return pc, S_max
