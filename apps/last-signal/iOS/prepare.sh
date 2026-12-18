#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
: "${STUDIO:?Set STUDIO to the studio checkout with the narrative engine}"
mkdir -p Generated
git -C "$STUDIO" show 2e07c3d737611796c2c82d84c0a6b0997e8c7f3c:packages/engine/src/narrative/index.ts > Generated/engine.ts
bun build bridge.ts --format=iife --outfile=Generated/Story.js
xcodegen generate
