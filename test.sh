#!/bin/sh
g++ -std=c++17 -Wall -Wextra -g change.cpp -o change && gcc -Wall -g asm_main.c change.s -o asm || exit 1
for t in "63.50 100" "100 100" "0 0.01" "100 50" "-1 5" "abc 5"; do echo "== $t"; echo "$t" | ./change; done
for t in "6350 10000" "100 50"; do echo "== asm $t"; echo "$t" | ./asm; done
