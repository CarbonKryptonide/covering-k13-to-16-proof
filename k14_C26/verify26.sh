#!/bin/sh
set -eu
cd "$(dirname "$0")"
python3 -E verify-upper26.py
for n in four three two; do
    node "verify-saturated-$n.js"
done
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT HUP INT TERM
${CXX:-c++} -O3 -std=c++17 exact26.cpp -o "$work/exact26"
python3 -E verify-inventory.py "$work/exact26"
