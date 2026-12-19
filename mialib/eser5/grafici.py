"""
mialib.eser5.grafici - random walk 1D e 2D (eser5/random_walk.py).
"""
import numpy as np
import matplotlib.pyplot as plt
from .._util import _fine

__all__ = [
    "grafico_random_walk_1D",
    "grafico_random_walk_2D",
]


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
