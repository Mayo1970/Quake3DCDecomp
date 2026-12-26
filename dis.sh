#!/bin/sh
# Disassemble OFFSET SIZE (file offsets) of Q3_USA.BIN with SH-4 objdump in Docker.
export MSYS_NO_PATHCONV=1
s=$(( $1 + 0x8c010000 )); e=$(( s + $2 ))
"$(dirname "$0")/dk.sh" sh -c \
 "sh4-linux-gnu-objdump -D -b binary -m sh4 -EL --adjust-vma=0x8c010000 --start-address=$s --stop-address=$e orig/QUAKE3/Q3_USA.BIN | tail -n +8 | cut -f1,3-"
