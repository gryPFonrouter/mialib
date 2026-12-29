"""
Misure ottiche (dall'analizzatore di immagini). In tutte le funzioni "img" puo' essere il nome di un file,
un'immagine PIL o un array numpy (alto, largo, 3) con valori 0..1 oppure 0..255.
"""
import numpy as np
from PIL import Image

NOMI_COLORI = ["nero", "bianco", "grigio", "marrone", "beige", "rosso",
               "arancione", "giallo", "verde", "azzurro", "blu", "viola"]


def carica_immagine(img, lato=None):
    """array float (alto, largo, 3) in 0..1; lato ridimensiona a lato x lato"""
    if isinstance(img, np.ndarray):
        a = img.astype(np.float32)
        if img.dtype.kind in "ui" or (a.size and a.max() > 1.0):
            a = a / 255.0
        if a.ndim == 2:
            a = np.repeat(a[:, :, None], 3, axis=2)
        a = a[:, :, :3]
        if lato is None or a.shape[:2] == (lato, lato):
            return a
        img = Image.fromarray((a * 255.0 + 0.5).astype(np.uint8))
    elif not isinstance(img, Image.Image):
        with Image.open(img) as f:
            img = f.convert("RGB")
    img = img.convert("RGB")
    if lato is not None:
        img = img.resize((lato, lato), Image.Resampling.LANCZOS)
    return np.asarray(img, dtype=np.float32) / 255.0


def grigio(img):
    a = carica_immagine(img)
    return 0.299 * a[:, :, 0] + 0.587 * a[:, :, 1] + 0.114 * a[:, :, 2]


def _livelli(x):
    return np.clip((x * 255.0 + 0.5).astype(np.int32), 0, 255)


def istogrammi_rgb(img):
    """array (3, 256): pixel per ogni livello di rosso, verde, blu"""
    a = carica_immagine(img)
    return np.array([np.bincount(_livelli(a[:, :, c]).ravel(), minlength=256) for c in range(3)])


def entropia(img):
    """entropia dei livelli di grigio, in bit (0..8)"""
    g = grigio(img)
    h = np.bincount(_livelli(g).ravel(), minlength=256)
    pr = h[h > 0] / g.size
    return float(np.sum(pr * np.log2(1.0 / pr)))


def saturazione(img):
    """array della saturazione (cmax - cmin) / cmax"""
    a = carica_immagine(img)
    cmax, cmin = a.max(axis=2), a.min(axis=2)
    return np.where(cmax > 0.0, (cmax - cmin) / np.maximum(cmax, 1e-6), 0.0)


def _laplaciano(g):
    return g[:-2, 1:-1] + g[2:, 1:-1] + g[1:-1, :-2] + g[1:-1, 2:] - 4.0 * g[1:-1, 1:-1]


def nitidezza(img):
    """varianza del laplaciano * 10000 (piu' alta = piu' nitida)"""
    return float(np.var(_laplaciano(grigio(img)))) * 10000.0


def _gradiente(g):
    gx = np.abs(g[1:-1, 2:] - g[1:-1, :-2]) * 0.5
    gy = np.abs(g[2:, 1:-1] - g[:-2, 1:-1]) * 0.5
    return gx, gy


def densita_bordi(img, soglia=0.09):
    """percentuale di pixel con gradiente sopra soglia"""
    gx, gy = _gradiente(grigio(img))
    return float(np.mean(np.sqrt(gx ** 2 + gy ** 2) > soglia) * 100.0)


def colori_dominanti(img, n=12):
    """lista di {"hex", "rgb", "pct"} dal piu' presente (median cut)"""
    a = carica_immagine(img)
    q = Image.fromarray((a * 255.0 + 0.5).astype(np.uint8)).quantize(colors=n, method=Image.Quantize.MEDIANCUT)
    pal = q.getpalette()
    cnt = np.bincount(np.asarray(q).ravel(), minlength=n)
    out = []
    for i in np.argsort(cnt)[::-1]:
        pct = cnt[i] / cnt.sum() * 100.0
        if pct > 0.05:
            r, g, b = (int(v) for v in pal[i * 3:i * 3 + 3])
            out.append({"hex": f"#{r:02X}{g:02X}{b:02X}", "rgb": [r, g, b], "pct": round(float(pct), 2)})
    return out


