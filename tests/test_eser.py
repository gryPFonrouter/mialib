"""
Prove di mialib.grafici, mialib.animazioni, mialib.benchmark (senza schermo: backend Agg).
Ogni controllo e' provato due volte: con il valore giusto deve passare, con uno alterato deve fallire.
Uso:  python3 tests/test_eser.py     (dalla cartella del repository)
"""
import os
import sys
import tempfile
import warnings

import matplotlib
matplotlib.use("Agg")
import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
warnings.simplefilter("ignore")
import mialib as m  # noqa: E402

ok = 0
tot = 0


def controllo(nome, condizione, alterata):
    """condizione deve essere True; alterata (stessa prova con un dato sbagliato) deve essere False"""
    global ok, tot
    tot += 1
    if condizione and not alterata:
        ok += 1
    else:
        print(f"  FALLITO: {nome}  (giusto={condizione}, alterato={alterata})")


def scrivi(nome, righe):
    with open(nome, "w") as f:
        f.write("\n".join(righe) + "\n")


def run():
    # ------------------------------------------------------------ carica_dati / cartelle
    os.makedirs("output_dati")
    scrivi("output_dati/a.txt", ["# commento", "", "0 1 2 3", "1 4 5 6", "2 7 8"])  # ultima riga a 3 colonne: ignorata
    t, x, v, E = m.carica_dati("a.txt")
    controllo("carica_dati: 2 righe valide", (t, x, v, E) == ([0.0, 1.0], [1.0, 4.0], [2.0, 5.0], [3.0, 6.0]),
              (t, x, v, E) == ([0.0, 1.0, 2.0], [1.0, 4.0, 7.0], [2.0, 5.0, 8.0], [3.0, 6.0, 9.0]))
    try:
        m.carica_dati("manca.txt")
        sollevato = False
    except FileNotFoundError:
        sollevato = True
    controllo("carica_dati: file mancante -> FileNotFoundError", sollevato, not sollevato)
    m.creazione_cartelle("nuova_d", "nuova_g")
    controllo("creazione_cartelle", os.path.isdir("nuova_d") and os.path.isdir("nuova_g"), os.path.isdir("nessuna"))

    # ------------------------------------------------------------ orbite (formato di nbody.h: nc righe per istante)
    T, nc = 50, 3
    righe = []
    for k in range(T):
        tt = 0.1 * k
        for i in range(nc):
            ang = tt + 2 * np.pi * i / nc
            righe.append(f"{tt:f} \t {np.cos(ang):f} \t {np.sin(ang):f} \t {-np.sin(ang):f} \t {np.cos(ang):f} \t {1e-3 * k:f}")
    scrivi("orb.txt", righe)
    tt, xx, vv, dE = m.carica_orbite("orb.txt", nc)
    controllo("carica_orbite: forme", xx.shape == (nc, T, 2) and vv.shape == (nc, T, 2) and tt.shape == (T,),
              xx.shape == (T, nc, 2))
    controllo("carica_orbite: corpo 1 all'istante 7", abs(xx[1, 7, 0] - np.cos(0.7 + 2 * np.pi / 3)) < 1e-6,
              abs(xx[1, 7, 0] - np.cos(0.7)) < 1e-6)
    controllo("carica_orbite: dE", abs(dE[10] - 0.01) < 1e-9, abs(dE[10] - 0.02) < 1e-9)
    try:
        m.carica_orbite("orb.txt", 7)
        sollevato = False
    except ValueError:
        sollevato = True
    controllo("carica_orbite: nc sbagliato -> ValueError", sollevato, not sollevato)
    fig = m.grafico_orbite("orb", nc, mostra=False)
    ax = fig.axes[0]
    controllo("grafico_orbite: 3 traiettorie e png salvato", len(ax.lines) == nc and os.path.exists("Orbite_orb.png"),
              len(ax.lines) == nc + 1)
    # piu' di 9 corpi: l'originale andava fuori indice
    righe = []
    for k in range(5):
        for i in range(12):
            righe.append(f"{k:f} {i + k:f} {i - k:f} 0 0 0")
    scrivi("molti.txt", righe)
    fig = m.grafico_orbite("molti", 12, mostra=False)
    controllo("grafico_orbite: 12 corpi (colori ripetuti)", len(fig.axes[0].lines) == 12, len(fig.axes[0].lines) == 9)

    # ------------------------------------------------------------ random walk
    n = 40
    tvals = np.arange(1, n + 1)
    scrivi("random_walk.txt", [f"{k} \t {k * 0.5:f} \t {k * k:f}" for k in tvals])
    figs = m.grafico_random_walk_1D(mostra=False)
    y0 = figs[0].axes[0].lines[0].get_ydata()
    controllo("random_walk_1D: 2 figure, x(t) = dati", len(figs) == 2 and np.allclose(y0, tvals * 0.5) and os.path.exists("randomx2.png"),
              np.allclose(y0, tvals))
    controllo("random_walk_1D: x^2 in scala log", figs[1].axes[0].get_yscale() == "log", figs[0].axes[0].get_yscale() == "log")
    scrivi("random_walk2.txt", [f"{k} \t {k * 0.1:f} \t {-k * 0.1:f} \t {2 * k:f}" for k in tvals])
    figs = m.grafico_random_walk_2D(mostra=False)
    sq = figs[0].axes[0].lines[2].get_ydata()
    controllo("random_walk_2D: 3 figure e curva sqrt(t)", len(figs) == 3 and np.allclose(sq, np.sqrt(tvals)),
              np.allclose(sq, tvals))
    controllo("random_walk_2D: <r^2> log-log e poi lineare",
              figs[1].axes[0].get_xscale() == "log" and figs[1].axes[0].get_yscale() == "log" and figs[2].axes[0].get_yscale() == "linear",
              figs[2].axes[0].get_yscale() == "log")

    # ------------------------------------------------------------ S(p) e pc
    p = np.linspace(0.5, 0.7, 21)
    S = 10 - 1000 * (p - 0.6) ** 2
    scrivi("pc.txt", [f"{a:f} {b:f}" for a, b in zip(p, S)])
    pc, Smax = m.grafico_S_pc(mostra=False)
    controllo("grafico_S_pc: pc = 0.6", abs(pc - 0.6) < 1e-6 and abs(Smax - 10) < 1e-5 and os.path.exists("S(p).png"),
              abs(pc - 0.65) < 1e-6)

    # ------------------------------------------------------------ confronto integratori
    tv = np.linspace(0, 10, 200)
    for nome, fase in [("eulero", 0.0), ("cromer", 0.1), ("verlet", 0.2), ("RK4", 0.3)]:
        for suff in ("ps", "oa"):
            scrivi(f"{nome}_{suff}.txt", [f"{a:f} {np.cos(a + fase):f} {-np.sin(a + fase):f} {fase * 1e-3:f}" for a in tv])
    files = ("eulero_ps.txt", "cromer_ps.txt", "verlet_ps.txt", "RK4_ps.txt")
    figs = m.grafico_confronto_integratori(files, mostra=False)
    controllo("confronto_integratori: 3 figure, 4 curve ciascuna", len(figs) == 3 and all(len(f.axes[0].collections) == 4 for f in figs),
              all(len(f.axes[0].collections) == 3 for f in figs))
    fig = m.grafico_confronto_2x3(mostra=False)
    righe_rk4 = [ln for ln in fig.axes[0].lines if ln.get_label() == "RK4_pendolo"][0].get_ydata()
    righe_cromer = [ln for ln in fig.axes[0].lines if ln.get_label() == "cromer_pendolo"][0].get_ydata()
    controllo("confronto_2x3: 6 pannelli; RK4 usa i dati di RK4 (non di Cromer)",
              len(fig.axes) == 6 and np.allclose(righe_rk4, np.cos(tv + 0.3), atol=1e-5),
              np.allclose(righe_rk4, righe_cromer, atol=1e-5))

    # ------------------------------------------------------------ k e dt (eser1)
    os.makedirs("output_grafici", exist_ok=True)
    for metodo in ("eulero", "cromer"):
        for dt in ("10", "05", "01"):
            for k in (1, 5, 10):
                scrivi(f"output_dati/{metodo}Dati_{dt}_{k:02d}.txt", [f"{a:f} {np.cos(a * k):f} {-np.sin(a):f} {1e-3 * a:f}" for a in tv[:20]])
    nsalvati = m.grafico_k_dt()
    controllo("grafico_k_dt: 36 grafici come l'originale", nsalvati == 36 and len(os.listdir("output_grafici")) == 36,
              nsalvati == 18)
    controllo("grafico_k_dt: nome file atteso (k fisso, dt variabile)", os.path.exists("output_grafici/Eenergia_10-05-01_10.png"),
              os.path.exists("output_grafici/Xenergia.png"))

    # ------------------------------------------------------------ gas
    N, D, nf = 7, 2, 4
    rng = np.random.default_rng(0)
    pos = rng.integers(0, 10, size=(nf, D, N))
    with open("gasret.txt", "w") as f:
        for fr in pos:
            for r in fr:
                f.write("".join(f"{v} \t" for v in r) + "\n")
            f.write("\n")
    g = m.carica_gasret("gasret.txt", 2)
    controllo("carica_gasret: forma e valori", g.shape == (nf, D, N) and np.array_equal(g, pos), g.shape == (D, nf, N))
    controllo("anima_gas: numero di frame", m.anima_gas(L=10, mostra=False) == nf, m.anima_gas(L=10, mostra=False) == nf + 1)

    # ------------------------------------------------------------ cluster
    conf = np.array([[1, 1, 0, 2, 0],
                     [0, 1, 0, 2, 0],
                     [0, 1, 1, 2, 3],
                     [4, 0, 0, 2, 0],
                     [4, 0, 5, 2, 0]])
    controllo("cluster_percolanti: solo la colonna 2 (etichetta 2)", m.cluster_percolanti(conf) == {2}, m.cluster_percolanti(conf) == {1})
    img = m.colora_cluster(conf)
    controllo("colora_cluster: vuoti bianchi, percolante rosso",
              np.allclose(img[0, 2], 1) and np.allclose(img[0, 3], (0.85, 0.1, 0.1)) and not np.allclose(img[0, 0], (0.85, 0.1, 0.1)),
              np.allclose(img[0, 0], (0.85, 0.1, 0.1)))
    conf2 = conf.copy()
    conf2[0, 4] = -1
    controllo("colora_cluster: -1 nero", np.allclose(m.colora_cluster(conf2)[0, 4], 0), np.allclose(m.colora_cluster(conf2)[0, 3], 0))
    ncl, taglie, perc = m.riepilogo_cluster(conf)
    controllo("riepilogo_cluster: 5 cluster, taglie, percolante", ncl == 5 and taglie == [5, 5, 1, 2, 1] and perc == {2},
              ncl == 4)
    with open("cluster.txt", "w") as f:
        f.write("# 0.6 1 3.5\n")
        for c in (conf, conf2):
            for r in c:
                f.write(" ".join(str(v) for v in r) + "\n")
    frames, (pp, Pp, chi) = m.carica_cluster("cluster.txt")
    controllo("carica_cluster: 2 frame, header letto", frames.shape == (2, 5, 5) and (pp, Pp, chi) == (0.6, 1.0, 3.5),
              frames.shape == (1, 5, 5))
    fig = m.anima_cluster(mostra=False)
    controllo("anima_cluster: salva configurazioni.png", os.path.exists("configurazioni.png"), os.path.exists("niente.png"))

    # ------------------------------------------------------------ Life
    L = 6
    st = np.zeros((4, L, L), dtype=int)
    st[:, 2, 1:4] = 1
    ch = np.cumsum(np.abs(np.diff(np.concatenate([st[:1], st]), axis=0)), axis=0) + 0
    with open("life.txt", "w") as f:
        for a, b in zip(st, ch):
            for fr in (a, b):
                for r in fr:
                    f.write("".join(f"{v} \t" for v in r) + "\n")
                f.write("\n")
    s, c = m.carica_life("life.txt", 2)
    controllo("carica_life: stati e cambi separati", s.shape == (4, L, L) and np.array_equal(s, st) and np.array_equal(c, ch), np.array_equal(c, st))
    rgb = m.render_life(s[1], c[1], s[0])
    controllo("render_life: viva ciano, nata (non presente) -> ancora ciano; forma",
              rgb.shape == (L, L, 3) and np.allclose(rgb[2, 2], (0, 0.85, 1.0)), np.allclose(rgb[0, 0], (0, 0.85, 1.0)))
    rgb = m.render_life(s[1], c[1], np.zeros((L, L), dtype=int))
    controllo("render_life: appena nata = bianca", np.allclose(rgb[2, 2], 1), np.allclose(rgb[0, 0], 1))
    controllo("anima_life: 4 frame e life_stop.png", m.anima_life(mostra=False) == 4 and os.path.exists("life_stop.png"),
              m.anima_life(mostra=False) == 3)
    L3 = 4
    s3 = np.zeros((3, L3, L3, L3), dtype=int)
    s3[:, 1, 1, 1] = 1
    c3 = np.ones_like(s3)
    with open("life3.txt", "w") as f:
        for a, b in zip(s3, c3):
            for fr in (a, b):
                for r in fr.reshape(-1, L3):
                    f.write("".join(f"{v} \t" for v in r) + "\n")
                f.write("\n")
    a3, b3 = m.carica_life("life3.txt", 3)
    controllo("carica_life 3D: forma (3,4,4,4)", a3.shape == (3, 4, 4, 4) and np.array_equal(a3, s3), a3.shape == (3, 4, 4))
    controllo("anima_life_3d: 3 frame", m.anima_life_3d("life3.txt", mostra=False) == 3 and os.path.exists("life_stop_3d.png"),
              m.anima_life_3d("life3.txt", mostra=False) == 2)

    # ------------------------------------------------------------ life.bin e GIF
    from PIL import Image
    for w in (0, 1):
        L, D, nfr = 5, 2, 6
        grid = rng.integers(0, 2, size=(nfr, L, L)).astype(np.int32)
        if w == 1:
            grid = rng.integers(0, 9, size=(nfr, L, L)).astype(np.int32)
        with open("life.bin", "wb") as f:
            np.array([L, D, w], dtype=np.int32).tofile(f)
            for g_ in grid:
                if w == 0:
                    np.packbits(g_.ravel().astype(np.uint8), bitorder="little").tofile(f)
                else:
                    g_.tofile(f)
        fr, L2, D2, w2 = m.leggi_life_bin("life.bin")
        controllo(f"leggi_life_bin (w={w}): header e frame", (L2, D2, w2) == (L, D, w) and np.array_equal(fr, grid),
                  np.array_equal(fr, 1 - grid))
        n_gif = m.life_gif("life.bin", "prova.gif", step=2, scale=2, delay=20)
        with Image.open("prova.gif") as im:
            nf_gif = im.n_frames
            lato = im.size
        controllo(f"life_gif (w={w}): frame 0,2,4 + ultimo (5) = 4, dimensione 10x10",
                  n_gif == 4 and nf_gif == 4 and lato == (10, 10), n_gif == 6)

    # ------------------------------------------------------------ benchmark
    t1 = m.benchmark_matrix(20)
    t2 = m.benchmark_math(1000)
    controllo("benchmark: tempi positivi", t1 > 0 and t2 > 0, t1 < 0)


with tempfile.TemporaryDirectory() as d:
    cwd = os.getcwd()
    os.chdir(d)
    try:
        run()
    finally:
        os.chdir(cwd)
print(f"\n{ok} su {tot} controlli superati")
sys.exit(0 if ok == tot else 1)
