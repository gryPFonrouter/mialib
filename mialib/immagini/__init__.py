"""
mialib.immagini - misure ottiche di un'immagine: entropia, nitidezza, bordi, istogrammi, colori dominanti, HOG.
(solo Python)
"""
from .._util import riesporta
from . import misure

riesporta(globals(), misure)
