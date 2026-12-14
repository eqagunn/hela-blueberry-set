#!/bin/sh
set -eu
mkdir -p build
gcc -Werror test.c -o build/test
for mode in -1 0 1 2 3 4 5 6 7; do
    ISOLATED=$mode build/test > "build/mode-$mode.log"
done
if [ "$#" -eq 3 ]; then
    python3 lists.py "$@" > build/layers
    build/test build/layers >build/results.log
else
    build/test >build/results.log
fi
echo "PASS isolated launches using defaults and all eight combinations"
grep -E 'PASS|passed both' build/results.log
