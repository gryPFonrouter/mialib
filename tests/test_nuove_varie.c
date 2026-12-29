/* prove del blocco 5: picco di Fourier, cartella, operazioni vettoriali, raggio e collisioni a N corpi */
#include <mialib/mialib.h>

static int ok = 0, tot = 0;
static void prova(const char *nome, int cond) { tot++; if (cond) ok++; else printf("FALLITA %s\n", nome); }

int main(void) {
    double f[100];
    for (int i = 0; i < 100; i++) f[i] = sin(7 * 2.0 * M_PI * i / 100);
    prova("picco 7", fabs(fourier_picco(f, 100, 0, 10) - 7) < 0.02);
    prova("picco default", fabs(fourier_picco(f, 100) - 7) < 0.02);
    for (int i = 0; i < 100; i++) f[i] = sin(3 * 2.0 * M_PI * i / 100);
    prova("picco alterato", fabs(fourier_picco(f, 100, 0, 10, 0.01) - 3) < 0.06);

    prova("cartella nuova", crea_cartella("prova_cartella"));
    prova("cartella esiste", crea_cartella("prova_cartella"));
    prova("cartella impossibile", !crea_cartella("manca/dentro"));
    remove("prova_cartella");

    double x[4] = {1, 2, 3, 4}, v[4] = {0.5, 1, 1.5, 2}, r[4], k = 2;
    OPERAZIONE_VETTORIALE(r, x, v, a + b * k);
    prova("vettoriale", r[0] == 2 && r[3] == 8);
    double *pr_ = r;
    OPERAZIONE_VETTORIALE(pr_, x, v, a * b + (double)i, 4);
    prova("vettoriale n", r[1] == 3 && r[3] == 11);

    double M[2] = {1, 1}, pos[4] = {0, 0, 2, 0}, C[4], h[1] = {0}, d[1];
    ncorpi_t s = {.nc = 2, .dim = 2, .mass = M, .G = 1, .dcoll = 0};
    acc_n(&s, C, pos);
    prova("attrazione", fabs(C[0] - 0.25) < 1e-12);
    s.raggio = 1.5;
    acc_n(&s, C, pos);
    prova("oltre il raggio", C[0] == 0 && C[2] == 0);
    s.dcoll = 1.0;
    double passi[5] = {2, 0.8, 0.5, 0.9, 2};
    int eventi = 0;
    for (int n = 0; n < 5; n++) {
        pos[2] = passi[n];
        distanze_n(&s, d, pos);
        if (n == 4) prova("r_min", h[0] == 0.5);
        eventi += collisioni_n(&s, h, n, d);
    }
    prova("un incontro", eventi == 1);
    printf("%d/%d\n", ok, tot);
    return ok != tot;
}
