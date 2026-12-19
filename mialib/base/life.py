"""
Game of Life 2D (game_of_life.py).
Parte di mialib (vedi guida.md).
"""
import random


#########################################################################
# 4. GAME OF LIFE 2D (game_of_life.py)
#########################################################################

# griglia rows x cols con esattamente `particles` celle vive in posizioni casuali (shuffle di lista piatta)
def init_grid(rows: int, cols: int, particles: int) -> list[list[int]]:
    total = rows * cols
    flat = [1] * particles + [0] * (total - particles)
    random.shuffle(flat)
    return [flat[r * cols : (r + 1) * cols] for r in range(rows)]

# vicini vivi (8) con bordi toroidali (wrap=True) o chiusi (wrap=False)
def count_neighbors(grid: list[list[int]], r: int, c: int, rows: int, cols: int, wrap: bool) -> int:
    total = 0
    for dr in (-1, 0, 1):
        for dc in (-1, 0, 1):
            if dr == 0 and dc == 0:
                continue
            nr, nc = r + dr, c + dc
            if wrap:
                nr %= rows
                nc %= cols
            elif not (0 <= nr < rows and 0 <= nc < cols):
                continue
            total += grid[nr][nc]
    return total

# un passo del Game of Life; restituisce (nuova griglia, numero di vive)
def step(grid: list[list[int]], rows: int, cols: int, wrap: bool) -> tuple[list[list[int]], int]:
    next_grid = [[0] * cols for _ in range(rows)]
    alive = 0
    for r in range(rows):
        for c in range(cols):
            neighbors = count_neighbors(grid, r, c, rows, cols, wrap)
            state = 1 if (neighbors in (2, 3) if grid[r][c] else neighbors == 3) else 0
            next_grid[r][c] = state
            alive += state
    return next_grid, alive
