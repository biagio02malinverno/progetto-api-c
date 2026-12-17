#!/usr/bin/env bash
# Demo completa (macOS / Linux / Git Bash): compila, verifica l'esempio, genera i test grandi e misura i tempi.
# Uso:  ./demo.sh            oppure   ./demo.sh 5000000   (aggiunge un test personalizzato)
set -euo pipefail
cd "$(dirname "$0")"

command -v gcc >/dev/null || { echo "gcc non trovato (macOS: xcode-select --install, Ubuntu: sudo apt install build-essential)"; exit 1; }
mkdir -p build output

echo; echo "== 1. Compilazione =="
gcc -O2 -Wall -o build/progetto-api src/progetto-api.c
gcc -O2 -Wall -o build/genera_test tools/genera_test.c
echo "OK: build/progetto-api, build/genera_test"

echo; echo "== 2. Test di esempio (confronto con l'output atteso) =="
./build/progetto-api < test/esempio.txt > output/esempio.out
if diff -u test/esempio.atteso output/esempio.out; then echo "OK: output identico a test/esempio.atteso"; else echo "DIVERSO dall'atteso"; exit 1; fi

echo; echo "== 3. Generazione test grandi (solo se mancano) =="
nomi=(piccolo medio grande enorme); righe=(10000 100000 1000000 3000000)
if [ "${1:-}" != "" ]; then nomi+=(personalizzato); righe+=("$1"); rm -f test/personalizzato.txt; fi
for i in "${!nomi[@]}"; do
  f="test/${nomi[$i]}.txt"
  if [ -f "$f" ]; then echo "gia' presente: $f"; else ./build/genera_test "${righe[$i]}" "$f" 42; fi
done

echo; echo "== 4. Esecuzione e tempi =="
printf "%-15s %12s %10s %10s\n" Test Righe MB Secondi
for i in "${!nomi[@]}"; do
  n="${nomi[$i]}"
  TIMEFORMAT=%R
  sec=$( { time ./build/progetto-api < "test/$n.txt" > "output/$n.out"; } 2>&1 )
  mb=$(awk "BEGIN{printf \"%.1f\", $(wc -c < "test/$n.txt")/1048576}")
  printf "%-15s %12s %10s %10s\n" "$n" "${righe[$i]}" "$mb" "$sec"
done
echo; echo "Prime righe di output/grande.out:"; head -8 output/grande.out