def classifica_colori_percettivi(rgb_pixels):
    """frazione di pixel per ognuno dei 12 colori di NOMI_COLORI; rgb_pixels: array (n, 3) in 0..1 o un'immagine"""
    px = np.asarray(rgb_pixels) if isinstance(rgb_pixels, np.ndarray) else carica_immagine(rgb_pixels)
    px = px.reshape(-1, 3).astype(np.float64)
    if px.size == 0:
        return np.zeros(12)
    if px.max() > 1.0:
        px = px / 255.0
    r, g, b = px[:, 0], px[:, 1], px[:, 2]
    cmax, cmin = px.max(axis=1), px.min(axis=1)
    delta = cmax - cmin
    sat = np.where(cmax > 1e-5, delta / np.maximum(cmax, 1e-5), 0.0)
    lum = 0.299 * r + 0.587 * g + 0.114 * b
    hue = np.zeros_like(r)
    md = delta > 1e-5
    mr, mg, mb = md & (cmax == r), md & (cmax == g), md & (cmax == b)
    hue[mr] = 60.0 * (((g[mr] - b[mr]) / delta[mr]) % 6.0)
    hue[mg] = 60.0 * (((b[mg] - r[mg]) / delta[mg]) + 2.0)
    hue[mb] = 60.0 * (((r[mb] - g[mb]) / delta[mb]) + 4.0)
    acromatico = (sat < 0.18) | (cmax < 0.14)
    c_nero = (lum < 0.18) & (sat < 0.35)
    c_bianco = (lum > 0.74) & (sat < 0.20)
    c_grigio = acromatico & (~c_nero) & (~c_bianco)
    cromatico = ~acromatico
    is_pelle = ((r > 0.38) & (g > 0.20) & (b > 0.10) & (r > g) & (g > b) & ((r - g) > 0.06)
                & (sat < 0.55) & (lum > 0.35))
    c_marrone = cromatico & (hue >= 12.0) & (hue < 45.0) & (lum <= 0.45) & (~is_pelle)
    c_beige = (cromatico & (hue >= 15.0) & (hue < 50.0) & (lum > 0.45) & (sat < 0.52)) | is_pelle
    c_rosso = cromatico & ((hue < 14.0) | (hue >= 338.0)) & (~c_marrone)
    c_arancio = cromatico & (hue >= 14.0) & (hue < 40.0) & (~c_marrone) & (~c_beige)
    c_giallo = cromatico & (hue >= 40.0) & (hue < 72.0) & (~c_beige)
    c_verde = cromatico & (hue >= 72.0) & (hue < 165.0)
    c_azzurro = cromatico & (hue >= 165.0) & (hue < 208.0)
    c_blu = cromatico & (hue >= 208.0) & (hue < 262.0)
    c_viola = cromatico & (hue >= 262.0) & (hue < 338.0)
    maschere = [c_nero, c_bianco, c_grigio, c_marrone, c_beige, c_rosso, c_arancio, c_giallo, c_verde,
                c_azzurro, c_blu, c_viola]
    return np.array([float(np.mean(m)) for m in maschere])


def estrai_hog(img):
    """HOG: griglia 8x8, 9 orientazioni (576 numeri) e le quote verticale/orizzontale/diagonale.
    Nota (formula originale): l'orizzontale conta un solo bin, quindi bordi perfettamente orizzontali danno 0.5."""
    g = grigio(img)
    g64 = np.asarray(Image.fromarray((g * 255).astype(np.uint8)).resize((64, 64), Image.Resampling.BILINEAR),
                     dtype=np.float32) / 255.0
    gx, gy = np.zeros_like(g64), np.zeros_like(g64)
    gx[:, 1:-1] = g64[:, 2:] - g64[:, :-2]
    gy[1:-1, :] = g64[2:, :] - g64[:-2, :]
    mag = np.sqrt(gx ** 2 + gy ** 2)
    ang = (np.degrees(np.arctan2(gy, gx)) % 180.0) / 20.0
    hog = np.zeros((8, 8, 9))
    for cy in range(8):
        for cx in range(8):
            m_cell = mag[cy * 8:(cy + 1) * 8, cx * 8:(cx + 1) * 8].ravel()
            a_cell = ang[cy * 8:(cy + 1) * 8, cx * 8:(cx + 1) * 8].ravel()
            b0 = np.floor(a_cell).astype(np.int32) % 9
            w1 = a_cell - np.floor(a_cell)
            np.add.at(hog[cy, cx], b0, m_cell * (1.0 - w1))
            np.add.at(hog[cy, cx], (b0 + 1) % 9, m_cell * w1)
        hog[cy] /= (np.linalg.norm(hog[cy]) + 1e-6)
    glob = np.mean(hog, axis=(0, 1))
    tot = float(glob.sum()) or 1.0
    vert, orizz = float(glob[0] + glob[8]) / tot, float(glob[4]) / tot
    quote = {"hog_verticale": round(vert, 4), "hog_orizzontale": round(orizz, 4),
             "hog_diagonale": round(float(glob[[1, 2, 6, 7]].sum()) / tot, 4),
             "hog_ortogonale": round(vert + orizz, 4)}
    return hog.ravel(), quote


