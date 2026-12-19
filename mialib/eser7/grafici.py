"""
mialib.eser7.grafici - S(p) e stima di pc (eser7/gp.py).
"""
import numpy as np
import matplotlib.pyplot as plt
from .._util import _fine

__all__ = [
    "grafico_S_pc",
]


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
