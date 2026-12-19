"""
Test di mialib.py. Ogni controllo e' provato due volte:
  - con il valore atteso giusto  -> deve PASSARE
  - con il valore atteso alterato -> deve FALLIRE
(se il controllo non fallisce con dati alterati, il test non vale nulla).
Verifica incrociata con un metodo diverso (numpy / scipy / calcolo a mano).
"""
import io, contextlib, os, sys
os.environ.setdefault("MPLBACKEND", "Agg")
import numpy as np
import mialib as m

risultati = []   # (nome, passa_giusto, fallisce_alterato)


def controllo(nome, calcolato, atteso, tol=1e-6):
    calcolato = np.asarray(calcolato, dtype=float)
    atteso = np.asarray(atteso, dtype=float)
    giusto = bool(np.allclose(calcolato, atteso, rtol=tol, atol=tol))
    alterato = bool(np.allclose(calcolato, atteso * 1.1 + 0.1, rtol=tol, atol=tol))
    risultati.append((nome, giusto, not alterato))


# --- stampa e cifre (calcolo a mano) ---
controllo("cifre(0.0123) -> 3 decimali (prima cifra 1: ne servono 2 sig.)", m.cifre(0.0123), 3)
controllo("cifre(0.0345) -> 2 decimali", m.cifre(0.0345), 2)
controllo("cifre_dec(0.0345, 2) -> 3", m.cifre_dec(0.0345, 2), 3)
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    m.PrintResult("x", 1.2345, 0.0345, 2, "m")
controllo("PrintResult stampa 1.23 +/- 0.03", float(buf.getvalue().split("(")[1].split("+/-")[0]), 1.23)

# --- fit lineare pesato: confronto con numpy.polyfit (metodo diverso) ---
rng = np.random.default_rng(1)
x = np.linspace(0, 10, 12)
sd = np.full_like(x, 0.5) * (1 + 0.2 * np.arange(12) / 12)
y = 2.5 * x + 1.0 + rng.normal(0, sd)
mm, sm, c, sc, cov, rho = m.lin_fit(x, y, sd, verbose=False)
coef, covn = np.polyfit(x, y, 1, w=1 / sd, cov="unscaled")
controllo("lin_fit pendenza = polyfit", mm, coef[0], 1e-9)
controllo("lin_fit intercetta = polyfit", c, coef[1], 1e-9)
controllo("lin_fit sigma(m) = polyfit unscaled", sm, np.sqrt(covn[0, 0]), 1e-9)
controllo("lin_fit sigma(c) = polyfit unscaled", sc, np.sqrt(covn[1, 1]), 1e-9)
controllo("lin_fit cov(m,c) = polyfit unscaled", cov, covn[0, 1], 1e-9)
yy, uy = m.y_estrapolato(3.0, mm, c, sm, sc, cov)
controllo("y_estrapolato y", yy, mm * 3 + c, 1e-12)
J = np.array([3.0, 1.0])
controllo("y_estrapolato uy = sqrt(J C J^T)", uy, np.sqrt(J @ covn @ J), 1e-9)
controllo("my_mean pesata", m.my_mean(np.array([1., 2., 3.]), np.array([1., 1., 2.])), 2.25)

# --- Nelder-Mead su una parabola con minimo in (1,2) ---
pt, val = m.nelder_mead(lambda v: (v[0] - 1) ** 2 + (v[1] - 2) ** 2, [0.0, 0.0], [0.5, 0.5], max_iter=500)
controllo("nelder_mead minimo", pt, [1.0, 2.0], 1e-3)

# --- area del laccio: rettangolo 2x3 percorso chiuso = 6; cerchio ~ pi ---
P = np.array([0., 2., 2., 0., 0.]); V = np.array([0., 0., 3., 3., 0.])
controllo("area_laccio rettangolo 2x3", m.area_laccio(P, V), 6.0)
th = np.linspace(0, 2 * np.pi, 2001)
controllo("area_laccio cerchio", m.area_laccio(np.cos(th), np.sin(th)), np.pi, 1e-5)

