"""
Pixel art (pixel/pixel.py). Richiede opencv (cv2).
Parte di mialib (vedi guida.md).
"""
import numpy as np


#########################################################################
# 6. PIXEL ART (pixel/pixel.py) - richiede opencv (cv2)
#########################################################################
try:
    import cv2
except ImportError:
    cv2 = None


def quantize_colors(image, k=12):
    """Riduce i colori dell'immagine a k colori netti tramite clustering k-means."""
    data = np.float32(image).reshape((-1, 3))
    k = min(k, len(data))
    unique_count = len(np.unique(image.reshape(-1, 3), axis=0))
    if unique_count <= k:
        return image
    criteria = (cv2.TERM_CRITERIA_EPS + cv2.TERM_CRITERIA_MAX_ITER, 20, 1.0)
    _, labels, centers = cv2.kmeans(
        data, k, None, criteria, 10, cv2.KMEANS_PP_CENTERS
    )
    centers = np.uint8(centers)
    quantized = centers[labels.flatten()]
    return quantized.reshape(image.shape)


def resize_to_grid(image, cols=None, rows=None):
    """Ridimensiona l'immagine al numero desiderato di pixel per riga (cols) o colonna (rows)."""
    h, w = image.shape[:2]
    if cols is None and rows is None:
        return image
    if cols is not None and rows is not None:
        new_w = max(1, int(cols))
        new_h = max(1, int(rows))
    elif cols is not None:
        new_w = max(1, int(cols))
        new_h = max(1, int(round(h * (new_w / w))))
    else:
        new_h = max(1, int(rows))
        new_w = max(1, int(round(w * (new_h / h))))
    interp = cv2.INTER_AREA if new_w < w else cv2.INTER_NEAREST
    return cv2.resize(image, (new_w, new_h), interpolation=interp)


