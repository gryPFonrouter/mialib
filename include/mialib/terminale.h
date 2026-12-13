/*
 * terminale.h - input da terminale, ANSI, Ctrl+C, tempo (game_of_life.c, benchmark_tempi.c)
 */
#ifndef MIALIB_TERMINALE_H
#define MIALIB_TERMINALE_H

#include "comune.h"

/* ===================================================================== */
/* 6. INPUT DA TERMINALE, ANSI, TEMPO (game_of_life.c, benchmark_tempi.c) */
/* ===================================================================== */

#ifdef _WIN32
#include <windows.h>
#define SLEEP_MS(ms) Sleep(ms)
static void enable_ansi(void) {
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD mode = 0;
	if (GetConsoleMode(hOut, &mode)) {
		SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
	}
}
#else
#include <unistd.h>
#define SLEEP_MS(ms) usleep((ms) * 1000)
static void enable_ansi(void) {}
#endif

// flag di terminazione su Ctrl+C: signal(SIGINT, handle_sigint); poi while (running) {...}
static volatile sig_atomic_t running = 1;

static void handle_sigint(int sig) {
	(void)sig;
	running = 0;
}

// toglie \n e \r finali da una stringa
static void trim_newline(char *s) {
	size_t len = strlen(s);
	while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
		s[--len] = '\0';
	}
}

// chiede un intero con valore predefinito e intervallo, ripete finche' valido
static int ask_int(const char *prompt, int default_val, int min_val, int max_val) {
	char buf[64];
	while (1) {
		printf("%s [%d]: ", prompt, default_val);
		fflush(stdout);
		if (!fgets(buf, sizeof(buf), stdin)) return default_val;
		trim_newline(buf);
		if (buf[0] == '\0') return default_val;
		char *endptr = NULL;
		long val = strtol(buf, &endptr, 10);
		if (*endptr == '\0' && val >= min_val && val <= max_val) {
			return (int)val;
		}
		printf("  Valore non valido. Inserisci un intero tra %d e %d.\n", min_val, max_val);
	}
}

// chiede un double con valore predefinito e intervallo
static double ask_double(const char *prompt, double default_val, double min_val, double max_val) {
	char buf[64];
	while (1) {
		printf("%s [%.1f]: ", prompt, default_val);
		fflush(stdout);
		if (!fgets(buf, sizeof(buf), stdin)) return default_val;
		trim_newline(buf);
		if (buf[0] == '\0') return default_val;
		char *endptr = NULL;
		double val = strtod(buf, &endptr);
		if (*endptr == '\0' && val >= min_val && val <= max_val) {
			return val;
		}
		printf("  Valore non valido. Inserisci un numero tra %.1f e %.1f.\n", min_val, max_val);
	}
}

// chiede si'/no (s/y, n) con predefinito
static int ask_bool(const char *prompt, int default_val) {
	char buf[32];
	while (1) {
		printf("%s (s/n) [%c]: ", prompt, default_val ? 's' : 'n');
		fflush(stdout);
		if (!fgets(buf, sizeof(buf), stdin)) return default_val;
		trim_newline(buf);
		if (buf[0] == '\0') return default_val;
		char c = (char)tolower((unsigned char)buf[0]);
		if (c == 's' || c == 'y') return 1;
		if (c == 'n') return 0;
		printf("  Rispondi con 's' (si) oppure 'n' (no).\n");
	}
}

// chiede un carattere (primo della riga) con predefinito
static char ask_char(const char *prompt, char default_val) {
	char buf[32];
	printf("%s [%c]: ", prompt, default_val);
	fflush(stdout);
	if (!fgets(buf, sizeof(buf), stdin)) return default_val;
	trim_newline(buf);
	return (buf[0] != '\0') ? buf[0] : default_val;
}

// tempo monotonico in secondi (double) con clock_gettime
static double ora_secondi(void) {
	struct timespec t;
	clock_gettime(CLOCK_MONOTONIC, &t);
	return (double)t.tv_sec + 1e-9 * (double)t.tv_nsec;
}

#endif /* MIALIB_TERMINALE_H */
