"""
mialib.eser7.fss - finite-size scaling della percolazione (dal mio script di analisi): pc(inf), beta/nu, d_f,
esponente di Fisher tau e incertezze del data collapse con il bootstrap.
"""
import numpy as np
import matplotlib.pyplot as plt
from .._util import _fine
from .percolazione import dispersione_collapse_S, nelder_mead

__all__ = ["analisi_fss", "fit_tau", "bootstrap_collapse"]

_NU = {2: 4.0 / 3.0, 3: 0.8765, 4: 0.689, 5: 0.571}


def analisi_fss(file="pc_fit.txt", D=2, nu=None, mostra=True):
    """file: colonne L, pc_sem, err_pc [, pc_m, S_maxm, Sm_max, P_inf, M_inf] (almeno 3 valori di L).
    Fit pc(L) = pc(inf) + a L^(-1/nu); con le colonne in piu' anche gamma/nu, beta/nu e d_f.
    Restituisce un dizionario; salva pc_fit.png."""
    d = np.loadtxt(file, ndmin=2)
    if d.shape[0] < 3 or d.shape[1] < 3:
        raise ValueError("servono almeno 3 righe (valori di L) e 3 colonne (L, pc, errore)")
    nu = nu or _NU.get(D, 0.5)
    L, pc, err = d[:, 0], d[:, 1], d[:, 2]
    x = L ** (-1.0 / nu)
    w = 1.0 / np.where(err > 0, err, 1.0)
    (a, pc_inf), cov = np.polyfit(x, pc, 1, w=w, cov="unscaled")
    chi2_rid = np.sum(((pc - (a * x + pc_inf)) * w) ** 2) / (len(L) - 2)
    r = dict(pc_inf=float(pc_inf), err_pc_inf=float(np.sqrt(cov[1, 1] * max(chi2_rid, 1.0))),
             a=float(a), chi2_rid=float(chi2_rid), nu=nu)
    for nome, col, segno in (("gamma_nu", 5, 1), ("beta_nu", 6, -1), ("df", 7, 1)):
        if d.shape[1] > col and np.all(d[:, col] > 0):
            (m, _), c = np.polyfit(np.log(L), np.log(d[:, col]), 1, cov="unscaled")
            res = np.log(d[:, col]) - np.polyval((m, _), np.log(L))
            r[nome] = float(segno * m)
            r["err_" + nome] = float(np.sqrt(c[0, 0] * np.sum(res ** 2) / (len(L) - 2)))
    for k, v in r.items():
        if not k.startswith("err_"):
            print(f"{k} = {v:.6g}" + (f" +/- {r['err_' + k]:.2g}" if "err_" + k in r else ""))
    fig = plt.figure(figsize=(7, 4.5))
    xf = np.linspace(0.0, x.max() * 1.08, 200)
    plt.errorbar(x, pc, yerr=err, fmt="o", capsize=3, label="pc(L)")
    plt.plot(xf, a * xf + pc_inf, "--", color="orange", label=f"pc(inf) = {pc_inf:.5f} ± {r['err_pc_inf']:.5f}")
    plt.xlabel(rf"$L^{{-1/\nu}}$ ($\nu = {nu:.4f}$)")
    plt.ylabel(r"$p_c(L)$")
    plt.legend()
    plt.grid(True)
    _fine(fig, "pc_fit.png", mostra)
    return r


def fit_tau(file="ns_pc.txt", smin=5.0, smax=500.0, mostra=True):
    """n_s ~ s^(-tau) nell'intervallo [smin, smax]; file: colonne s, n_s, errore (come distribuzione_ns in C).
    Restituisce (tau, errore); salva ns_pc.png."""
    s, ns, err = np.loadtxt(file, unpack=True, ndmin=2)
    m = (s >= smin) & (s <= smax) & (ns > 0) & (err > 0)
    if m.sum() < 3:
        raise ValueError("servono almeno 3 bin con errore positivo nell'intervallo di fit")
    lx, ly, lw = np.log(s[m]), np.log(ns[m]), ns[m] / err[m]
    (p, c), cov = np.polyfit(lx, ly, 1, w=lw, cov="unscaled")
    chi2 = np.sum(((ly - (p * lx + c)) * lw) ** 2) / max(m.sum() - 2, 1)
    tau, etau = float(-p), float(np.sqrt(cov[0, 0] * max(chi2, 1.0)))
    print(f"tau = {tau:.4f} +/- {etau:.4f} (chi2 rid = {chi2:.2f})")
    fig = plt.figure(figsize=(7, 4.5))
    plt.errorbar(s, ns, yerr=err, fmt="o", markersize=3.5, capsize=2, label=r"$n_s$")
    plt.loglog(s, np.exp(c) * s ** (-tau), "--", color="orange", label=rf"$\tau = {tau:.3f}$")
    plt.axvspan(smin, smax, color="green", alpha=0.07)
    plt.xlabel("s")
    plt.ylabel(r"$n_s$")
    plt.legend()
    _fine(fig, "ns_pc.png", mostra)
    return tau, etau


def bootstrap_collapse(curve, pc, nu, gnu, n=200, seme=42):
    """curve: lista di (L, p, S) con p crescente (almeno 3 valori di L); pc, nu, gnu: stime di partenza.
    Ottimizza il data collapse di S e stima gli errori ripetendolo su curve estratte a caso con ripetizione.
    Restituisce un dizionario pc, nu, gamma_nu e i rispettivi err_."""
    if len(curve) < 3:
        raise ValueError("servono almeno 3 valori di L")
    lista = [(float(L), np.asarray(p, float), np.asarray(S, float), None, None) for L, p, S in curve]
    p0 = np.array([pc, nu, gnu], float)
    passi = np.array([max(abs(pc) * 0.015, 0.002), nu * 0.12, gnu * 0.12])

    def ottimo(cl, inizio, passo, it=350):
        return nelder_mead(lambda par: dispersione_collapse_S(par, cl, prior=p0), inizio, passo, max_iter=it)

    p1, _ = ottimo(lista, p0, passi)
    best, _ = ottimo(lista, p1, passi * 0.25)
    rng = np.random.default_rng(seme)
    campioni = []
    for _i in range(n * 5):
        if len(campioni) >= n:
            break
        idx = rng.integers(0, len(lista), size=len(lista))
        if len(set(idx.tolist())) < 2:
            continue
        pb, qb = ottimo([lista[i] for i in idx], best, passi * 0.3, 250)
        if qb < 1e8:
            campioni.append(pb)
    err = np.std(np.array(campioni), axis=0, ddof=1) if len(campioni) >= 5 else [float("nan")] * 3
    nomi = ("pc", "nu", "gamma_nu")
    r = {k: float(v) for k, v in zip(nomi, best)}
    r.update({"err_" + k: float(v) for k, v in zip(nomi, err)})
    return r
