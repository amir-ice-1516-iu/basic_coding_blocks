#!/bin/sh
# Build and run only the C examples in the numbered learning track.
set -eu
repo=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
chapter=${1:-all}
if [ "$#" -gt 0 ]; then shift; fi
case "$chapter" in
    all|[1-9]|[12][0-9]|3[0-3]) ;;
    *) printf '%s\n' "usage: sh tools/run_numbered_c_labs.sh [all|1..33] [make-variable=value...]" >&2; exit 2 ;;
esac
for n in $(seq 1 33); do
    if [ "$chapter" != all ] && [ "$chapter" != "$n" ]; then continue; fi
    matches=0
    for dir in "$repo/${n}_"*/lab; do
        [ -f "$dir/Makefile" ] || continue
        matches=$((matches + 1))
        make -C "$dir" demo test examples "$@"
    done
    [ "$matches" -eq 1 ] || { printf 'Expected one C lab for chapter %s\n' "$n" >&2; exit 1; }
done
