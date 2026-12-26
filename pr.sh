#!/bin/sh
# Probe several "FILE OFFSET SIZE" triples in one Docker run: pr.sh f1 o1 s1 [f2 o2 s2 ...]
export MSYS_NO_PATHCONV=1
cmd=""
while [ $# -ge 3 ]; do cmd="$cmd echo == $1 $2; python3 q3.py probe $1 $2 $3 $STRAT 2>&1;"; shift 3; done
"$(dirname "$0")/dk.sh" sh -c "$cmd"
