/* prove di testo.h: dati con risposta nota; il dato alterato deve dare un altro risultato */
#include <mialib/mialib.h>

static int ok = 0, tot = 0;
static void prova(const char *nome, int cond) { tot++; if (cond) ok++; else printf("FALLITA %s\n", nome); }

static void scrivi(const char *nome, const char *t) { FILE *f = fopen(nome, "wb"); fputs(t, f); fclose(f); }

int main(void) {
    srand(1);
    scrivi("t1.txt", "abcabcabcabcabcabcabcabc");
    char *t = genera_testo("t1.txt", "ab", 7, 2);
    prova("periodico", t && strcmp(t, "abcabcabc") == 0);
    free(t);
    scrivi("t1.txt", "abdabdabdabdabdabdabdabd");
    t = genera_testo("t1.txt", "ab", 7, 2);
    prova("alterato", t && strcmp(t, "abcabcabc") != 0);
    free(t);
    t = genera_testo("t1.txt", "ab");
    prova("default 400", t && strlen(t) == 402);
    free(t);
    prova("file mancante", genera_testo("non_esiste.txt", "a") == NULL);
    scrivi("t2.tex", "pre{ambolo}\n\\begin{document}\nx}y}x}y}x{y}x{y}x}y}x{y}x}y}x}y}");
    int bene = 1;
    for (int s = 0; s < 200; s++) {
        srand((unsigned)s);
        t = genera_testo("t2.tex", "x", 100, 3);
        int b = 0;
        for (char *c = t; *c; c++) {
            if (*c == '{') b++;
            else if (*c == '}') b--;
            if (b < 0 || *c == '~' || *c == 'p') bene = 0;
        }
        if (b != 0) bene = 0;
        free(t);
    }
    prova("latex graffe", bene);
    remove("t1.txt");
    remove("t2.tex");
    printf("%d/%d\n", ok, tot);
    return ok != tot;
}
