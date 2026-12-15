"""
Analisi degli errori: arrotondamento e stampa dei risultati, fit lineare e costante con test chi2.
Richiede my_lib_santanastasio.py (libreria del corso, non scritta da me) nella stessa cartella.
Parte di mialib (vedi guida.md).
"""
import numpy as np
import matplotlib.pyplot as plt
from math import log10, floor
# funzioni di my_lib_santanastasio (libreria del corso, non scritta da me, gia' aggiunta a parte):
# NON sono ridefinite qui, le importo soltanto perche' stampa, fit, fit_cost le usano.
# NUOVO: se non e' installata/nella cartella corrente la cerco (in ordine) in:
#   1) la variabile d'ambiente MIALIB_SANTANASTASIO_PATH (file .py oppure cartella che lo contiene)
#   2) ~/.config/mialib/   3) ~/.local/share/mialib/   4) ~/Documents/
# Cosi' funziona anche dove non si puo' mettere il file accanto ai programmi (a-Shell, Windows, ecc.).
def _carica_my_lib_santanastasio():
	import os
	import sys
	try:
		import my_lib_santanastasio as m
		return m
	except ImportError:
		pass
	import importlib.util
	nome = "my_lib_santanastasio"
	candidati = []
	env = os.environ.get("MIALIB_SANTANASTASIO_PATH")
	if env:
		candidati.append(env if env.endswith(".py") else os.path.join(env, nome + ".py"))
	home = os.path.expanduser("~")
	for d in (os.path.join(home, ".config", "mialib"),
	          os.path.join(home, ".local", "share", "mialib"),
	          os.path.join(home, "Documents")):
		candidati.append(os.path.join(d, nome + ".py"))
	for percorso in candidati:
		if os.path.isfile(percorso):
			spec = importlib.util.spec_from_file_location(nome, percorso)
			m = importlib.util.module_from_spec(spec)
			sys.modules[nome] = m
			try:
				spec.loader.exec_module(m)
			except Exception as e:
				sys.modules.pop(nome, None)
				raise ImportError("%s trovato in %s ma non caricabile: %s" % (nome, percorso, e))
			return m
	raise ImportError("No module named '%s' (cercato anche in: %s)" % (nome, ", ".join(candidati)))


_sant = _carica_my_lib_santanastasio()
PrintResult, my_mean, my_cov, my_var, my_line, y_estrapolato, lin_fit = (
	_sant.PrintResult, _sant.my_mean, _sant.my_cov, _sant.my_var, _sant.my_line, _sant.y_estrapolato, _sant.lin_fit)


#########################################################################
# 1. ANALISI DEGLI ERRORI E FIT (PP4/PP5; usano my_lib_santanastasio)
#########################################################################

#cifre decimali per riportare l'incertezza con 1 cifra significativa (2 se la prima cifra e' 1)
def cifre(sigma):
	d=-int(floor(log10(abs(sigma))))
	if int(round(abs(sigma)*10**d, 6))==1:
		d+=1
	return d

#stampa con PrintResult scegliendo da sola le cifre significative
def stampa(name, mean, sigma, unit=""):
	if sigma>0 and round(mean, cifre(sigma))!=0:
		PrintResult(name, mean, sigma, cifre(sigma), unit)
	elif sigma>0:
		print(name+" = ({0} +/- {1} ) ".format(round(mean, cifre(sigma)), round(sigma, cifre(sigma)))+unit+" [compatibile con zero]")
	else:
		print(name+" = "+str(mean)+" "+unit)

# numero di decimali per scrivere sigma con `cifre` cifre significative (versione PP5)
def cifre_dec(sigma, cifre=2):
    return -int(floor(log10(abs(sigma)))) + cifre - 1 if sigma > 0 else 6

# stampa risultato con incertezza usando cifre_dec (versione PP5, chiamata "stampa" nell'originale)
def stampa_cifre(nome, val, sig, unita, cifre=2):
    PrintResult(nome, val, sig, cifre_dec(sig, cifre), unita)


