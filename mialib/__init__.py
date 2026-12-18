"""
mialib - le mie funzioni, divise in sotto-librerie.

  mialib.errori         stampa dei risultati con incertezza, fit e fit_cost (richiede my_lib_santanastasio.py)
  mialib.termo          lettura dati, termodinamica del ciclo, file
  mialib.terminale      ask_int, ask_float, ask_bool, ask_char
  mialib.life           Game of Life 2D
  mialib.percolazione   data collapse, Nelder-Mead
  mialib.pixel          pixel art (richiede opencv)
  mialib.numerica       proiezione 3D, gelu, sigmoid, ecc.
  mialib.grafici        grafici dei file scritti dai programmi C (random walk, orbite, integratori, S(p))
  mialib.animazioni     gas reticolare, cluster, Game of Life 2D/3D (animazioni, GIF)
  mialib.benchmark      prove di velocita' (matrici, funzioni matematiche)

Si usa sia  `import mialib as m` (tutte le funzioni, es. m.propaga)
sia  `from mialib.termo import propaga`  (una sola sotto-libreria).
Guida all'uso: guida.md
"""
import warnings

from .termo import *
from .terminale import *
from .life import *
from .percolazione import *
from .pixel import *
from .numerica import *
from .grafici import *
from .animazioni import *
from .benchmark import *

# my_lib_santanastasio e' la libreria del corso (non scritta da me): serve solo a mialib.errori.
# Se manca, le altre sotto-librerie funzionano lo stesso.
try:
    from .errori import *
except ImportError as e:
    warnings.warn("mialib.errori non caricata (%s): serve my_lib_santanastasio.py: nella cartella dei programmi, oppure indicata da MIALIB_SANTANASTASIO_PATH" % e)
