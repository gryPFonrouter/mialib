"""
mialib - le mie funzioni, ordinate in cartelle come i miei programmi.

  mialib.base      terminale (ask_*), Game of Life 2D, benchmark
  mialib.eser1     cartelle, lettura dati e grafici di k e dt
  mialib.eser3     confronto tra integratori e tra sistemi
  mialib.eser4     orbite dei corpi
  mialib.eser5     random walk
  mialib.eser6     gas reticolare (animazione)
  mialib.eser7     percolazione: data collapse, Nelder-Mead, S(p), cluster
  mialib.eser8     Game of Life 2D/3D (animazioni, GIF)
  mialib.termo     errori e fit (PP4: richiede my_lib_santanastasio.py), termodinamica del ciclo (PP5)
  mialib.pixel     pixel art (richiede opencv), proiezione 3D, gelu, sigmoid, ecc.
  mialib.testo     generatori di testo (Markov, LaTeX, rete ricorrente)
  mialib.immagini  entropia, nitidezza, bordi, istogrammi, colori dominanti, HOG

Non serve scrivere nessuna cartella:  `import mialib as m`  e poi  m.propaga(...), m.step(...), m.grafico_orbite(...)
I vecchi nomi continuano a funzionare:  `from mialib.termo import propaga`, `from mialib.grafici import grafico_orbite`,
`from mialib.animazioni import anima_gas`, `mialib.life`, `mialib.terminale`, `mialib.errori`, ... (sono la stessa cosa,
non copie).
Guida all'uso: guida.md
"""
import sys as _sys
import types as _types

from . import base, eser1, eser3, eser4, eser5, eser6, eser7, eser8, termo, pixel, testo, immagini
from .base import *
from .eser1 import *
from .eser3 import *
from .eser4 import *
from .eser5 import *
from .eser6 import *
from .eser7 import *
from .eser8 import *
from .termo import *
from .pixel import *
from .testo import *
from .immagini import *


def _alias(nome, *moduli):
    """rende valido il vecchio percorso mialib.<nome>: un solo modulo, oppure un modulo che raccoglie quelli nuovi"""
    if len(moduli) == 1:
        m = moduli[0]
    else:
        m = _types.ModuleType(__name__ + "." + nome)
        for sorgente in moduli:
            for k, v in vars(sorgente).items():
                if not k.startswith("_") and not isinstance(v, _types.ModuleType):
                    setattr(m, k, v)
    _sys.modules[__name__ + "." + nome] = m
    globals()[nome] = m


_alias("terminale", base.terminale)
_alias("life", base.life)
_alias("benchmark", base.benchmark)
_alias("percolazione", eser7.percolazione)
_alias("numerica", pixel.numerica)
_alias("grafici", eser1.grafici, eser3.grafici, eser4.grafici, eser5.grafici, eser7.grafici)
_alias("animazioni", eser6.animazioni, eser7.animazioni, eser8.animazioni)
if termo.errori is not None:
    _alias("errori", termo.errori)
