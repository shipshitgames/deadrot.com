#!/usr/bin/env bash
set -euo pipefail
: "${BOOK:?Set BOOK to the book pack folder}"
BOOK=$(cd "$BOOK" && pwd -P)
cd "$(dirname "$0")"
mkdir -p Generated
stage=$(mktemp -d Generated/.prepare.XXXXXX)
cleanup() {
    if [[ -d "$stage/previous" ]]; then
        if [[ -d Generated/Book ]]; then mv Generated/Book "$stage/rejected"; fi
        mv "$stage/previous" Generated/Book
    fi
    rm -rf "$stage"
}
trap cleanup EXIT
xcrun --sdk macosx swiftc App/Book.swift Pack/main.swift -o "$stage/pack"
"$stage/pack" "$BOOK" "$stage/Book"
if [[ -e Generated/Book ]]; then mv Generated/Book "$stage/previous"; fi
mv "$stage/Book" Generated/Book
xcodegen generate
trap - EXIT
rm -rf "$stage"
