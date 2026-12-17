# Progetto API – Percorso più breve in autostrada (C)

Progetto della **Prova Finale di Algoritmi e Principi dell'Informatica** (Politecnico di Milano).

Un'autostrada è una sequenza di stazioni di servizio, ognuna identificata dalla sua distanza dall'inizio
e dotata di un parco di auto elettriche con una certa autonomia. Il programma legge comandi da `stdin`
e deve trovare il percorso con **meno tappe** tra due stazioni (a parità di tappe, quello con le tappe
più vicine all'inizio dell'autostrada).

| Comando | Esempio | Risposta |
|---|---|---|
| `aggiungi-stazione dist n a1 … an` | `aggiungi-stazione 20 3 5 10 15` | `aggiunta` / `non aggiunta` |
| `demolisci-stazione dist` | `demolisci-stazione 20` | `demolita` / `non demolita` |
| `aggiungi-auto dist autonomia` | `aggiungi-auto 20 40` | `aggiunta` / `non aggiunta` |
| `rottama-auto dist autonomia` | `rottama-auto 20 40` | `rottamata` / `non rottamata` |
| `pianifica-percorso da a` | `pianifica-percorso 20 50` | `20 30 50` / `nessun percorso` |

**Strutture dati:** le stazioni sono in un albero **rosso-nero** ordinato per distanza; ogni stazione ha
a sua volta un albero rosso-nero con le autonomie delle sue auto (la massima si trova in O(log n)).
Il percorso si cerca con una **BFS** che segue l'ordine delle stazioni (`successor` / `predecessor`).

## Avvio rapido (showcase)

Requisito: **gcc**.
- Windows: `winget install BrechtSanders.WinLibs.POSIX.UCRT` (poi riapri il terminale)
- macOS: `xcode-select --install`
- Linux: `sudo apt install build-essential`

Poi, dalla cartella del progetto:

```bash
# Windows (o doppio click su demo.bat)
.\demo.bat

# macOS / Linux / Git Bash
./demo.sh
```

Lo script:
1. compila `src/progetto-api.c` e il generatore `tools/genera_test.c` in `build/`;
2. esegue `test/esempio.txt` e controlla che l'output sia uguale a `test/esempio.atteso`;
3. **genera i file di test grandi** (solo la prima volta):

   | File | Righe | Dimensione |
   |---|---|---|
   | `test/piccolo.txt` | 10.000 | ~0,5 MB |
   | `test/medio.txt` | 100.000 | ~5 MB |
   | `test/grande.txt` | 1.000.000 | ~48 MB |
   | `test/enorme.txt` | 3.000.000 | ~146 MB |

4. esegue il programma su ognuno e mostra **quanti secondi** impiega (output in `output/`).

Tempi misurati su un portatile: 1M righe ≈ 5-10 s, 3M righe ≈ 20-40 s.

Test più grande a piacere: `.\demo.bat -Righe 5000000` oppure `./demo.sh 5000000`.

### Da VS Code

1. `File → Open Folder…` e scegli questa cartella (installa l'estensione C/C++ che VS Code suggerisce).
2. `Ctrl+Shift+B` → esegue la **Demo completa**.
3. `Terminal → Run Task… → Esegui su un file di test`: compila ed esegue su un file a scelta.
4. `F5`: debug passo-passo sull'esempio (servono gdb su Windows/Linux, lldb su macOS).

### A mano

```bash
gcc -O2 -o build/progetto-api src/progetto-api.c
gcc -O2 -o build/genera_test tools/genera_test.c

./build/genera_test 2000000 test/mio.txt 123     # righe, file, seed (stesso seed = stesso file)
./build/progetto-api < test/mio.txt > output/mio.out
```

## Il generatore di test

`tools/genera_test.c` crea input **sempre validi** per il programma:
- distanze uniche (ogni "slot" `i` ha distanza `i*10 + jitter`);
- mix realistico di comandi, inclusi casi che falliscono (stazioni già esistenti, auto inesistenti, …);
- stazioni vuote, stazioni con fino a 512 auto, autonomie piccole, grandi e rarissime "super-auto";
- `pianifica-percorso` solo tra stazioni esistenti e vicine (il programma tiene al massimo 1000 tappe).

Le pianificazioni sono **al massimo ~250 per file**: ognuna costa O(numero di stazioni) perché il
programma azzera i flag `visited` di tutto l'albero (`reset`). Con 500.000 stazioni sono circa 20 ms
a pianificazione: con 40.000 pianificazioni il test da 1M righe impiegava **9 minuti**, con 250 ne
bastano 5-10 secondi. È un buon esempio di dove sta il collo di bottiglia di un algoritmo.

## Note

Rispetto alla consegna originale sono cambiate due righe:
- `#include <malloc.h>` → `#include <stdlib.h>`, così compila anche su macOS;
- `nil->key = 0` in `crea_albero`: una stazione senza auto leggeva come autonomia la chiave del nodo
  sentinella, che non era inizializzata (comportamento indefinito; vedi l'ultima riga di `test/esempio.txt`).
