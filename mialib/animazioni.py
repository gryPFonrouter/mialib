"""
mialib.animazioni - animazioni e immagini dei file scritti dai programmi C (eser6 gas, eser7 cluster, eser8 Life).

Come in mialib.grafici: gli argomenti hanno come valori predefiniti i nomi dei file della libreria C;
mostra=True apre la finestra (come i miei script), mostra=False salva soltanto. Le funzioni restituiscono
l'oggetto utile (matrice, figura, numero di frame) cosi' si possono anche provare senza schermo.
"""
import os
import time
import numpy as np
import matplotlib.pyplot as plt

__all__ = [
    "carica_gasret", "anima_gas",
    "carica_cluster", "colora_cluster", "cluster_percolanti", "anima_cluster", "riepilogo_cluster",
    "carica_life", "render_life", "render_life_3d", "anima_life", "anima_life_3d",
    "leggi_life_bin", "life_gif",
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


def anima_cluster(file="cluster.txt", pausa=0.1, mostra=True):
    """mostra (frame per frame) i cluster del file: colori casuali, percolanti in rosso, etichette e griglia se L<=20.
    Stampa il riepilogo dell'ultimo frame e salva configurazioni.png. Restituisce la figura"""
    t0 = time.perf_counter()
    frames, (p, Pperc, chi) = carica_cluster(file)
    n_frames, L = frames.shape[0], frames.shape[1]
    rng = np.random.default_rng(1)
    colori = 0.35 + 0.55 * rng.random((max(frames.max(), 0) + 1, 3))
    colori[:, 0] *= 0.5
    t1 = time.perf_counter()
    print(f"T = {t1 - t0:.3f} s")
    fig, ax = plt.subplots(figsize=(4.6, 5.0))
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
    fig.tight_layout()
    fig.savefig("configurazioni.png", dpi=150)
    if mostra:
        plt.show()
    return fig


# ---------------------------------------------------------------- Game of Life (eser8/glife*.py)

def carica_life(file="life.txt", D=2):
    """legge life.txt (scritto con life_scrivi_frame, lifed.h): L^(D-1) righe di L valori per frame, i frame
    alternano 'stato' e 'cambi cumulativi'. Restituisce (stati, cambi), ciascuno con forma (n, L, ..., L)"""
    data = np.loadtxt(file, ndmin=2, dtype=np.int32)
    L = data.shape[1]
    frames = data.reshape((-1,) + (L,) * D)
    return frames[0::2], frames[1::2]


def render_life(st, ch, prev):
    """colora un frame 2D: cambi cumulativi equalizzati (inferno), celle vive in ciano, appena nate in bianco.
    st = stato (0/1), ch = cambi cumulativi, prev = stato precedente. Restituisce un'immagine (L,L,3)"""
    cnt = np.bincount(ch.ravel())
    h = (np.cumsum(cnt) - cnt[0])[ch]
    rgb = plt.cm.inferno(h / max(1, h.max()))[..., :3]
    rgb[st == 1] = [0.0, 0.85, 1.0]
    rgb[(st == 1) & (st != prev)] = [1, 1, 1]
    return rgb


def anima_life(file="life.txt", pausa=0.001, mostra=True):
    """anima life.txt 2D (render_life, sfondo scuro) e salva l'ultimo frame in life_stop.png.
    Restituisce il numero di frame"""
    s, c = carica_life(file, 2)
    with plt.style.context("dark_background"):
        fig = plt.figure()
        for t in range(len(s)):
            plt.cla()
            plt.imshow(render_life(s[t], c[t], s[max(0, t - 1)]), interpolation="nearest")
            plt.axis("off")
            if mostra:
                plt.pause(pausa)
        plt.cla()
        plt.imshow(render_life(s[-1], c[-1], s[max(0, len(s) - 2)]), interpolation="nearest")
        plt.axis("off")
        fig.savefig("life_stop.png", bbox_inches="tight", pad_inches=0)
        if mostra:
            plt.show()
    return len(s)


def render_life_3d(ax, st, ch, prev):
    """disegna un frame 3D con voxel: scia dei cambi (inferno semitrasparente), vive in ciano, nate in bianco.
    ax: assi 3D (projection="3d"); st, ch, prev: come in render_life ma cubi (L,L,L)"""
    L = st.shape[0]
    ax.cla()
    cnt = np.bincount(ch.ravel())
    h = (np.cumsum(cnt) - cnt[0])[ch]
    h_norm = h / max(1, h.max())
    rgba = np.zeros((L, L, L, 4), dtype=float)
    edges = np.zeros((L, L, L, 4), dtype=float)
    trail = (st == 0) & (ch > 0)
    rgba[trail] = plt.cm.inferno(h_norm[trail])
    rgba[trail, 3] = 0.06 + 0.18 * h_norm[trail]
    alive = (st == 1)
    rgba[alive] = [0.0, 0.85, 1.0, 0.85]
    edges[alive] = [0.0, 0.2, 0.3, 0.35]
    born = (st == 1) & (st != prev)
    rgba[born] = [1.0, 1.0, 1.0, 0.95]
    edges[born] = [0.6, 0.9, 1.0, 0.5]
    ax.voxels(alive | trail, facecolors=rgba, edgecolors=edges, linewidth=0.4)
    ax.set_xlim(0, L)
    ax.set_ylim(0, L)
    ax.set_zlim(0, L)
    ax.set_box_aspect([1, 1, 1])
    ax.set_axis_off()


def anima_life_3d(file="life.txt", pausa=0.05, mostra=True):
    """anima life.txt 3D con render_life_3d e salva l'ultimo frame in life_stop_3d.png. Restituisce il numero di frame"""
    s, c = carica_life(file, 3)
    with plt.style.context("dark_background"):
        fig = plt.figure(figsize=(8, 8))
        ax = fig.add_subplot(111, projection="3d")
        fig.patch.set_facecolor("black")
        ax.set_facecolor("black")
        for t in range(len(s)):
            render_life_3d(ax, s[t], c[t], s[max(0, t - 1)])
            ax.set_title(f"Step {t}", color="white", fontsize=12)
            if mostra:
                plt.pause(pausa)
        render_life_3d(ax, s[-1], c[-1], s[max(0, len(s) - 2)])
        fig.savefig("life_stop_3d.png", bbox_inches="tight", pad_inches=0, facecolor="black")
        if mostra:
            plt.show()
    return len(s)


def leggi_life_bin(file="life.bin"):
    """legge life.bin: intestazione di 3 int32 (L, D, w); poi i frame: bitmap impacchettata (w=0) o int32 (w=1).
    Restituisce (frames, L, D, w) con frames di forma (n,)+(L,)*D"""
    with open(file, "rb") as f:
        hdr = np.fromfile(f, dtype=np.int32, count=3)
        if len(hdr) < 3:
            raise RuntimeError(f"File {file} vuoto o incompleto")
        L, D, w = map(int, hdr)
        N = L ** D
        frame_bytes = (N + 7) // 8 if w == 0 else N * 4
        resto = f.read()
    n = len(resto) // frame_bytes
    out = []
    for i in range(n):
        raw = resto[i * frame_bytes:(i + 1) * frame_bytes]
        if w == 0:
            g = np.unpackbits(np.frombuffer(raw, dtype=np.uint8), bitorder="little")[:N].reshape((L,) * D)
        else:
            g = np.frombuffer(raw, dtype=np.int32).reshape((L,) * D)
        out.append(g)
    return np.array(out), L, D, w


def life_gif(file="life.bin", gif="life.gif", step=1, scale=2, delay=20):
    """crea una GIF animata da life.bin (palette 'inferno'); se D>2 usa la fetta centrale.
    step: 1 = tutti i frame; scale: ingrandimento dei pixel; delay: millisecondi per frame.
    Salva anche life_stop.png (ultimo frame). Richiede Pillow. Restituisce il numero di frame della GIF"""
    from PIL import Image
    t = np.linspace(0, 1, 256)
    lut = np.stack([
        np.clip(255 * (1.6 * t - 0.15 * np.sin(np.pi * t)), 0, 255),
        np.clip(255 * (t ** 1.6), 0, 255),
        np.clip(255 * (0.55 * np.sin(np.pi * t) + 0.65 * (t ** 3)), 0, 255),
    ], axis=1).astype(np.uint8)
    palette = lut.flatten().tolist()
    fr, L, D, w = leggi_life_bin(file)
    def fetta(g):
        while g.ndim > 2:
            g = g[L // 2]
        return g
    total = len(fr)
    vmax = 1 if w == 0 else max(1, int(fetta(fr[-1]).max()))
    indici = list(range(0, total, step))
    if indici[-1] != total - 1:
        indici.append(total - 1)
    immagini = []
    for i in indici:
        sl = fetta(fr[i])
        idx_map = (sl * 255).astype(np.uint8) if w == 0 else (sl.astype(np.float32) * (255.0 / vmax)).astype(np.uint8)
        if scale > 1:
            idx_map = np.repeat(np.repeat(idx_map, scale, axis=0), scale, axis=1)
        im = Image.fromarray(idx_map)
        im.putpalette(palette)
        immagini.append(im)
    immagini[0].save(gif, save_all=True, append_images=immagini[1:], duration=delay, loop=0, optimize=False)
    immagini[-1].save("life_stop.png")
    print(f"Pronto: {gif} contiene tutti i {len(immagini)} frame in sequenza.")
    return len(immagini)
