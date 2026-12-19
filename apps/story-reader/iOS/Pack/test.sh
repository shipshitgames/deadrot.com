#!/usr/bin/env bash
# Run after prepare.sh with any valid book pack.
set -euo pipefail
cd "$(dirname "$0")/.."
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
xcrun --sdk macosx swiftc App/Book.swift Pack/main.swift -o "$work/pack"
cp -R Generated/Book "$work/input"
touch "$work/input/art/unpublished.jpg"
"$work/pack" "$work/input" "$work/output"
test ! -e "$work/output/art/unpublished.jpg"
cmp Generated/Book/book.json "$work/output/book.json"

expect_failure() {
    if "$work/pack" "$work/input" "$work/rejected"; then
        echo "Unexpected success for $1" >&2
        exit 1
    fi
    test ! -f "$work/rejected/book.json"
}

plutil -replace pages.0.camera.seconds -integer 0 "$work/input/book.json"
expect_failure "zero camera duration"
cp Generated/Book/book.json "$work/input/book.json"
plutil -replace pages.0.camera.from -json '[1]' "$work/input/book.json"
expect_failure "short camera vector"
cp Generated/Book/book.json "$work/input/book.json"
mv "$work/input/depth" "$work/missing"
expect_failure "missing depth maps"
