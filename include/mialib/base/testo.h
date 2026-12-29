/*
 * testo.h - generatore di testo a catena di Markov sui caratteri (fusione dei due programmi "carica_file / ORDER 6"
 * e "add_transition / MAX_ORDER 10 per LaTeX").
 *   char *t = genera_testo("dati.txt", "Nel mezzo ");            // poi free(t)
 *   char *t = genera_testo("dati.txt", "Nel mezzo ", 800);       // n caratteri
 *   char *t = genera_testo("dati.txt", "Nel mezzo ", 800, 6);    // contesto di 6 caratteri
 * Si parte dal contesto piu' lungo (ordine) e si scende fino a 1. Se il file contiene \begin{document} si usa solo il
 * corpo e le graffe restano bilanciate. n = 0: 400 caratteri (1800 per LaTeX). Casualita': rand() (chiamare srand).
 * Per generare piu' volte dallo stesso file: addestra_testo, genera_da_modello, libera_testo.
 */
#ifndef MIALIB_TESTO_H
#define MIALIB_TESTO_H

#include "comune.h"

#define MIALIB_HASH_SIZE 131072

typedef struct nodo_testo {
    const char *ctx;               /* punta dentro il corpus */
    int len, total, num;           /* num: quanti caratteri successivi diversi */
    unsigned char *car;
    int *freq;
    struct nodo_testo *next;
} nodo_testo_t;

typedef struct {
    char *corpus;
    size_t len;
    int ordine, latex;
    nodo_testo_t **table;
} modello_testo_t;

