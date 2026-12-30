# Showcase

Art and gameplay clips of the iPhone games, as the web hub shows them. The
browser games do not use these files.

Each `<slug>/` holds the drawn title, the wide hero and the portrait cover in the
widths the site serves, a share image and, where one exists, a gameplay clip with
its poster. `deadrot/` holds the title,
the mark and the scenes of the universe itself. `scourge-survivors/fighters/` holds a portrait and a clip per fighter.

- Origin: made in-house for Ship Shit Games. Titles, heroes, covers and portraits
  are generated art; the clips are recordings of the iPhone builds.
- License: proprietary.
- Rebuild sizes from masters: `bun apps/web/scripts/game-media.ts <masters-dir>`.
- Rebuild share images: `bun apps/web/scripts/share-images.ts`.
- To replace a clip or a title, run the first command with a folder that holds
  only that file.
