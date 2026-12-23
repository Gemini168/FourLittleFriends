#!/bin/sh
set -e
gcc -O2 -mpreferred-stack-boundary=4 -mabi=ms -mno-red-zone -maccumulate-outgoing-args -ffreestanding -fshort-wchar -fno-stack-protector -fno-asynchronous-unwind-tables -fno-unwind-tables -fno-ident -fno-builtin -fno-common -fno-merge-constants -fno-jump-tables -fno-strict-aliasing -fpie -Wall -Wextra -fno-align-loops -fno-align-jumps -fno-align-labels -falign-functions=16 -Wno-unused-parameter -S "$1" -o "$2.s"
python build/cc.py "$2.s" "$2.obj"
