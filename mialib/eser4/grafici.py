"""
mialib.eser4.grafici - orbite dei corpi (eser4/orbite.py, orbiteo.py).
"""
import numpy as np
import matplotlib.pyplot as plt
from .._util import _fine

__all__ = [
    "carica_orbite",
    "grafico_orbite",
]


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
