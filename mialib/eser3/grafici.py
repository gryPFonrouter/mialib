"""
mialib.eser3.grafici - confronto tra integratori e tra sistemi (eser3, eser4).
"""
import os
import numpy as np
import matplotlib.pyplot as plt
from .._util import _fine

__all__ = [
    "grafico_confronto_integratori",
    "grafico_confronto_2x3",
]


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
