#!/bin/sh
set -eu
cd "$(dirname "$0")"
"${CC:-cc}" -std=c11 -Wall -Wextra -Wpedantic -O2 symbolic.c -o symbolic
./symbolic
check() {
    expected="$1"
    shift
    actual=$(./symbolic "$@")
    test "$actual" = "$expected"
    printf '%s\n' "$actual"
}
check "stack=1 residue_mod_8=0" 10 0 0 0 0 0
check "stack=1 residue_mod_8=0" 18 0 0 0 0 0 0 0 0 0 0 0 0 0 1 1
check "stack=1 residue_mod_8=2" 20 2 0 0 0 0 0 0 0 0 0 0 0 0 0 0
check "stack=1 residue_mod_8=0" 9999999999999999999999999998 0 0 0 0 0
check "stack=5 residue_mod_8=0" 100 2 2 2 2 0
check "stack=5 residue_mod_8=0" 2 7 7 1 1 0
check "stack=3 residue_mod_8=7" 20 1 6 7 0 0 0 0 0 0 0 0 0 0 0 0 0 0
check "stack=3 residue_mod_8=0" 20 6 6 0 0 0 0 0 0 0 0 0 0 0 0 0
check "stack=1 residue_mod_8=2" 20 2 2 2 2 2 2 2 2 2 2 2 2 2 4 6
if ./symbolic 2 0 0 0 0 0; then exit 1; else test "$?" -eq 1; fi
echo "Policy checks PASS"