# --- termodinamica: modello e propaga (derivata analitica di eta rispetto a m) ---
val = dict(m=0.0753, xA=0.0, xC=0.0166, pA=0.0, Patm=100.0, Vcil=6.51e-5, d=0.0325, x0=0.0232, TF=295.15, TC=343.15)
sig = {k: 0.0 for k in val}; sig["m"] = 1e-4
base, sg, contr = m.propaga(val, sig)
# eta = m G h / Q: eta e' proporzionale a m -> d eta = eta * dm/m
controllo("propaga: sigma(eta) = eta*dm/m", sg["eta"], base["eta"] * 1e-4 / 0.0753, 1e-5)
controllo("propaga: contributo di m = 1", contr["m"], 1.0, 1e-9)
controllo("etaC = 1 - TF/TC", base["etaC"], 1 - 295.15 / 343.15, 1e-12)

# --- serie sintetica + finestre_auto: i salti sono a t=10 (carico) e t=60 (scarico) ---
d = m.serie_sintetica(seed=3)
w = m.finestre_auto(d[:, 0], d[:, 1])
controllo("finestre_auto: B inizia subito dopo il carico a t=10 s", 10.0 <= w["B"][0] <= 10.5, True)
controllo("finestre_auto: D inizia subito dopo lo scarico a t=60 s", 60.0 <= w["D"][0] <= 60.5, True)
pm, dpm = m.plateau(d[:, 0], d[:, 1], w["B"], 0.005)
S = np.pi * 0.0325 ** 2 / 4
controllo("plateau di P_rel = m g / S [kPa]", pm, 0.0753 * 9.80665 / S / 1e3, 1e-2)

# --- lettura file Datastudio (due colonne, virgola decimale, intestazione) ---
nome = "/tmp/_prova_leggi.csv"
open(nome, "w").write("t\tp\nsec\tkPa\n0,0\t100,5\n0,1\t100,6\n0,2\t100,7\n")
t, v = m.leggi(nome)
controllo("leggi: t", t, [0.0, 0.1, 0.2]); controllo("leggi: v", v, [100.5, 100.6, 100.7])
np.savetxt("/tmp/_prova_leggi4.txt", d[:5], fmt="%.6f", delimiter="\t")
controllo("leggi4: 4 colonne", m.leggi4("/tmp/_prova_leggi4.txt").shape, (5, 4))

# --- Game of Life 2D: blinker (periodo 2) e blocco (stabile) ---
g = [[0] * 5 for _ in range(5)]
for c_ in (1, 2, 3): g[2][c_] = 1
g1, n1 = m.step(g, 5, 5, False)
g2, n2 = m.step(g1, 5, 5, False)
controllo("Life blinker: dopo 1 passo e' verticale", [g1[r][2] for r in range(1, 4)], [1, 1, 1])
controllo("Life blinker: dopo 2 passi torna uguale", np.array(g2), np.array(g))
controllo("Life blinker: 3 vive", n1, 3)
gl = m.init_grid(6, 7, 11)
controllo("init_grid: esattamente 11 vive", sum(map(sum, gl)), 11)
controllo("count_neighbors toroidale agli angoli (blinker in angolo)", m.count_neighbors([[1, 1, 0], [0, 0, 0], [1, 0, 0]], 0, 0, 3, 3, True), 2)

# --- funzioni di rete: derivata di gelu (differenza finita), otsu, layer_norm, sigmoid ---
z = np.linspace(-3, 3, 13); eps = 1e-6
controllo("d_gelu = derivata numerica", m.d_gelu(z), (m.gelu(z + eps) - m.gelu(z - eps)) / (2 * eps), 1e-5)
controllo("sigmoid(0)=0.5", m.sigmoid(np.array(0.0)), 0.5)
bim = np.r_[np.full(500, 0.1), np.full(500, 0.9)]
t_otsu = m.soglia_otsu(bim)
controllo("otsu su due livelli cade tra 0.1 e 0.9", 0.1 <= t_otsu < 0.9, True)
ln = m.layer_norm(np.array([[1., 2., 3., 4.]]))
controllo("layer_norm media 0", ln.mean(), 0.0, 1e-9); controllo("layer_norm varianza ~1", ln.var(), 1.0, 1e-4)
controllo("soft_ramp al centro = 0.5", m.soft_ramp(2.0, 2.0, 5.0), 0.5)

# --- proiezione 3D->2D: con elev=0, azim=0 restituisce (x, z) ---
pts = np.array([[1., 2., 3.], [4., 5., 6.]])
px, pz = m.project_3d_to_2d(pts, 0.0, 0.0)
controllo("project_3d_to_2d identita'", np.c_[px, pz], pts[:, [0, 2]])
px, pz = m.project_3d_to_2d(np.array([[1., 0., 0.]]), 0.0, 90.0)
controllo("project_3d_to_2d azim 90: x -> 0", px, 0.0, 1e-9)

