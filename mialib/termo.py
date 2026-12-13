"""
Lettura dati Datastudio, termodinamica del ciclo (Termo/PP4, PP5), generazione e nomi di file.
Parte di mialib (vedi guida.md).
"""
import os
import json
import re
import datetime
import numpy as np


#########################################################################
# 2. LETTURA DATI, GENERAZIONE FILE, TERMODINAMICA (Termo/PP4, PP5)
#########################################################################

R = 8.314462          # J/(mol K)
G = 9.80665           # m/s^2
CP_FACTOR = 3.5       # cp = 7/2 R (aria)

#lettura dei file Datastudio .csv: separatore tab, virgola decimale, CRLF, righe di intestazione ignorate automaticamente
#restituisce due colonne: t, v   (PP4_singola.py)
def leggi(nome):
	t=[]
	v=[]
	for riga in open(nome, encoding="utf-8", errors="ignore"):
		s=riga.replace(",", ".").split()
		if len(s)>=2:
			try:
				t.append(float(s[0]))
				v.append(float(s[1]))
			except ValueError:
				pass
	return np.array(t), np.array(v)

# legge export Datastudio/Capstone a 4 colonne: t, P_rel, x, T (virgola decimale, header ammessi)  (PP5_core.py, la' si chiamava leggi)
def leggi4(file):
    """Legge export Datastudio/Capstone: t, P_rel, x, T (virgola decimale, header ammessi)."""
    righe = []
    with open(file, encoding="utf-8", errors="ignore") as f:
        for r in f:
            p = r.strip().replace(",", ".").split()
            try:
                righe.append([float(v) for v in p[:4]])
            except ValueError:
                continue
    d = np.array(righe)
    if d.ndim != 2 or d.shape[1] < 4:
        raise ValueError(f"{file}: servono 4 colonne numeriche (t, P_rel, x, T)")
    return d

# carica un file JSON di configurazione
def carica_config(path="pp5_config.json"):
    with open(path, encoding="utf-8") as f:
        return json.load(f)

# individua i due salti di pressione (massa messa A->B, massa tolta C->D) e restituisce 4 finestre temporali
def finestre_auto(t, p):
    """Individua i due salti di pressione: massa messa (A->B) e massa tolta (C->D)."""
    dt = np.median(np.diff(t))
    k = max(1, int(round(0.3 / dt)))
    ps = np.convolve(p, np.ones(k) / k, mode="same")
    dp = np.diff(ps)
    iB = int(np.argmax(dp))
    iD = iB + 1 + int(np.argmin(dp[iB + 1:]))
    tB, tD = t[iB], t[iD]
    return dict(A=(t[0], max(t[0] + dt, tB - 1.0)), B=(tB + 0.3, tB + 0.8),
                C=(tD - 1.0, tD - 0.3), D=(tD + 0.3, tD + 0.8))

# media e incertezza (std con ddof=1 in quadratura con la risoluzione) di y in una finestra temporale
def plateau(t, y, w, sigma_ris):
    m = (t >= w[0]) & (t <= w[1])
    if m.sum() < 2:
        raise ValueError(f"finestra {w} contiene meno di 2 punti")
    return y[m].mean(), float(np.hypot(y[m].std(ddof=1), sigma_ris))

# grandezze derivate del ciclo (h, L, n, Q, eta, eta Carnot) da dict di parametri
def modello(v):
    """v: dict dei parametri -> grandezze derivate."""
    S = np.pi * v["d"] ** 2 / 4
    h = abs(v["xC"] - v["xA"])
    L = v["m"] * G * h
    VA = v["Vcil"] + S * (v["x0"] + v["xA"])
    PA = (v["Patm"] + v["pA"]) * 1e3
    n = PA * VA / (R * v["TF"])
    Q = n * CP_FACTOR * R * (v["TC"] - v["TF"])
    return dict(h=h, L=L, n=n, Q=Q, eta=L / Q, etaC=1 - v["TF"] / v["TC"])

