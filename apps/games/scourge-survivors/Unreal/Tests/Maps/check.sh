#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/../.."
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
flags=(-std=c++20 -Wall -Wextra -Werror -ISource/Scourge -O2)
for source in Breach FieldUI Ashgate; do
    "${CXX:-c++}" "${flags[@]}" -c "Source/Scourge/$source.cpp" -o "$work/$source.o"
done
for test in RunTests Maps/MapTests; do
    "${CXX:-c++}" "${flags[@]}" "$work/"*.o "Tests/$test.cpp" -o "$work/test"
    "$work/test"
done

if [[ "${1:-}" == --bench ]]; then
    for ext in h cpp; do
        git show "eecaa2a:./Source/Scourge/Breach.$ext" > "$work/Breach.$ext"
    done
    "${CXX:-c++}" -I"$work" "${flags[@]}" "$work/Breach.cpp" Tests/Maps/StepCost.cpp -o "$work/base"
    "${CXX:-c++}" "${flags[@]}" "$work/Breach.o" Tests/Maps/StepCost.cpp -o "$work/current"
    printf 'eecaa2a  '
    "$work/base"
    printf 'current  '
    "$work/current"
fi
