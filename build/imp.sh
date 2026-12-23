#!/bin/sh
set -e
for d in "$@";do
 awk 'BEGIN{print ".text"} NR>2&&NF{print ".globl "$1"\n"$1": ret"}' "$d" > "$d.s"
 python build/cc.py "$d.s" "$d.obj"
 ld -mi386pep --dll --out-implib "$d.lib" -o "$d.tmp" "$d.obj" "$d"
 rm "$d.tmp"
done
