#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -f "$work/tests"; rmdir "$work"' EXIT
"${CXX:-c++}" -std=c++20 -Wall -Wextra -Werror -I. -I../../apps/games Tests.cpp -o "$work/tests"
"$work/tests"
