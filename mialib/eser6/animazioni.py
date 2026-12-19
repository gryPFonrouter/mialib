"""
mialib.eser6.animazioni - animazione del gas reticolare (eser6/ggasret.py).
"""
import time
import numpy as np
import matplotlib.pyplot as plt

__all__ = [
    "carica_gasret",
    "anima_gas",
]


# ---------------------------------------------------------------- gas reticolare (eser6/ggasret.py)

def carica_gasret(file="gasret.txt", D=2):
    """legge il file di posizioni scritto da scrivi_posizioni (gas.h): per ogni istante D righe di N valori
    (una riga per coordinata) e una riga vuota. Restituisce un array (frame, D, N)"""
    data = np.loadtxt(file, ndmin=2)
    if data.shape[0] % D:
        raise ValueError(f"{file}: {data.shape[0]} righe non sono multiple di D={D}")
    return data.reshape(-1, D, data.shape[1])


def anima_gas(file="gasret.txt", L=100, mostra=True):
    """animazione del gas reticolare 2D: un quadratino colorato per particella (colore = indice).
    file: posizioni di gas.h con D=2; L: lato del reticolo (decide i limiti degli assi).
    Stampa il tempo e i frame/s come l'originale. Restituisce il numero di frame"""
    t0 = time.perf_counter()
    pos = carica_gasret(file, 2)
    n = pos.shape[2]
    plt.figure()
    t2 = time.perf_counter()
    for t in range(pos.shape[0]):
        plt.cla()
        plt.scatter(pos[t, 0], pos[t, 1], marker="s", c=range(n), cmap="rainbow")
        plt.xlim(-1, L)
        plt.ylim(-1, L)
        if mostra:
            plt.pause(0.001)
        t3 = time.perf_counter()
        print(f"(frame:{t + 1}) t = {t3 - t0:.3f} dt = {t3 - t2:.3f} s \n frame/s = {(t + 1) / max(t3 - t0, 1e-9):.3f}")
        t2 = time.perf_counter()
    if mostra:
        plt.show()
    return pos.shape[0]
