#!/bin/sh
set -eu
cd "$(dirname "$0")"
build=$(mktemp -d)
trap 'rm -rf "$build"' EXIT
for exe in anchor4 components doublelex; do "${CXX:-c++}" -std=c++17 -O3 "$exe.cpp" -o "$build/$exe"; done
run(){
 out=$("$@")
 printf '%s\n' "$out"
 printf '%s\n' "$out" | grep -q 'witness=0 cutoff=0$'
}
# "anchor4 L T LIMIT": at least one closed four-component and exactly T twins.
for L in 12 13; do
 for T in 0 1 2; do run "$build/anchor4" "$L" "$T" 5000000; done
done
# "components L DFS_LIMIT GENERATOR_LIMIT a1 ... ac": require components
# with two equal parts of sizes ai (1 = twin pair); T exactly #ones.
run "$build/components" 12 3000000 3000000 3 3
for a in 3 4 5; do run "$build/components" 12 3000000 3000000 1 "$a"; done
for a in 3 4; do run "$build/components" 13 3000000 3000000 1 1 "$a"; done
# No residual-component assumptions.
run "$build/doublelex" 12 2 5000000
