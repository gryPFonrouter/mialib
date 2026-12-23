"""
mialib.termo.lab - funzioni di laboratorio ricavate dai miei script (PP4, PP5, misura di gamma).
Non richiedono my_lib_santanastasio.
"""
from math import floor, log10

import numpy as np

__all__ = ["combina", "monte_carlo", "fmt", "passo_quantizzazione", "fit_asintoto", "righe_latex"]


def combina(val, sig):
    """media pesata di misure con i loro errori. Restituisce (media, errore, chi2, ndof, p);
    se il chi2 ridotto supera 1 l'errore e' scalato di sqrt(chi2/ndof)."""
    from scipy import stats
    val, sig = np.asarray(val, float), np.asarray(sig, float)
    w = 1 / sig ** 2
    m = np.sum(val * w) / np.sum(w)
    e = 1 / np.sqrt(np.sum(w))
    chi2, ndof = np.sum(w * (val - m) ** 2), len(val) - 1
    p = stats.chi2.sf(chi2, ndof) if ndof > 0 else float("nan")
    if ndof > 0 and chi2 / ndof > 1:
        e *= np.sqrt(chi2 / ndof)
    return float(m), float(e), float(chi2), ndof, float(p)


def monte_carlo(f, val, sig, N=100000, seme=12345):
    """propagazione Monte Carlo (per verificare quella con le derivate).
    val, sig: dizionari (f riceve il dizionario) oppure liste (f(a, b, ...)). Restituisce (media, dev. standard)."""
    rng = np.random.default_rng(seme)
    if isinstance(val, dict):
        y = f({k: rng.normal(val[k], sig.get(k, 0), N) for k in val})
    else:
        y = f(*[rng.normal(v, s, N) for v, s in zip(val, sig)])
    return float(np.mean(y)), float(np.std(y, ddof=1))


def fmt(val, sig, cifre=2):
    """'valore ± errore' con `cifre` cifre significative sull'errore."""
    if not sig > 0:
        return f"{val:g} ± {sig:g}"
    dec = -int(floor(log10(sig))) + cifre - 1
    dec = -int(floor(log10(round(sig, dec)))) + cifre - 1      # es. 0.0996 -> 0.10
    if dec <= 0:
        return f"{round(val, dec):.0f} ± {round(sig, dec):.0f}"
    return f"{val:.{dec}f} ± {sig:.{dec}f}"


def passo_quantizzazione(dati):
    """passo dello strumento stimato dai dati (la piu' piccola differenza tra valori distinti).
    Restituisce (passo, incertezza = passo/sqrt(12))."""
    u = np.unique(np.asarray(dati, float))
    d = np.diff(u)
    if len(u) > 1:
        d = d[d > 1e-9 * max(np.ptp(u), 1)]
    if len(d) == 0:
        raise ValueError("servono almeno due valori diversi")
    passo = float(np.median(d[d < 1.5 * d.min()]))
    return passo, passo / 12 ** 0.5


def fit_asintoto(t, y, frazioni=(0.5, 0.75, 1.0)):
    """valore a cui tende y(t) = y_inf + A exp(-t/tau) + b t (esponenziale piu' deriva).
    Ripete il fit sulle prime 50%, 75% e 100% dei dati: la dispersione dei risultati e' il sistematico.
    Restituisce (y_inf, errore_statistico, errore_sistematico)."""
    from scipy.optimize import curve_fit
    t, y = np.asarray(t, float), np.asarray(y, float)
    x = t - t[0]
    ris = []
    for fr in frazioni:
        n = int(round(fr * len(x)))
        if n < 6:
            raise ValueError("troppi pochi punti")
        xx, yy = x[:n], y[:n]
        p0 = [yy[-1], yy[0] - yy[-1], max(xx[-1] / 5, 1e-12), 0.0]
        par, cov = curve_fit(lambda s, a, A, tau, b: a + A * np.exp(-s / tau) + b * s, xx, yy, p0=p0, maxfev=20000)
        ris.append((par[0], np.sqrt(cov[0, 0])))
    valori = [r[0] for r in ris]
    return float(ris[-1][0]), float(ris[-1][1]), float((max(valori) - min(valori)) / 2)


def righe_latex(*colonne, cifre=2):
    """righe di una tabella LaTeX. Ogni colonna e' una lista di valori oppure una coppia (valori, errori).
    Stampa le righe e le restituisce."""
    celle = []
    for c in colonne:
        if isinstance(c, tuple):
            celle.append(["$" + fmt(v, s, cifre).replace("±", r"\pm") + "$" for v, s in zip(*c)])
        else:
            celle.append([f"${v:g}$" for v in c])
    righe = [" & ".join(r) + r" \\" for r in zip(*celle)]
    print("\n".join(righe))
    return righe
