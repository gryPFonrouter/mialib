"""
mialib.eser7.animazioni - cluster di percolazione (eser7/gcluster_eser7f.py).
"""
import time
import numpy as np
import matplotlib.pyplot as plt

__all__ = [
    "carica_cluster",
    "cluster_percolanti",
    "colora_cluster",
    "riepilogo_cluster",
    "anima_cluster",
]


# ---------------------------------------------------------------- cluster (eser7/gcluster_eser7f.py)

def carica_cluster(file="cluster.txt"):
    """legge un file di cluster: L dalle colonne, un frame ogni L righe (etichette; 0 = sito vuoto).
    Una riga '# p Pperc chi' (scritta dal programma C) viene letta se c'e'.
    Restituisce (frames (n,L,L), (p, Pperc, chi)); la terna e' (None, None, None) se manca"""
    dati = np.loadtxt(file, dtype=int, ndmin=2)
    L = dati.shape[1]
    frames = dati.reshape(-1, L, L)
    p = Pperc = chi = None
    with open(file) as f:
        for riga in f:
            if riga.startswith("#"):
                p, Pperc, chi = (float(x) for x in riga[1:].split())
    return frames, (p, Pperc, chi)


def cluster_percolanti(conf):
    """insieme delle etichette dei cluster che toccano due bordi opposti (riga 0 = alto, colonna 0 = sinistra)"""
    def etichette(bordo):
        return set(bordo[bordo > 0].tolist())
    return (etichette(conf[:, 0]) & etichette(conf[:, -1])) | (etichette(conf[0, :]) & etichette(conf[-1, :]))


def colora_cluster(conf, colori=None):
    """immagine RGB (L,L,3): bianco i vuoti, colori casuali i cluster, rosso i percolanti, nero l'etichetta -1.
    colori: tabella (nmax+1, 3) di colori (se None ne crea una con seme 1: stessi colori a ogni chiamata)"""
    if colori is None:
        rng = np.random.default_rng(1)
        colori = 0.35 + 0.55 * rng.random((max(conf.max(), 0) + 1, 3))
        colori[:, 0] *= 0.5
    img = np.ones(conf.shape + (3,))
    occupati = conf > 0
    img[occupati] = colori[conf[occupati]]
    for c in cluster_percolanti(conf):
        img[conf == c] = (0.85, 0.1, 0.1)
    img[conf == -1] = (0.0, 0.0, 0.0)
    return img


def riepilogo_cluster(conf, nome="cluster"):
    """stampa e restituisce (numero di cluster, lista delle taglie, insieme dei percolanti) di una configurazione"""
    L = conf.shape[0]
    occupati = conf > 0
    ids, taglie = np.unique(conf[occupati], return_counts=True)
    percolanti = cluster_percolanti(conf)
    print(f"{nome}: L = {L}, {(conf != 0).sum()} siti occupati, {len(ids)} cluster")
    if len(ids) <= 20:
        print("   taglie (in ordine di etichetta):", " ".join(str(t) for t in taglie))
    else:
        print("   taglie dei 5 cluster piu' grandi:", " ".join(str(t) for t in np.sort(taglie)[::-1][:5]))
    if percolanti:
        print("   cluster percolanti:", " ".join(str(c) for c in sorted(percolanti)),
              "con taglie", " ".join(str(taglie[ids == c][0]) for c in sorted(percolanti)))
    else:
        print("   nessun cluster percolante")
    if (conf == -1).any():
        print("   ATTENZIONE: ci sono siti occupati con etichetta -1, mai raggiunti da esplora_cluster")
    return len(ids), taglie.tolist(), percolanti


def anima_cluster(file="cluster.txt", pausa=0.1, mostra=True, salva="configurazioni.png"):
    """mostra (frame per frame) i cluster del file: colori casuali, percolanti in rosso, etichette e griglia se L<=20.
    file puo' essere anche una lista di file: un riquadro per ciascuno, affiancati.
    Stampa il riepilogo dell'ultimo frame e salva la figura in `salva` (None = non salvare). Restituisce la figura"""
    files = [file] if isinstance(file, (str, bytes)) or hasattr(file, "__fspath__") else list(file)
    fig, axs = plt.subplots(1, len(files), figsize=(4.6 * len(files), 5.0), squeeze=False)
    for ax, nome in zip(axs[0], files):
        _anima_riquadro(ax, nome, pausa, mostra)
    fig.tight_layout()
    if salva:
        fig.savefig(salva, dpi=150)
    if mostra:
        plt.show()
    return fig


def _anima_riquadro(ax, file, pausa, mostra):
    t0 = time.perf_counter()
    frames, (p, Pperc, chi) = carica_cluster(file)
    n_frames, L = frames.shape[0], frames.shape[1]
    rng = np.random.default_rng(1)
    colori = 0.35 + 0.55 * rng.random((max(frames.max(), 0) + 1, 3))
    colori[:, 0] *= 0.5
    t1 = time.perf_counter()
    print(f"T = {t1 - t0:.3f} s")
    t2 = time.perf_counter()
    for t in range(n_frames):
        conf = frames[t]
        perc = cluster_percolanti(conf)
        ax.clear()
        ax.imshow(colora_cluster(conf, colori), interpolation="nearest")
        if L <= 20:
            for j in range(L):
                for i in range(L):
                    if conf[j, i] != 0:
                        ax.text(i, j, str(conf[j, i]), ha="center", va="center", fontsize=8)
            ax.set_xticks(np.arange(L))
            ax.set_yticks(np.arange(L))
            ax.set_xticks(np.arange(L + 1) - 0.5, minor=True)
            ax.set_yticks(np.arange(L + 1) - 0.5, minor=True)
            ax.grid(which="minor", color="gray", lw=0.5)
            ax.tick_params(which="minor", length=0)
        else:
            ax.set_xticks([])
            ax.set_yticks([])
        ax.set_xlabel("$i$")
        ax.set_ylabel("$j$")
        if p is not None:
            stato = "percola" if Pperc > 0 else "non percola"
            ax.set_title(f"$L = {L}$, $p = {p:g}$\nprogramma C: {stato}, $\\chi = {chi:g}$", fontsize=10)
        else:
            stato = "percola" if perc else "non percola"
            ax.set_title(f"$L = {L}$, $t = {t}/{n_frames - 1}$ ({stato})", fontsize=10)
        if mostra:
            plt.pause(pausa)
        t3 = time.perf_counter()
        print(f"(frame:{t + 1}) t = {t3 - t0:.3f} dt = {t3 - t2:.3f} s \n frame/s = {(t + 1) / max(t3 - t1, 1e-9):.3f}")
        t2 = time.perf_counter()
    riepilogo_cluster(frames[-1], file)