#grafico dei residui normalizzati (usato da tutti i fit)
def grafico_residui(x, res, titolo, xl, nome):
	plt.figure()
	plt.title(titolo+": residui normalizzati")
	plt.errorbar(x, res, yerr=np.repeat(1, len(x)), fmt="o", color="crimson", capsize=6, linewidth=1)
	for h, c in [(0, "navy"), (1, "green"), (-1, "green"), (2, "yellow"), (-2, "yellow"), (3, "crimson"), (-3, "crimson")]:
		plt.axhline(y=h, color=c, linestyle="-" if h==0 else "--")
	plt.xlabel(xl)
	plt.ylabel("Residui normalizzati")
	plt.savefig(nome+"_res.png")
	plt.show()

#fit lineare pesato con lin_fit; gli errori su x sono propagati su y (sy_eff^2 = sy^2 + (m sx)^2) se non trascurabili
def fit(x, y, sx, sy, titolo, xl, yl, nome):
	from scipy import stats
	m, sm, q, sq, cv, rho=lin_fit(x, y, sy, verbose=False)
	sy1=sy
	if (abs(m)*sx/sy).max()>0.3:
		print(f"Errori su x non trascurabili ({titolo}): uso errori propagati")
		sy1=np.sqrt(sy**2+(m*sx)**2)
	plt.figure()
	m, sm, q, sq, cv, rho=lin_fit(x, y, sy1, xlabel=xl, ylabel=yl, verbose=False, plot=True)
	plt.errorbar(x, y, xerr=sx, fmt="none", ecolor="crimson", capsize=4)    #incertezze su x
	plt.title(titolo)
	plt.savefig(nome+".png")
	plt.show()
	res=y-my_line(x, m, q)
	chi=(res**2/sy1**2).sum()
	dof=len(x)-2
	p=stats.chi2.sf(chi, dof) if dof>0 else float("nan")
	print(f"Resoconto fit {titolo}:")
	stampa("m", m, sm)
	stampa("q", q, sq)
	print(f"Correlazione rho(m,q)={rho:.4f}")
	print(f"Test chi2: chi2={chi:.2f} dof={dof} p={p:.2f}")
	grafico_residui(x, res/sy1, titolo, xl, nome)
	print("\n")
	return m, sm, q, sq

#fit costante pesato (y = cost), ad es. per gamma=cp/cv tra le varie misurazioni, con my_mean della libreria
#GENERALIZZATA: il valore atteso gt (nell'originale variabile globale gt=1.40) e' un parametro (None = non disegnato)
def fit_cost(x, y, sx, sy, titolo, xl, yl, nome, gt=None):
	from scipy import stats
	w=1/sy**2
	c=my_mean(y, w)
	sc=1/np.sqrt(np.sum(w))
	res=y-c
	chi=(res**2/sy**2).sum()
	dof=len(x)-1
	p=stats.chi2.sf(chi, dof) if dof>0 else float("nan")
	plt.figure()
	plt.title(titolo)
	plt.errorbar(x=x, y=y, yerr=sy, xerr=sx, fmt="o", color="black", capsize=6, linewidth=1, ms=3, label="dati")
	xx=np.linspace(x.min()-0.1*(x.max()-x.min()), x.max()+0.1*(x.max()-x.min()), 100)
	plt.plot(xx, np.repeat(c, len(xx)), linestyle="-.", color="green", label=f"fit costante $\\gamma$={c:.4f}")
	plt.fill_between(xx, c-sc, c+sc, color="orange", alpha=0.3, label=r"fit $\pm 1\sigma$")
	if gt is not None:
		plt.axhline(gt, color="grey", linestyle="--", label=f"valore atteso $\\gamma$={gt:.2f}")
	plt.xlabel(xl)
	plt.ylabel(yl)
	plt.grid()
	plt.legend()
	plt.savefig(nome+".png")
	plt.show()
	print(f"Resoconto {titolo}:")
	stampa("gamma", c, sc)
	print(f"Test chi2: chi2={chi:.2f} dof={dof} p={p:.2f}")
	if dof>0 and chi/dof>1:
		print(f"chi2 ridotto={chi/dof:.2f}>1: incertezza scalata sigma={sc*(chi/dof)**0.5:.4f}")
	grafico_residui(x, res/sy, titolo, xl, nome)
	print("\n")
	return c, sc, chi, dof, p