def find_pixel_size(image, tolerance=15):
    h, w, _ = image.shape
    horizontal_count = 1
    vertical_count = 1
    horizontal_sizes = []
    vertical_sizes = []
    horizontal_gap = 0
    vertical_gap = 0
    img_int = image.astype(np.int16)
    for i in range(1, w):
        if np.any(np.abs(img_int[:, i, :] - img_int[:, i - 1, :]) > tolerance):
            horizontal_count += 1
            if horizontal_gap > 0:
                horizontal_sizes.append(horizontal_gap)
                horizontal_gap = 0
        else:
            horizontal_gap += 1
    for i in range(1, h):
        if np.any(np.abs(img_int[i, :, :] - img_int[i - 1, :, :]) > tolerance):
            vertical_count += 1
            if vertical_gap > 0:
                vertical_sizes.append(vertical_gap)
                vertical_gap = 0
        else:
            vertical_gap += 1
    pixel_size = max(1, min(w // horizontal_count, h // vertical_count))
    return pixel_size


def insert_grid(image, pixel_size, grid_color=(25, 25, 25), thickness=2):
    h, w, _ = image.shape
    new_w = w + (w // pixel_size) * thickness
    new_h = h + (h // pixel_size) * thickness
    new_image = np.zeros((new_h, new_w, 3), dtype=np.uint8)
    for y in range(h):
        for x in range(w):
            new_x = x + x // pixel_size * thickness
            new_y = y + y // pixel_size * thickness
            new_image[new_y:new_y+1, new_x:new_x+1] = image[y, x]
            if (x + 1) % pixel_size == 0 and x + 1 < w:
                new_image[new_y:new_y+1, new_x+1:new_x+1+thickness] = grid_color
            if (y + 1) % pixel_size == 0 and y + 1 < h:
                new_image[new_y+1:new_y+1+thickness, new_x:new_x+1] = grid_color
    return new_image


def scale_pixel_art(image, min_size_pixels):
    h, w, _ = image.shape
    if h >= min_size_pixels and w >= min_size_pixels:
        return image, 1
    scale_factor = int(np.ceil(max(min_size_pixels / h, min_size_pixels / w)))
    new_h = h * scale_factor
    new_w = w * scale_factor
    scaled_image = np.zeros((new_h, new_w, 3), dtype=np.uint8)
    for y in range(h):
        for x in range(w):
            scaled_image[y * scale_factor:(y + 1) * scale_factor, x * scale_factor:(x + 1) * scale_factor] = image[y, x]
    return scaled_image, scale_factor


def create_color_palette(image, square_size_inches=3, ppi=100, grid_color=(25, 25, 25), outline_thickness=2, max_colors_per_row=4, row_space_inches=0.5):
    unique_colors = np.unique(image.reshape(-1, image.shape[-1]), axis=0)
    unique_colors = [tuple(color) for color in unique_colors.tolist()]
    if grid_color in unique_colors:
        unique_colors.remove(grid_color)
    square_size_pixels = square_size_inches * ppi
    margin_pixels = square_size_pixels // 4
    count_space_pixels = square_size_pixels // 2
    row_space_pixels = int(row_space_inches * ppi)
    num_rows = max(1, int(np.ceil(len(unique_colors) / max_colors_per_row)))
    canvas_width = (square_size_pixels + margin_pixels * 2) * max_colors_per_row + count_space_pixels * (max_colors_per_row - 1)
    canvas_height = (square_size_pixels + margin_pixels * 2 + row_space_pixels) * num_rows - row_space_pixels
    max_empty_space = int(canvas_height * 0.1)
    canvas_height = min(canvas_height + max_empty_space, canvas_height * 2)
    palette_image = np.ones((canvas_height, canvas_width, 3), dtype=np.uint8) * 255
    for idx, color in enumerate(unique_colors):
        row = idx // max_colors_per_row
        col = idx % max_colors_per_row
        x_start = (square_size_pixels + margin_pixels * 2 + count_space_pixels) * col + margin_pixels
        y_start = margin_pixels + row * (square_size_pixels + margin_pixels * 2 + row_space_pixels)
        palette_image[y_start:y_start + square_size_pixels, x_start:x_start + square_size_pixels] = color
        palette_image[y_start:y_start + outline_thickness, x_start:x_start + square_size_pixels] = 255 - palette_image[y_start:y_start + outline_thickness, x_start:x_start + square_size_pixels]
        palette_image[y_start + square_size_pixels - outline_thickness:y_start + square_size_pixels, x_start:x_start + square_size_pixels] = 255 - palette_image[y_start + square_size_pixels - outline_thickness:y_start + square_size_pixels, x_start:x_start + square_size_pixels]
        palette_image[y_start:y_start + square_size_pixels, x_start:x_start + outline_thickness] = 255 - palette_image[y_start:y_start + square_size_pixels, x_start:x_start + outline_thickness]
        palette_image[y_start:y_start + square_size_pixels, x_start + square_size_pixels - outline_thickness:x_start + square_size_pixels] = 255 - palette_image[y_start:y_start + square_size_pixels, x_start + square_size_pixels - outline_thickness:x_start + square_size_pixels]
    return palette_image


def chiedi_impostazioni():
    """Chiede i parametri di generazione all'utente tramite terminale."""
    print("=== GENERATORE PIXEL ART E PALETTE ===")
    percorso = input("Nome file immagine [Invio per 'IMG_9698.png']: ").strip()
    if not percorso:
        percorso = "IMG_9698.png"
    while True:
        scelta = input("Vuoi impostare i pixel per (R)iga o per (C)olonna? [R/C, default R]: ").strip().lower()
        if scelta in ("", "r", "riga"):
            modalita = "riga"
            break
        elif scelta in ("c", "colonna"):
            modalita = "colonna"
            break
        print("Scelta non valida: digita 'R' per riga oppure 'C' per colonna.")
    while True:
        direzione = "per riga (larghezza)" if modalita == "riga" else "per colonna (altezza)"
        val_pixel = input(f"Quanti pixel {direzione} vuoi usare? [default 48]: ").strip()
        if not val_pixel:
            num_pixel = 48
            break
        if val_pixel.isdigit() and int(val_pixel) > 0:
            num_pixel = int(val_pixel)
            break
        print("Inserisci un numero intero maggiore di 0.")
    while True:
        val_colori = input("Quanti colori vuoi avere nella palette? [default 12]: ").strip()
        if not val_colori:
            num_colori = 12
            break
        if val_colori.isdigit() and int(val_colori) > 0:
            num_colori = int(val_colori)
            break
        print("Inserisci un numero intero maggiore di 0.")
    pixel_per_riga = num_pixel if modalita == "riga" else None
    pixel_per_colonna = num_pixel if modalita == "colonna" else None
    return percorso, pixel_per_riga, pixel_per_colonna, num_colori


def mostra_risultati(grid_image, color_palette_image):
    """Mostra a schermo la pixel art generata e la palette."""
    try:
        cv2.namedWindow("Pixel Art", cv2.WINDOW_NORMAL)
        cv2.namedWindow("Palette Colori", cv2.WINDOW_NORMAL)
        cv2.imshow("Pixel Art", grid_image)
        cv2.imshow("Palette Colori", color_palette_image)
        print("\nPremi un tasto qualsiasi su una delle finestre immagine per chiudere...")
        cv2.waitKey(0)
        cv2.destroyAllWindows()
    except cv2.error:
        # Fallback per editor web o notebook senza finestre native OpenCV
        try:
            import matplotlib.pyplot as plt
            fig, axes = plt.subplots(1, 2, figsize=(10, 5))
            axes[0].imshow(cv2.cvtColor(grid_image, cv2.COLOR_BGR2RGB))
            axes[0].set_title("Pixel Art")
            axes[0].axis("off")
            axes[1].imshow(cv2.cvtColor(color_palette_image, cv2.COLOR_BGR2RGB))
            axes[1].set_title("Palette Colori")
            axes[1].axis("off")
            plt.tight_layout()
            plt.show()
        except ImportError:
            print("\nAmbiente senza anteprima grafica: apri i file salvati per vedere le immagini.")


# programma completo pixel.py (nell'originale si chiamava main)
def main_pixel():
    input_image_path, pixel_per_riga, pixel_per_colonna, num_colors = chiedi_impostazioni()
    output_image_path = "IMG_grid.png"
    color_palette_path = "IMG_palette.png"
    min_size_pixels = 576
    grid_color = (25, 25, 25)
    image = cv2.imread(input_image_path)
    if image is None:
        print(f"\nErrore: impossibile trovare o aprire '{input_image_path}'.")
        return
    print("\nElaborazione in corso...")
    # 1. Ridimensiona in base a pixel_per_riga o pixel_per_colonna
    work_image = resize_to_grid(image, cols=pixel_per_riga, rows=pixel_per_colonna)
    # 2. Quantizza i colori con k-means
    clean_pixel_art = quantize_colors(work_image, k=num_colors)
    # 3. Ingrandisce i blocchi e applica la griglia esatta
    scaled_image, scale_factor = scale_pixel_art(clean_pixel_art, min_size_pixels)
    pixel_size = scale_factor if (pixel_per_riga or pixel_per_colonna) else find_pixel_size(scaled_image, tolerance=0)
    grid_image = insert_grid(scaled_image, pixel_size, grid_color=grid_color)
    cv2.imwrite(output_image_path, grid_image)
    # 4. Genera la palette escludendo il colore della griglia
    color_palette_image = create_color_palette(grid_image, grid_color=grid_color)
    cv2.imwrite(color_palette_path, color_palette_image)
    grid_h, grid_w = clean_pixel_art.shape[:2]
    print(f"\nFatto! Griglia generata: {grid_w} pixel/riga x {grid_h} pixel/colonna")
    print(f"Immagine con griglia salvata come: {output_image_path}")
    print(f"Palette colori salvata come: {color_palette_path}")
    # 5. Mostra le immagini a schermo
    mostra_risultati(grid_image, color_palette_image)
