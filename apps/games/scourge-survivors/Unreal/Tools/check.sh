#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."
work="$(mktemp -d)"
trap 'rm -f "$work/run-tests"; rmdir "$work"' EXIT
"${CXX:-c++}" -std=c++20 -Wall -Wextra -Werror -ISource/Scourge \
    Source/Scourge/{Breach,Ashgate,FieldUI}.cpp Tests/RunTests.cpp -o "$work/run-tests"
"$work/run-tests"
