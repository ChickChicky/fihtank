#!/bin/env sh

set -exu

mkdir -p out/lib

CFLAGS='-Wall -Wextra -O3 -pedantic -Iinclude'

gcc $CFLAGS -rdynamic -o out/fihtank src/main.c src/fihtank.c src/nob.c -ldl -lm

for f in lib/*.c; do
    name=`basename ${f}`
    gcc $CFLAGS -fpic -shared -o "out/lib/${name%.*}.so" -DFT_FUNC_ATTR=extern "$f" -lm
done
