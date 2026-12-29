"""prove di mialib.testo e mialib.immagini: dati con risposta nota; il dato alterato deve dare un altro risultato"""
import os, sys, tempfile, warnings
sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
warnings.simplefilter("ignore")
import matplotlib
matplotlib.use("Agg")
import numpy as np
from PIL import Image
import mialib as m

esiti = []


def prova(nome, cond):
    esiti.append(bool(cond))
    if not cond:
        print("FALLITA", nome)


os.chdir(tempfile.mkdtemp())
# ---- testo
prova("periodico", m.genera_testo("abc" * 8, "ab", 7, 2, seme=1) == "abcabcabc")
prova("alterato", m.genera_testo("abd" * 8, "ab", 7, 2, seme=1) != "abcabcabc")
try:
    m.genera_testo("manca.txt")
    prova("file mancante", False)
except FileNotFoundError:
    prova("file mancante", True)
tex = "P\n\\begin{document}\n" + "x}y}x{y}x}y}x}y}" * 4
graffe_ok = True
for s in range(50):
    out = m.genera_testo(tex, "x", 80, 3, seme=s)
    b = 0
    for c in out:
        b += {"{": 1, "}": -1}.get(c, 0)
        graffe_ok &= b >= 0
    graffe_ok &= b == 0
prova("graffe", graffe_ok)
ph = m.segnaposto_numeri_latex(r"L = 15.17 \pm 0.05 cm, \ref{f1} \sqrt{12} \SI{3.2}{m} B-24 n 7")
prova("segnaposto", ph == r"L = \ph{15.17 \pm 0.05} cm, \ref{f1} \sqrt{12} \SI{\ph{3.2}}{m} B-24 n \ph{7}")
corpo = "\\documentclass{a}\n\\begin{document}\n" + "La misura vale 3 cm. " * 20
doc = m.genera_relazione(corpo, [("Uno", "La misura ", 30)], seme=1, file="r.tex")
prova("relazione", doc.count("\\begin{document}") == 1 and "\\ph{3}" in doc and os.path.isfile("r.tex"))
rete = m.RNNCaratteri("abcd" * 50, hidden_size=32, seq_length=16)
storia = rete.addestra(300, stampa=0)
prova("rnn impara", storia[-1] < 0.2 < storia[0])
prova("rnn genera", rete.generate("ab", length=12, temperature=0.1) == "abcdabcdabcdab")

# ---- immagini
nero_bianco = np.zeros((64, 64, 3))
nero_bianco[:, 32:] = 1.0
prova("entropia", abs(m.entropia(nero_bianco) - 1.0) < 1e-9)
prova("entropia uniforme", m.entropia(np.zeros((8, 8, 3))) == 0.0)
prova("istogrammi", m.istogrammi_rgb(nero_bianco)[0, 0] == 2048 and m.istogrammi_rgb(nero_bianco)[0, 255] == 2048)
prova("nitidezza", m.nitidezza(nero_bianco) > 0 == m.nitidezza(np.full((64, 64, 3), 0.5)))
prova("bordi", abs(m.densita_bordi(nero_bianco) - 2 / 62 * 100) < 1e-6)
rosso = np.zeros((10, 10, 3), np.uint8)
rosso[..., 0] = 255
prova("colore", m.NOMI_COLORI[int(np.argmax(m.classifica_colori_percettivi(rosso)))] == "rosso")
prova("colore alterato", m.NOMI_COLORI[int(np.argmax(m.classifica_colori_percettivi(rosso[..., ::-1])))] == "blu")
due = np.zeros((40, 40, 3), np.uint8)
due[:, :30] = (200, 0, 0)
due[:, 30:] = (0, 0, 200)
dom = m.colori_dominanti(due, 2)
prova("dominanti", dom[0]["pct"] == 75.0 and dom[0]["rgb"][0] > 150 > dom[0]["rgb"][2])
v, q = m.estrai_hog(nero_bianco)
prova("hog verticale", v.size == 576 and q["hog_verticale"] > 0.99)
prova("hog orizzontale", abs(m.estrai_hog(nero_bianco.transpose(1, 0, 2))[1]["hog_orizzontale"] - 0.5) < 0.01)   # formula originale: meta' va nel bin accanto
prova("hsv", m.estrai_hsv_spaziale(nero_bianco).size == 256)
Image.fromarray(due).save("due.png")
mis = m.misura_immagine("due.png")
prova("misure", mis["r_media"] > mis["b_media"] > 0 and mis["g_media"] == 0)
prova("simmetria", m.misura_immagine(np.dstack([np.tile(np.r_[0:32, 31:-1:-1] / 31, (64, 1))] * 3))["sim_orizz"] > 0.99)

# ---- animazione da piu' file
np.savetxt("c1.txt", [[1, 1], [0, 0]], fmt="%d")
np.savetxt("c2.txt", [[0, 2], [0, 2]], fmt="%d")
fig = m.anima_cluster(["c1.txt", "c2.txt"], pausa=0, mostra=False, salva="due_cluster.png")
prova("due riquadri", len(fig.axes) == 2 and os.path.isfile("due_cluster.png"))
prova("un riquadro", len(m.anima_cluster("c1.txt", mostra=False, salva=None).axes) == 1)

print(f"{sum(esiti)}/{len(esiti)}")
sys.exit(not all(esiti))
