"""
mialib.eser1.grafici - cartelle e grafici di k e dt (eser1/GOgrafico.py).
"""
import os
import numpy as np
import matplotlib.pyplot as plt

__all__ = [
    "creazione_cartelle",
    "carica_dati",
    "grafico_k_dt",
]


def creazione_cartelle(dati="output_dati", grafici="output_grafici"):
    """crea le cartelle dei dati e dei grafici se mancano (eser1/GOgrafico.py)"""
    if not os.path.exists(dati):
        os.makedirs(dati)
        print(f"Attenzione: La cartella '{dati}' è stata creata ma è vuota. Esegui prima il codice C per generare i dati.")
    if not os.path.exists(grafici):
        os.makedirs(grafici)


def carica_dati(nome_file, cartella="output_dati"):
    """legge un file di testo a 4 colonne (t, x, v, E) senza np.loadtxt; ignora righe vuote e commenti (#).
    Restituisce 4 liste: t, x, v, E (eser1/GOgrafico.py)"""
    t, x, v, E = [], [], [], []
    percorso_file = os.path.join(cartella, nome_file)
    if not os.path.exists(percorso_file):
        raise FileNotFoundError(f"File non trovato: {percorso_file}. Assicurati di aver eseguito il programma C.")
    with open(percorso_file, "r") as f:
        for riga in f:
            riga = riga.strip()
            if not riga or riga.startswith("#"):
                continue
            colonne = riga.split()
            if len(colonne) >= 4:
                t.append(float(colonne[0]))
                x.append(float(colonne[1]))
                v.append(float(colonne[2]))
                E.append(float(colonne[3]))
    return t, x, v, E


def grafico_k_dt(metodi=(("eulero", "E"), ("cromer", "C")), lista_k=(1, 5, 10),
                 lista_dt_str=("10", "05", "01"), cartella_dati="output_dati",
                 cartella_grafici="output_grafici", mostra=False):
    """per ogni metodo: 3 grafici (traiettoria, energia, fasi) con k fisso al variare di dt, e 3 con dt fisso
    al variare di k (eser1/GOgrafico.py). Legge <cartella_dati>/<metodo>Dati_<dt>_<kk>.txt (t, x, v, E) e
    salva i png in cartella_grafici (<prefisso><grandezza>_<dt o k>_<altro>.png). Restituisce il numero di png salvati"""
    colori = ["r", "b", "g"]
    creazione_cartelle(cartella_dati, cartella_grafici)
    lista_dt_val = [float(f"0.{s}") if len(s) == 2 else float(s) for s in lista_dt_str]
    str_dt_multipli = "-".join(lista_dt_str)
    str_k_multipli = "-".join([f"{k:02d}" for k in lista_k])
    salvati = 0
    grandezze = [("traiettoria", "Traiettoria", "Tempo (s)", "Posizione (m)", "x", "t", "x"),
                 ("energia", "Energia", "Tempo (s)", "Energia relativa (E-E0)/E0", "e", "t", "E"),
                 ("fasi", "Spazio delle fasi", "Posizione (m)", "Velocità (m/s)", "f", "x", "v")]
    for metodo_nome, prefisso in metodi:
        print(f"--- Generazione grafici per {metodo_nome.upper()} (Prefisso '{prefisso}') ---")
        # parte 1: k fisso, dt variabile; parte 2: dt fisso, k variabile
        casi = [("k", k, [(f"{metodo_nome}Dati_{dt}_{k:02d}.txt", f"dt = {v:.2f}") for dt, v in zip(lista_dt_str, lista_dt_val)],
                 f"{str_dt_multipli}_{k:02d}") for k in lista_k]
        casi += [("dt", dt, [(f"{metodo_nome}Dati_{dt}_{k:02d}.txt", f"k = {k}") for k in lista_k],
                  f"{dt}_{str_k_multipli}") for dt in lista_dt_str]
        for tipo, fisso, righe, suffisso in casi:
            dati = [(carica_dati(nf, cartella_dati), et) for nf, et in righe]
            for chiave, tit, xl, yl, pre, cx, cy in grandezze:
                fig = plt.figure()
                plt.title(f"{metodo_nome.capitalize()} - {tit} ({tipo} = {fisso})")
                plt.xlabel(xl)
                plt.ylabel(yl)
                plt.grid(True)
                for i, ((t, x, v, E), et) in enumerate(dati):
                    s = {"t": t, "x": x, "v": v, "E": E}
                    plt.plot(s[cx], s[cy], color=colori[i % len(colori)], lw=0.8, label=et)
                plt.legend()
                fig.savefig(os.path.join(cartella_grafici, f"{prefisso}{chiave}_{suffisso}.png"))
                salvati += 1
                if mostra:
                    plt.show()
                else:
                    plt.close(fig)
    return salvati
