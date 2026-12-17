/*
 * Generatore di file di input per progetto-api.c
 *
 * Uso:   genera_test <numero_righe> <file_output> [seed]
 * Es.:   genera_test 1000000 test/grande.txt 42
 *
 * Il file generato e' sempre valido per il programma:
 *  - le distanze sono uniche e crescenti per "slot" (slot i -> distanza i*10 + jitter)
 *  - pianifica-percorso usa solo stazioni esistenti e vicine tra loro,
 *    cosi' il percorso non supera mai le 1000 tappe previste dal programma
 *  - al massimo 512 auto per stazione, righe < 10000 caratteri
 * Stesso seed => stesso file (utile per confrontare tempi tra PC diversi).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_AUTO 512
#define MAX_PIANIFICA 250
#define FINESTRA_PIANIFICA 300 /* distanza massima (in slot) tra partenza e arrivo */

static unsigned long long stato_rng;

static unsigned int rnd(void) { /* xorshift64*: veloce e uguale su ogni OS */
    stato_rng ^= stato_rng >> 12;
    stato_rng ^= stato_rng << 25;
    stato_rng ^= stato_rng >> 27;
    return (unsigned int)((stato_rng * 2685821657736338717ULL) >> 32);
}

static int tra(int a, int b) { return a + (int)(rnd() % (unsigned int)(b - a + 1)); }

static int autonomia_casuale(void) {
    int r = tra(1, 100);
    if (r <= 70) return tra(0, 60);      /* auto "normali"          */
    if (r <= 97) return tra(60, 200);    /* auto a lunga autonomia */
    return tra(200, 1000);               /* rare super-auto        */
}

static int numero_auto_casuale(void) {
    int r = tra(1, 1000);
    if (r <= 20) return 0;               /* stazioni vuote */
    if (r <= 990) return tra(1, 25);
    return tra(26, MAX_AUTO);            /* qualche stazione enorme */
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Uso: %s <numero_righe> <file_output> [seed]\n", argv[0]);
        return 1;
    }
    long righe = atol(argv[1]);
    const char *nome = argv[2];
    stato_rng = (argc > 3) ? strtoull(argv[3], NULL, 10) : 42ULL;
    if (stato_rng == 0) stato_rng = 42ULL;
    if (righe <= 0) { fprintf(stderr, "numero_righe deve essere > 0\n"); return 1; }

    /* Ogni slot e' una possibile stazione: distanza = slot*10 + jitter[slot] */
    long slot_max = righe / 2 + 1000;
    if (slot_max > 200000000L) slot_max = 200000000L; /* resta dentro un int */
    unsigned char *esiste = calloc((size_t)slot_max, 1);
    unsigned char *jitter = malloc((size_t)slot_max);
    long *attive = malloc(sizeof(long) * (size_t)slot_max); /* elenco slot con stazione */
    long *pos_in_attive = malloc(sizeof(long) * (size_t)slot_max);
    if (!esiste || !jitter || !attive || !pos_in_attive) { fprintf(stderr, "memoria insufficiente\n"); return 1; }
    for (long i = 0; i < slot_max; i++) jitter[i] = (unsigned char)(rnd() % 10);
    long n_attive = 0;

    FILE *f = fopen(nome, "wb");
    if (!f) { perror(nome); return 1; }
    static char buf[1 << 20];
    setvbuf(f, buf, _IOFBF, sizeof buf);

    /* pianifica-percorso costa O(numero stazioni) nel programma (reset dell'albero):
     * ne generiamo al massimo ~MAX_PIANIFICA per file, cosi' anche milioni di righe
     * girano in pochi secondi. Le altre operazioni scalano liberamente. */
    long obiettivo_pianifica = righe / 25;
    if (obiettivo_pianifica > MAX_PIANIFICA) obiettivo_pianifica = MAX_PIANIFICA;

    long cont[5] = {0};
    for (long r = 0; r < righe; r++) {
        int p = tra(1, 960);
        if ((long)(rnd() % (unsigned long)righe) < obiettivo_pianifica) p = 1000;
        /* nei primi 20% delle righe si costruisce soprattutto l'autostrada */
        else if (r < righe / 5 || n_attive < 50) p = (p <= 900) ? 1 : p;

        if (p <= 380) { /* aggiungi-stazione (a volte su uno slot gia' occupato -> "non aggiunta") */
            long s = (long)(((unsigned long long)rnd() << 32 | rnd()) % (unsigned long long)slot_max);
            int n = numero_auto_casuale();
            fprintf(f, "aggiungi-stazione %ld %d", s * 10 + jitter[s], n);
            for (int k = 0; k < n; k++) fprintf(f, " %d", autonomia_casuale());
            fputc('\n', f);
            if (!esiste[s]) { esiste[s] = 1; pos_in_attive[s] = n_attive; attive[n_attive++] = s; }
            cont[0]++;
        } else if (p <= 700) { /* aggiungi-auto */
            long s = n_attive ? attive[rnd() % n_attive] : 0;
            if (tra(1, 20) == 1) s = (long)(rnd() % slot_max); /* ogni tanto stazione inesistente */
            fprintf(f, "aggiungi-auto %ld %d\n", s * 10 + jitter[s], autonomia_casuale());
            cont[1]++;
        } else if (p <= 880) { /* rottama-auto (spesso fallisce: va bene, e' un caso da gestire) */
            long s = n_attive ? attive[rnd() % n_attive] : 0;
            fprintf(f, "rottama-auto %ld %d\n", s * 10 + jitter[s], tra(0, 60));
            cont[2]++;
        } else if (p <= 960) { /* demolisci-stazione */
            if (n_attive > 100 && tra(1, 4) > 1) {
                long idx = (long)(rnd() % n_attive), s = attive[idx];
                attive[idx] = attive[--n_attive]; pos_in_attive[attive[idx]] = idx;
                esiste[s] = 0;
                fprintf(f, "demolisci-stazione %ld\n", s * 10 + jitter[s]);
            } else {
                long s = (long)(rnd() % slot_max);
                fprintf(f, "demolisci-stazione %ld\n", s * 10 + jitter[s]);
                if (esiste[s]) { /* era davvero presente: aggiorna lo stato */
                    long idx = pos_in_attive[s];
                    attive[idx] = attive[--n_attive]; pos_in_attive[attive[idx]] = idx;
                    esiste[s] = 0;
                }
            }
            cont[3]++;
        } else { /* pianifica-percorso tra due stazioni esistenti e vicine */
            if (n_attive < 2) { r--; continue; }
            long a = attive[rnd() % n_attive], b = -1;
            for (int t = 0; t < 50 && b < 0; t++) {
                long c = a + tra(-FINESTRA_PIANIFICA, FINESTRA_PIANIFICA);
                if (c >= 0 && c < slot_max && c != a && esiste[c]) b = c;
            }
            if (b < 0) { r--; continue; }
            fprintf(f, "pianifica-percorso %ld %ld\n", a * 10 + jitter[a], b * 10 + jitter[b]);
            cont[4]++;
        }
    }
    fclose(f);
    fprintf(stderr,
            "Creato %s: %ld righe (stazioni %ld, aggiungi-auto %ld, rottama %ld, demolisci %ld, pianifica %ld)\n",
            nome, righe, cont[0], cont[1], cont[2], cont[3], cont[4]);
    free(esiste); free(jitter); free(attive); free(pos_in_attive);
    return 0;
}
