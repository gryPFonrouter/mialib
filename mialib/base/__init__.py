"""
mialib.base - funzioni di uso generale: terminale (ask_*), Game of Life 2D, benchmark.
"""
from .._util import riesporta
from . import terminale
from . import life
from . import benchmark

riesporta(globals(), terminale, life, benchmark)
