/*
 * life.h - Game of Life 2D su griglia piatta (game_of_life.c)
 */
#ifndef MIALIB_LIFE_H
#define MIALIB_LIFE_H

#include "comune.h"

/* ===================================================================== */
/* 7. GAME OF LIFE 2D SU GRIGLIA PIATTA (game_of_life.c)                 */
/* ===================================================================== */

// conta i vicini vivi (8 vicini) con bordi toroidali (wrap=1) o chiusi (wrap=0)
static int count_neighbors(const unsigned char *grid, int rows, int cols, int r, int c, int wrap) {
	int count = 0;
	for (int dr = -1; dr <= 1; dr++) {
		for (int dc = -1; dc <= 1; dc++) {
			if (dr == 0 && dc == 0) continue;
			int nr = r + dr;
			int nc = c + dc;
			if (wrap) {
				nr = (nr + rows) % rows;
				nc = (nc + cols) % cols;
			} else if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
				continue;
			}
			count += grid[nr * cols + nc];
		}
	}
	return count;
}

// un passo del Game of Life (regola B3/S23) da grid a next; restituisce il numero di celle vive
static int step(const unsigned char *grid, unsigned char *next, int rows, int cols, int wrap) {
	int alive_count = 0;
	for (int r = 0; r < rows; r++) {
		for (int c = 0; c < cols; c++) {
			int idx = r * cols + c;
			int neighbors = count_neighbors(grid, rows, cols, r, c, wrap);
			unsigned char state = grid[idx]
				? (neighbors == 2 || neighbors == 3)
				: (neighbors == 3);
			next[idx] = state;
			alive_count += state;
		}
	}
	return alive_count;
}

// riempie grid (rows*cols) con esattamente `particles` celle vive in posizioni casuali (Fisher-Yates)
// GENERALIZZATA: era un blocco nel main (richiede srand() prima)
static void init_casuale_esatta(unsigned char *grid, int total, int particles) {
	// Distribuzione casuale esatta tramite Fisher-Yates shuffle
	for (int i = 0; i < total; i++) grid[i] = 0;
	for (int i = 0; i < particles; i++) grid[i] = 1;
	for (int i = total - 1; i > 0; i--) {
		int j = rand() % (i + 1);
		unsigned char tmp = grid[i];
		grid[i] = grid[j];
		grid[j] = tmp;
	}
}

#endif /* MIALIB_LIFE_H */
