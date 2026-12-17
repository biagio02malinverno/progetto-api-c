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

## Come farlo partire

Requisito: **gcc** (Windows: `winget install BrechtSanders.WinLibs.POSIX.UCRT`, poi riapri il terminale).

**Windows: doppio click su `esegui.bat`.** Lo script:
1. compila `src/progetto-api.c` in `build/`;
2. esegue il programma sul file **`test/input.txt` (1000 comandi)** e stampa le 1000 risposte;
3. le confronta con `test/input.atteso` e scrive `OK` se sono tutte giuste.

Linux / Git Bash: `./esegui.sh`.

**Da VS Code:** apri la cartella, poi `Ctrl+Shift+B` (= compila ed esegui su `test/input.txt`).
`F5` avvia il debug passo-passo sullo stesso file (serve gdb).

> Il programma legge i comandi da tastiera (`stdin`): se lo lanci da solo, senza `< test/input.txt`,
> resta in attesa che tu scriva i comandi. Non è bloccato: puoi scriverli a mano, e una riga vuota lo chiude.

A mano:

```bash
gcc -O2 -o build/progetto-api src/progetto-api.c
./build/progetto-api < test/input.txt
```

## Il file di test

`test/input.txt` contiene 1000 comandi: 286 `aggiungi-stazione`, 174 `aggiungi-auto`, 129 `rottama-auto`,
73 `demolisci-stazione` e 338 `pianifica-percorso`, inclusi i casi che falliscono (stazione già esistente,
auto inesistente, …). I percorsi vanno da 2 a oltre 10 tappe, sia in avanti che all'indietro.

Le risposte in `test/input.atteso` sono state controllate con un simulatore indipendente: risposte di
aggiunta/demolizione/rottamazione, validità di ogni percorso (ogni salto entro l'autonomia massima della
stazione di partenza) e numero minimo di tappe.

Il codice in `src/progetto-api.c` è quello originale consegnato, senza modifiche.
