#!/usr/bin/env bash
set -euo pipefail
: "${BOOK:?Set BOOK to the absolute path of a book pack folder}"
[[ -f "$BOOK/book.json" ]] || { echo "No book.json in $BOOK" >&2; exit 1; }
cd "$(dirname "$0")"
rm -rf Generated
mkdir -p Generated/Book
cp -R "$BOOK/book.json" "$BOOK/art" "$BOOK/depth" Generated/Book/
xcodegen generate
