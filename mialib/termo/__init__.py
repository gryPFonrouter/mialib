"""
mialib.termo - errori e fit (PP4), termodinamica del ciclo e file (PP5).
"""
from .._util import riesporta
import warnings

from . import termo
from . import lab
try:
    from . import errori
except ImportError as e:   # my_lib_santanastasio (libreria del corso) non trovata: il resto funziona lo stesso
    errori = None
    warnings.warn("mialib.errori non caricata (%s): serve my_lib_santanastasio.py: nella cartella dei programmi, oppure indicata da MIALIB_SANTANASTASIO_PATH" % e)

riesporta(globals(), *[m for m in (termo, errori, lab) if m is not None])