def estrai_hsv_spaziale(img):
    """istogrammi HSV (8 + 4 + 4) su una griglia 4x4: 256 numeri"""
    a = carica_immagine(img)
    hsv = np.asarray(Image.fromarray((a * 255).astype(np.uint8)).resize((64, 64), Image.Resampling.BILINEAR)
                     .convert("HSV"), dtype=np.int32)
    feats = []
    for by in range(4):
        for bx in range(4):
            blocco = hsv[by * 16:(by + 1) * 16, bx * 16:(bx + 1) * 16]
            for canale, passo, quanti in ((0, 32, 8), (1, 64, 4), (2, 64, 4)):
                feats.append(np.bincount((blocco[:, :, canale] // passo).ravel(), minlength=quanti)[:quanti] / 256.0)
    return np.concatenate(feats)


def misura_immagine(img, lato=512):
    """tutte le misure ottiche in un dizionario (immagine riportata a lato x lato)"""
    a = carica_immagine(img, lato)
    h, w, _ = a.shape
    r, g, b = a[:, :, 0], a[:, :, 1], a[:, :, 2]
    ri, gi, bi = _livelli(r), _livelli(g), _livelli(b)
    gray = grigio(a)
    cmax = a.max(axis=2)
    sat = saturazione(a)
    lap = _laplaciano(gray)
    ch, cw = lap.shape[0] // 4, lap.shape[1] // 4
    bordo = np.ones_like(lap, dtype=bool)
    bordo[ch:3 * ch, cw:3 * cw] = False
    gx, gy = _gradiente(gray)
    mag = np.sqrt(gx ** 2 + gy ** 2)
    centro_mag = mag[h // 4:3 * h // 4, w // 4:3 * w // 4]
    diff_x = np.abs(a[:, 1:, :] - a[:, :-1, :]).sum(axis=2)
    diff_y = np.abs(a[1:, :, :] - a[:-1, :, :]).sum(axis=2)

    def pct(mask):
        return round(float(np.mean(mask)) * 100.0, 2)

    def da(frazione):   # riga/colonna in proporzione ai 512 pixel dell'originale
        return frazione * h // 512

    cielo = (b > r * 1.15) & (b > 0.42) & (sat > 0.16)
    verde = (g > r * 1.12) & (g > b * 1.15) & (g > 0.18)
    pelle = (ri > 95) & (gi > 40) & (bi > 20) & (ri > gi) & (ri > bi) & ((ri - gi) > 15)
    acqua = (b > r * 1.10) & (g > r * 1.05) & (b > 0.26)
    caldi = (r > 0.55) & (g > 0.35) & (b < 0.32)

    def correlazione(x, y):
        if np.std(x) < 1e-6 or np.std(y) < 1e-6:
            return 1.0 if np.allclose(x, y) else 0.0
        return float(np.corrcoef(x.ravel(), y.ravel())[0, 1])

    return {
        "r_media": round(float(r.mean()) * 255.0, 2),
        "g_media": round(float(g.mean()) * 255.0, 2),
        "b_media": round(float(b.mean()) * 255.0, 2),
        "luminosita": round(float(gray.mean()) * 100.0, 2),
        "contrasto_rms": round(float(gray.std()) * 100.0, 2),
        "saturazione_media": round(float(sat.mean()) * 100.0, 2),
        "entropia": round(entropia(a), 3),
        "nitidezza": round(float(np.var(lap)) * 10000.0, 2),
        "nit_centro": round(float(np.var(lap[ch:3 * ch, cw:3 * cw])) * 10000.0, 2),
        "nit_bordo": round(float(np.var(lap[bordo])) * 10000.0, 2),
        "densita_bordi": round(float(np.mean(mag > 0.09) * 100.0), 2),
        "micro_texture": round(float(np.mean((centro_mag > 0.03) & (centro_mag < 0.11)) * 100.0), 2),
        "grad_x": round(float(gx.mean()), 5),
        "grad_y": round(float(gy.mean()), 5),
        "rumore": round(float(np.mean(np.abs(lap) * 0.25)) * 100.0, 3),
        "px_piatti_pct": round(float(np.mean(diff_x < 0.004) * 50.0 + np.mean(diff_y < 0.004) * 50.0), 2),
        "cielo_pct": pct(cielo[:h // 2]),
        "verde_pct": pct(verde),
        "verde_basso_pct": pct(verde[da(320):, :]),
        "pelle_pct": pct(pelle),
        "pelle_centro_pct": pct(pelle[da(110):da(390), da(110):da(390)]),
        "acqua_pct": pct(acqua[h // 2:]),
        "acqua_basso_pct": pct(acqua[da(300):, :]),
        "caldi_pct": pct(caldi),
        "caldi_basso_pct": pct(caldi[da(260):, :]),
        "neve_pct": pct((gray > 0.84) & (sat < 0.14)),
        "autunno_pct": pct((r > 0.48) & (g > 0.22) & (g < r * 0.85) & (b < 0.25)),
        "scuri_pct": pct(gray < 0.08),
        "chiari_pct": pct(gray > 0.92),
        "vividi_pct": pct((sat > 0.62) & (cmax > 0.35)),
        "lsb_uni_pct": pct((ri & 1) == 1),
        "sim_orizz": round(correlazione(gray[:, :w // 2], np.fliplr(gray[:, w - w // 2:])), 4),
        "sim_vert": round(correlazione(gray[:h // 2, :], np.flipud(gray[h - h // 2:, :])), 4),
        "orizzonte_pct": round((int(np.argmax(gy.mean(axis=1))) + 1) / h * 100.0, 1),
    }