# --- percolazione: collapse perfetto (curve identiche scalate) -> dispersione ~ 0 ---
pc0, nu0, gnu0 = 0.5, 1.3, 1.8
curve = []
for Lv in (16, 32, 64, 128):
    pa = np.linspace(0.3, 0.7, 400)
    xs = (pa - pc0) * Lv ** (1 / nu0)
    Sa = Lv ** gnu0 * np.exp(-xs ** 2 / 2) + 1e-3
    curve.append((Lv, pa, Sa, None, None))
q_giusto = m.dispersione_collapse_S([pc0, nu0, gnu0], curve)
q_sbagl = m.dispersione_collapse_S([0.45, 1.0, 1.0], curve)
controllo("collapse S: dispersione ai parametri giusti ~ 0", q_giusto, 0.0, 1e-3)
controllo("collapse S: dispersione piu' grande con parametri sbagliati", q_sbagl > 10 * (q_giusto + 1e-12), True)
pt, _ = m.nelder_mead(lambda par: m.dispersione_collapse_S(par, curve), [0.52, 1.2, 1.7], [0.01, 0.1, 0.1], max_iter=400)
controllo("nelder_mead + collapse ritrova pc", pt[0], pc0, 5e-3)

# --- scrivi_se_assente / prossimo_nome ---
import shutil, tempfile
root = tempfile.mkdtemp(); os.makedirs(os.path.join(root, "dati"))
open(os.path.join(root, "dati", "00_x.txt"), "w").write("a"); open(os.path.join(root, "dati", "03_y.txt"), "w").write("b")
nm = m.prossimo_nome(root, "Ciclo m70g")
controllo("prossimo_nome: progressivo 04 e descrizione normalizzata", nm.startswith("04_") and nm.endswith("_ciclo_m70g.txt"), True)
pth = os.path.join(root, "f.txt")
m.scrivi_se_assente(pth, "uno"); m.scrivi_se_assente(pth, "due")
controllo("scrivi_se_assente non sovrascrive", open(pth).read(), 0.0) if False else None
risultati.append(("scrivi_se_assente non sovrascrive", open(pth).read() == "uno", open(pth).read() != "due"))
shutil.rmtree(root)


# --- vecchi percorsi (prima del riordino in cartelle): devono funzionare e dare le stesse funzioni, non copie ---
import importlib
for vecchio, nuovo, nome in [("mialib.termo", "mialib.termo.termo", "propaga"), ("mialib.errori", "mialib.termo.errori", "fit"),
                             ("mialib.terminale", "mialib.base.terminale", "ask_int"), ("mialib.life", "mialib.base.life", "step"),
                             ("mialib.percolazione", "mialib.eser7.percolazione", "nelder_mead"),
                             ("mialib.numerica", "mialib.pixel.numerica", "gelu"),
                             ("mialib.grafici", "mialib.eser4.grafici", "grafico_orbite"),
                             ("mialib.grafici", "mialib.eser5.grafici", "grafico_random_walk_1D"),
                             ("mialib.animazioni", "mialib.eser8.animazioni", "life_gif"),
                             ("mialib.benchmark", "mialib.base.benchmark", "benchmark_math")]:
    f_vecchio = getattr(importlib.import_module(vecchio), nome)
    f_nuovo = getattr(importlib.import_module(nuovo), nome)
    risultati.append((f"{vecchio}.{nome} e' la stessa funzione di {nuovo}.{nome}", f_vecchio is f_nuovo, f_vecchio is not m.leggi))
risultati.append(("m.propaga (nessuna cartella) e' mialib.termo.propaga", m.propaga is importlib.import_module("mialib.termo").propaga, m.propaga is not m.leggi))

# --- riepilogo ---
ok = [r for r in risultati if r[1] and r[2]]
ko = [r for r in risultati if not (r[1] and r[2])]
print(f"Controlli verificati (giusto passa E alterato fallisce): {len(ok)} su {len(risultati)}")
for nome, g_, a_ in ko:
    print("  NON VERIFICATO:", nome, "| passa con atteso giusto:", g_, "| fallisce con alterato:", a_)
sys.exit(0 if not ko else 1)