static char *carica_file(const char *nome, size_t *len) {
    FILE *f = fopen(nome, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    rewind(f);
    char *buf = (sz >= 0) ? (char *)malloc((size_t)sz + 1) : NULL;
    if (!buf) { fclose(f); return NULL; }
    *len = fread(buf, 1, (size_t)sz, f);
    buf[*len] = '\0';
    fclose(f);
    return buf;
}

/* estrae solo il corpo dopo \begin{document} se presente; *latex = 1 se c'era */
static char *carica_corpo_latex(const char *nome, size_t *len, int *latex) {
    char *buf = carica_file(nome, len);
    if (!buf) return NULL;
    char *start = strstr(buf, "\\begin{document}");
    if (latex) *latex = start != NULL;
    if (start) {
        start += strlen("\\begin{document}");
        *len -= (size_t)(start - buf);
        memmove(buf, start, *len + 1);
    }
    return buf;
}

static unsigned int hash_ctx(const char *s, int len) {   /* FNV-1a */
    unsigned int h = 2166136261u;
    for (int i = 0; i < len; i++) {
        h ^= (unsigned char)s[i];
        h *= 16777619u;
    }
    return h & (MIALIB_HASH_SIZE - 1);
}

static nodo_testo_t *find_node(const modello_testo_t *m, const char *ctx, int len) {
    for (nodo_testo_t *n = m->table[hash_ctx(ctx, len)]; n; n = n->next)
        if (n->len == len && memcmp(n->ctx, ctx, (size_t)len) == 0) return n;
    return NULL;
}

/* 1 se riuscito, 0 se manca memoria */
static int add_transition(modello_testo_t *m, const char *ctx, int len, unsigned char next_c) {
    nodo_testo_t *n = find_node(m, ctx, len);
    if (!n) {
        unsigned int h = hash_ctx(ctx, len);
        n = (nodo_testo_t *)calloc(1, sizeof *n);
        if (!n) return 0;
        n->ctx = ctx;
        n->len = len;
        n->next = m->table[h];
        m->table[h] = n;
    }
    int i = 0;
    while (i < n->num && n->car[i] < next_c) i++;          /* caratteri in ordine crescente */
    if (i == n->num || n->car[i] != next_c) {
        unsigned char *c = (unsigned char *)realloc(n->car, (size_t)n->num + 1);
        if (!c) return 0;
        n->car = c;
        int *f = (int *)realloc(n->freq, ((size_t)n->num + 1) * sizeof *f);
        if (!f) return 0;
        n->freq = f;
        memmove(c + i + 1, c + i, (size_t)(n->num - i));
        memmove(f + i + 1, f + i, (size_t)(n->num - i) * sizeof *f);
        c[i] = next_c;
        f[i] = 0;
        n->num++;
    }
    n->freq[i]++;
    n->total++;
    return 1;
}

static void libera_testo(modello_testo_t *m) {
    if (!m) return;
    if (m->table)
        for (int h = 0; h < MIALIB_HASH_SIZE; h++)
            for (nodo_testo_t *n = m->table[h], *next; n; n = next) {
                next = n->next;
                free(n->car);
                free(n->freq);
                free(n);
            }
    free(m->table);
    free(m->corpus);
    free(m);
}

/* indicizza tutte le sottostringhe di lunghezza da 1 a ordine; NULL se il file manca o e' troppo corto */
static modello_testo_t *addestra_testo(const char *file, int ordine) {
    if (ordine <= 0) ordine = 10;
    modello_testo_t *m = (modello_testo_t *)calloc(1, sizeof *m);
    if (!m) return NULL;
    m->ordine = ordine;
    m->corpus = carica_corpo_latex(file, &m->len, &m->latex);
    m->table = (nodo_testo_t **)calloc(MIALIB_HASH_SIZE, sizeof *m->table);
    if (!m->corpus || !m->table || m->len <= (size_t)ordine) { libera_testo(m); return NULL; }
    for (int k = 1; k <= ordine; k++)
        for (size_t i = 0; i + (size_t)k < m->len; i++)
            if (!add_transition(m, m->corpus + i, k, (unsigned char)m->corpus[i + (size_t)k])) {
                libera_testo(m);
                return NULL;
            }
    return m;
}

/* restituisce inizio + n caratteri generati (da liberare con free) */
static char *genera_da_modello(const modello_testo_t *m, const char *inizio, int n) {
    if (!m) return NULL;
    if (!inizio) inizio = "";
    if (n <= 0) n = m->latex ? 1800 : 400;
    size_t out_len = strlen(inizio), brace_balance = 0;
    for (size_t i = 0; i < out_len; i++) {
        if (inizio[i] == '{') brace_balance++;
        else if (inizio[i] == '}' && brace_balance) brace_balance--;
    }
    /* spazio per il testo e per le graffe da chiudere alla fine */
    char *out = (char *)malloc(2 * (out_len + (size_t)n) + 1);
    if (!out) return NULL;
    memcpy(out, inizio, out_len);
    for (int step = 0; step < n; step++) {
        int chosen = -1;
        for (int k = m->ordine; k >= 1 && chosen == -1; k--) {
            if ((int)out_len < k) continue;
            const nodo_testo_t *nodo = find_node(m, out + out_len - k, k);
            if (!nodo) continue;
            /* in LaTeX non si chiude una graffa se non ce ne sono di aperte */
            int vietata = (m->latex && brace_balance == 0) ? '}' : -1;
            int totale = nodo->total;
            for (int i = 0; i < nodo->num; i++)
                if (nodo->car[i] == vietata) totale -= nodo->freq[i];
            if (totale <= 0) continue;
            int r = rand() % totale, acc = 0;
            for (int i = 0; i < nodo->num; i++) {
                if (nodo->car[i] == vietata) continue;
                acc += nodo->freq[i];
                if (r < acc) { chosen = nodo->car[i]; break; }
            }
        }
        if (chosen == -1)   /* contesto mai visto */
            chosen = m->latex ? ' ' : (unsigned char)m->corpus[(size_t)rand() % m->len];
        if (chosen == '{') brace_balance++;
        else if (chosen == '}' && brace_balance) brace_balance--;
        out[out_len++] = (char)chosen;
    }
    if (m->latex)
        while (brace_balance > 0) { out[out_len++] = '}'; brace_balance--; }
    out[out_len] = '\0';
    return out;
}

static char *genera_testo_completo(const char *file, const char *inizio, int n, int ordine) {
    modello_testo_t *m = addestra_testo(file, ordine);
    char *out = genera_da_modello(m, inizio, n);
    libera_testo(m);
    return out;
}

#define MIALIB_SCEGLI_TESTO(_1, _2, _3, _4, NOME, ...) NOME
#define MIALIB_TESTO_2(f, i) genera_testo_completo(f, i, 0, 0)
#define MIALIB_TESTO_3(f, i, n) genera_testo_completo(f, i, n, 0)
#define MIALIB_TESTO_4(f, i, n, o) genera_testo_completo(f, i, n, o)
#define genera_testo(...) \
    MIALIB_SCEGLI_TESTO(__VA_ARGS__, MIALIB_TESTO_4, MIALIB_TESTO_3, MIALIB_TESTO_2, 0)(__VA_ARGS__)

#endif /* MIALIB_TESTO_H */
