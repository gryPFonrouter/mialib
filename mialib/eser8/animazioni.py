"""
mialib.eser8.animazioni - Game of Life 2D/3D (eser8/glife*.py).
"""
import numpy as np
import matplotlib.pyplot as plt

__all__ = [
    "carica_life",
    "render_life",
    "anima_life",
    "render_life_3d",
    "anima_life_3d",
    "leggi_life_bin",
    "life_gif",
]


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