# propagazione numerica delle incertezze (derivate parziali centrali)
# GENERALIZZATA: il modello e la grandezza di cui si vuole il contributo alla varianza sono parametri
#                (di default: modello() qui sopra e la chiave "eta", come nell'originale)
def propaga(val, sig, modello=modello, chiave="eta"):
    """Propagazione numerica (derivate parziali centrali). Ritorna valori, sigma,
    e frazione di varianza di `chiave` dovuta a ciascun parametro."""
    base = modello(val)
    var = {k: 0.0 for k in base}
    contr = {}
    for k in val:
        if sig[k] <= 0:
            continue
        step = sig[k] * 1e-3
        up, dn = dict(val), dict(val)
        up[k] += step
        dn[k] -= step
        mu, md = modello(up), modello(dn)
        for g in base:
            var[g] += ((mu[g] - md[g]) / (2 * step) * sig[k]) ** 2
        contr[k] = ((mu[chiave] - md[chiave]) / (2 * step) * sig[k]) ** 2
    tot = sum(contr.values()) or 1.0
    return base, {g: float(np.sqrt(var[g])) for g in base}, {k: c / tot for k, c in contr.items()}

# area di un ciclo chiuso P-V con la formula del laccio (shoelace); P e V sono array
def area_laccio(P, V):
    return 0.5 * abs(np.sum(P[:-1] * V[1:] - P[1:] * V[:-1]))

# ciclo termodinamico simulato (carico/immersione calda/scarico/immersione fredda) con rumore e quantizzazione
def serie_sintetica(m=0.0753, seed=0, d=0.0325, h_max=0.0166, TF=22.0, TC=70.0, dt=0.1):
    """Ciclo simulato: carico a 10 s, immersione calda a 12 s, scarico a 60 s,
    immersione fredda a 62 s. Colonne: t, P_rel [kPa], x [m], T [C]."""
    rng = np.random.default_rng(seed)
    t = np.arange(0, 110, dt)
    S = np.pi * d ** 2 / 4
    pr = m * 9.80665 / S / 1e3
    tau = 8.0
    T = np.full_like(t, TF); x = np.zeros_like(t); p = np.zeros_like(t)
    for i, ti in enumerate(t):
        if 10 <= ti < 60:
            p[i] = pr
        if 12 <= ti < 62:
            f = 1 - np.exp(-(ti - 12) / tau)
            T[i] = TF + (TC - TF) * f; x[i] = h_max * f
        elif ti >= 62:
            f0 = 1 - np.exp(-50 / tau)
            g = np.exp(-(ti - 62) / tau)
            T[i] = TF + (TC - TF) * f0 * g; x[i] = h_max * f0 * g
    p = np.round((p + rng.normal(0, 0.003, len(t))) / 0.005) * 0.005
    x = x + rng.normal(0, 2e-5, len(t))
    T = np.round((T + rng.normal(0, 0.02, len(t))) / 0.05) * 0.05
    return np.c_[t, p, x, T]

# scrive un file solo se non esiste gia' (contenuto: stringa oppure funzione che riceve il file)
def scrivi_se_assente(path, contenuto, modo="w"):
    if os.path.exists(path):
        print(f"gia' presente, non sovrascritto: {path}")
        return
    with open(path, modo, encoding="utf-8", newline="") as f:
        f.write(contenuto) if isinstance(contenuto, str) else contenuto(f)
    print(f"creato: {path}")

# prossimo nome file del logbook: numero progressivo + ora HHMM + descrizione normalizzata
def prossimo_nome(root, descrizione, ext="txt"):
    num = [int(m.group(1)) for f in os.listdir(os.path.join(root, "dati"))
           if (m := re.match(r"(\d+)_", f))] if os.path.isdir(os.path.join(root, "dati")) else []
    n = max(num, default=-1) + 1
    desc = re.sub(r"\W+", "_", descrizione.strip().lower()).strip("_")
    return f"{n:02d}_{datetime.datetime.now():%H%M}_{desc}.{ext}"
