#!/bin/env sh

set -exu

mkdir -p out/fih

gcc -Wall -Wextra -O3 -pedantic -rdynamic -o out/fihtank -Iinclude src/main.c src/fihtank.c src/nob.c -ldl -lm

for f in fih/*.c; do
    name=`basename ${f}`
    gcc -Wall -Wextra -O3 -pedantic -fpic -shared -o "out/fih/${name%.*}.so" -Iinclude -DFT_FUNC_ATTR=extern "$f"
done
