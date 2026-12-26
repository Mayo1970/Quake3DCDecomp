#!/bin/sh
# Compile a C file and show SHC output disassembly next to the disc bytes: cd.sh FILE OFFSET
export MSYS_NO_PATHCONV=1
s=$(( $2 + 0x8c010000 ))
"$(dirname "$0")/dk.sh" sh -c \
 "python3 tools/dev/cdis.py $1 && sh4-linux-gnu-objdump -D -b binary -m sh4 -EL --adjust-vma=$s build/out.bin | tail -n +8 | cut -f1,3- > build/a.txt && n=\$(stat -c %s build/out.bin) && sh4-linux-gnu-objdump -D -b binary -m sh4 -EL --adjust-vma=0x8c010000 --start-address=$s --stop-address=\$(( $s + n )) orig/QUAKE3/Q3_USA.BIN | tail -n +8 | cut -f1,3- > build/b.txt && diff -y -W 100 build/a.txt build/b.txt"
