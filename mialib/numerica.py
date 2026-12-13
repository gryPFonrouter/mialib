"""
Proiezione 3D->2D e funzioni numpy per reti neurali e immagini.
Parte di mialib (vedi guida.md).
"""
import numpy as np


#########################################################################
# 7. PROIEZIONE 3D -> 2D (grafico3D/volume_strano.py)
#########################################################################

# proiezione 3D->2D con matrici di rotazione (azimut attorno a z, elevazione attorno a x); restituisce (x, z) ruotati
def project_3d_to_2d(xyz: np.ndarray, elev: float, azim: float):
    az = np.radians(azim)
    el = np.radians(elev)
    rz = np.array([
        [np.cos(az), -np.sin(az), 0.0],
        [np.sin(az),  np.cos(az), 0.0],
        [0.0,         0.0,        1.0],
    ])
    rx = np.array([
        [1.0, 0.0,        0.0],
        [0.0, np.cos(el), -np.sin(el)],
        [0.0, np.sin(el),  np.cos(el)],
    ])
    rot = xyz @ rz.T @ rx.T
    return rot[:, 0], rot[:, 2]


#########################################################################
# 8. FUNZIONI NUMPY PER RETI NEURALI E IMMAGINI (pixel/analizzatore.py)
#########################################################################

# attivazione GELU (approssimazione tanh)
def gelu(x: np.ndarray) -> np.ndarray:
    return 0.5 * x * (1.0 + np.tanh(np.sqrt(2.0 / np.pi) * (x + 0.044715 * (x ** 3))))

# derivata di GELU (con clip di z in [-10, 10])
def d_gelu(z: np.ndarray) -> np.ndarray:
    zc = np.clip(z, -10.0, 10.0)
    k = np.sqrt(2.0 / np.pi)
    inner = k * (zc + 0.044715 * (zc ** 3))
    th = np.tanh(inner)
    sech2 = 1.0 - th * th
    return 0.5 * (1.0 + th) + 0.5 * zc * sech2 * k * (1.0 + 3.0 * 0.044715 * (zc ** 2))

# sigmoide con clip in [-20, 20]
def sigmoid(x: np.ndarray) -> np.ndarray:
    return 1.0 / (1.0 + np.exp(-np.clip(x, -20.0, 20.0)))

# soglia morbida (sigmoide) al posto di if/else
def soft_ramp(val: float, centro: float, pendenza: float) -> float:
    """Attivazione continua sigmoidea al posto delle soglie rigide if/else."""
    return float(1.0 / (1.0 + np.exp(-np.clip((val - centro) * pendenza, -15.0, 15.0))))

# normalizzazione sull'ultimo asse
def layer_norm(x: np.ndarray, eps: float = 1e-5) -> np.ndarray:
    mean = np.mean(x, axis=-1, keepdims=True)
    var = np.var(x, axis=-1, keepdims=True)
    return (x - mean) / np.sqrt(var + eps)

# soglia di Otsu su una mappa float (istogramma a 256 bin)
def soglia_otsu(mappa: np.ndarray) -> float:
    vmin, vmax = float(np.min(mappa)), float(np.max(mappa))
    if vmax - vmin < 1e-5:
        return vmax + 1.0
    norm = np.clip(((mappa - vmin) / (vmax - vmin)) * 255.0, 0, 255).astype(np.int32)
    hist = np.bincount(norm.ravel(), minlength=256).astype(np.float64)
    prob = hist / np.sum(hist)
    omega = np.cumsum(prob)
    mu = np.cumsum(prob * np.arange(256))
    mu_t = mu[-1]
    denom = omega * (1.0 - omega)
    valid = denom > 1e-8
    sigma_b2 = np.zeros(256, dtype=np.float64)
    sigma_b2[valid] = ((mu_t * omega[valid] - mu[valid]) ** 2) / denom[valid]
    best_bin = int(np.argmax(sigma_b2))
    return vmin + (best_bin / 255.0) * (vmax - vmin)

# barra testuale di percentuale (pixel/token.py, analizzatore)
def barra(pct: float, w: int = 18) -> str:
    n = max(0, min(w, int(round((pct / 100.0) * w))))
    return "█" * n + "░" * (w - n)
