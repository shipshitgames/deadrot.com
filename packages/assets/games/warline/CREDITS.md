# Warline Asset Credits

## Portal Deck Textures

- Files: `textures/portal-deck/{floor,wall,block,column,decal}.webp`
- Date: 2026-06-07
- Source: deterministic local procedural texture generation, encoded with `cwebp -lossless -z 6`
- Scope: Warline runtime lobby/front map

## Portal Deck Props

- Files: `props/portal-deck/*.webp`
- Date: 2026-06-07
- Source: generated with the built-in Codex `image_gen` tool, keyed from flat chroma backgrounds with `ffmpeg colorkey`, cropped where needed, encoded with `cwebp -lossless -exact`
- Scope: Warline runtime lobby/front map
- QA recrop: `command-table.webp`, `green-lift.webp`, and `red-pit.webp` were deterministically recropped on 2026-06-24 from `portal-deck-atlas.webp` with 32 px transparent padding via `packages/assets/scripts/fix-warline-portal-prop-margins.mjs` for deadrot.com#288.

## Lobby Music

The lobby plays "Blood Circuit Ascension" from Scourge Survivors. Its license is
recorded in `../scourge-survivors/audio/CREDITS.md`.
