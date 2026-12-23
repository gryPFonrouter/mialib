"""prove delle funzioni aggiunte: dati costruiti con valori noti; il dato alterato deve dare un altro risultato"""
import os, sys, tempfile, warnings
sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
warnings.simplefilter("ignore")
import matplotlib
matplotlib.use("Agg")
import numpy as np

esiti = []


def prova(nome, cond):
    esiti.append(bool(cond))
    if not cond:
        print("FALLITA", nome)


os.chdir(tempfile.mkdtemp())
from mialib.eser7 import fss

# ---- blocco 1: dati di scaling con pc=0.5927, a=-0.3, gamma/nu=1.79, beta/nu=0.104, df=1.896
L = np.array([16., 32, 64, 128])
pc = 0.5927 - 0.3 * L ** -0.75
d = np.c_[L, pc, np.full(4, 1e-3), pc, L, 2 * L ** 1.79, L ** -0.104, 3 * L ** 1.896]
np.savetxt("pc_fit.txt", d)
r = fss.analisi_fss(mostra=False)
prova("pc_inf", abs(r["pc_inf"] - 0.5927) < 1e-8)
prova("gamma_nu", abs(r["gamma_nu"] - 1.79) < 1e-8)
prova("beta_nu", abs(r["beta_nu"] - 0.104) < 1e-8)
prova("df", abs(r["df"] - 1.896) < 1e-8)
d[3, 1] += 0.05
np.savetxt("pc_fit.txt", d)
prova("pc alterato", abs(fss.analisi_fss(mostra=False)["pc_inf"] - 0.5927) > 0.01)
s = np.geomspace(2, 400, 12)
ns = 0.1 * s ** -2.055
np.savetxt("ns_pc.txt", np.c_[s, ns, ns * 0.05])
prova("tau", abs(fss.fit_tau(mostra=False)[0] - 2.055) < 1e-6)
prova("tau alterato", abs(fss.fit_tau(mostra=False, smax=20)[0] - 2.5) > 0.1)
curve = []
for Lv in (16, 32, 64):
    p = np.linspace(0.45, 0.75, 121)
    x = (p - 0.59) * Lv ** 0.75
    curve.append((Lv, p, Lv ** 1.79 * np.exp(-x ** 2)))
b = fss.bootstrap_collapse(curve, 0.585, 1.3, 1.75, n=20)
prova("collapse pc", abs(b["pc"] - 0.59) < 0.005)
prova("collapse gnu", abs(b["gamma_nu"] - 1.79) < 0.05)

# ---- blocco 2: laboratorio
from mialib.termo import lab
m, e, chi2, nd, pv = lab.combina([10, 12], [1, 1])
prova("combina", abs(m - 11) < 1e-12 and abs(chi2 - 2) < 1e-12 and abs(e - 1) < 1e-12 and nd == 1)
prova("combina alterato", abs(lab.combina([10, 12], [1, 2])[0] - 11) > 0.5)
mu, sd = lab.monte_carlo(lambda a, b: a + b, [1, 2], [0.3, 0.4], N=200000)
prova("monte_carlo", abs(mu - 3) < 0.01 and abs(sd - 0.5) < 0.01)
prova("monte_carlo dict", abs(lab.monte_carlo(lambda v: 2 * v["a"], {"a": 1}, {"a": 0.1})[1] - 0.2) < 0.005)
prova("fmt", lab.fmt(3.14159, 0.0123) == "3.142 ± 0.012")
prova("fmt grande", lab.fmt(12345, 230) == "12340 ± 230")
prova("fmt riporto", lab.fmt(1.0, 0.0996) == "1.00 ± 0.10")
dati = np.round(np.random.default_rng(1).normal(5, 0.3, 500) / 0.05) * 0.05
prova("passo", abs(lab.passo_quantizzazione(dati)[0] - 0.05) < 1e-6)
prova("passo alterato", abs(lab.passo_quantizzazione(dati * 2)[0] - 0.05) > 0.01)
t = np.linspace(0, 100, 400)
y = 1.4 + 2 * np.exp(-t / 8) + 0.001 * t
y += np.random.default_rng(2).normal(0, 0.002, len(t))
yi, es, sy = lab.fit_asintoto(t, y)
prova("asintoto", abs(yi - 1.4) < 0.01 and es < 0.01 and sy < 0.01)
prova("asintoto alterato", abs(lab.fit_asintoto(t, y + 0.5)[0] - 1.4) > 0.4)
prova("latex", lab.righe_latex([1, 2], ([3.14159, 2.0], [0.012, 0.5]))[0] == r"$1$ & $3.142 \pm 0.012$ \\")

print(f"{sum(esiti)}/{len(esiti)} prove riuscite")
sys.exit(not all(esiti))
