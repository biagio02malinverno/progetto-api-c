#!/usr/bin/env bash
# macOS / Linux: compila il programma e lo esegue sul file test/input.txt (1000 righe)
cd "$(dirname "$0")"
mkdir -p build
echo "== Compilazione di src/progetto-api.c =="
gcc -O2 -o build/progetto-api src/progetto-api.c || { echo "ERRORE di compilazione"; exit 1; }
echo "== Esecuzione su test/input.txt =="
./build/progetto-api < test/input.txt > build/output.txt
cat build/output.txt
echo; echo "== Confronto con test/input.atteso =="
if diff -q --strip-trailing-cr test/input.atteso build/output.txt >/dev/null; then
  echo "OK: tutte le 1000 risposte sono uguali a quelle attese"
else
  echo "DIVERSO dall'output atteso: confronta build/output.txt con test/input.atteso"; exit 1
fi
