"""
mialib.testo - generatori di testo: catena di Markov (caratteri e token LaTeX) e rete ricorrente sui caratteri.
"""
from .._util import riesporta
from . import markov
from . import rnn_caratteri

riesporta(globals(), markov, rnn_caratteri)
