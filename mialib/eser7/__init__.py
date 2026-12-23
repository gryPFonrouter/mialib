"""
mialib.eser7 - percolazione: data collapse, Nelder-Mead, S(p), animazione dei cluster (eser7).
"""
from .._util import riesporta
from . import percolazione
from . import grafici
from . import animazioni
from . import fss

riesporta(globals(), percolazione, grafici, animazioni, fss)
