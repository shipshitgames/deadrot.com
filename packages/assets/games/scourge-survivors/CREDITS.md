# Asset Credits

> Entries that describe pixel grids, chroma-key sheets, or pre-2026-06-17 prompt
> rules are historical provenance for the runtime scaffolding. They do not set
> the current house style; new work follows the comic-ink lock in
> `apps/lore/content/Universe/Style-Bible.md`.

## 2026-12-16 - iPhone logo, fighter portraits, icon and launch screen

- Status: promoted into the Unreal iPhone build.
- Game: Scourge Survivors.
- Faction / roles: Pyre Ranger, Bulwark, Vector and Patch; Scourge Hosts in the key art.
- Tool: `gpt-image-2` through Codex built-in `image_gen`, followed by FFmpeg crop, scale, logo chroma-key and launch screen compositing.
- Plan: Codex built-in image generation.
- Kind: clean comic/cel-ink logo lockup, portraits, app icon and key art.
- Preserved sources: `sources/generated/2026-12-16/games/scourge-survivors/identity/*-source.png`.
- Final assets: `masters/ui/scourge-survivors-v01/{logo,ranger,bulwark,vector,patch,icon,splash}.png`, with the iOS copies in `apps/games/scourge-survivors/Unreal/Build/IOS/Resources`.
- Prompt sources: `sources/generated/2026-12-16/games/scourge-survivors/identity/README.md`.

## 2026-07-21 - Pyre player production turnarounds

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Faction / roles: Pyre Ranger, Bulwark, Vector, and Patch player avatars.
- Tool: `gpt-image-2` through Codex built-in `image_gen`, followed by measured
  per-view crops, FFmpeg chroma-key/despill cleanup, and quality-90 alpha WebP
  encoding.
- Plan: Codex built-in image generation.
- Kind: clean comic/cel-ink front, side, and back billboard turnarounds.
- Source outputs: `~/.codex/generated_images/019f8208-25a7-7343-a721-fe937ff111e7/`.
- Preserved raw outputs:
  `_archive/raw-generator-cache/codex-generated-images/2026-07-21/raw/019f8208-25a7-7343-a721-fe937ff111e7/`.
- Preserved sources:
  `sources/generated/2026-07-21/scourge-survivors/players/pyre/*-turnaround-source.png`.
- Final assets:
  `players/pyre/{ranger,bulwark,vector,patch}/{front,side,back}.webp`, plus
  refreshed lore review previews under `lore/asset-status/previews/characters/`.
- Prompt sources: the existing per-character v01 masters,
  `apps/lore/content/CANON.md`, `apps/lore/content/DESIGN.md`,
  `apps/lore/content/Universe/Style-Bible.md`, and
  `apps/lore/content/Games/Scourge-Survivors.md`.
- Notes: replaces the clean-white/cool-blue prototype sprites while preserving
  the stable manifest IDs and world-space scales used by sandbox previews and
  remote player avatars.

## 2026-07-17 - Breach-Boss production comic runtime

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Faction / role: Scourge Breach-Boss, region-holding breach engine and artillery altar.
- Tool: `gpt-image-2` via Codex built-in `image_gen`, then Sharp flood-key/crop and lossless WebP encoding.
- Plan: Codex built-in image generation.
- Kind: clean comic/cel-ink three-view billboard sprite sheet.
- Source output: `~/.codex/generated_images/019f6d37-6091-7b10-bee9-e73808d06dd9/exec-e67e84c7-331f-4797-bd72-98eca1efd933.png`.
- Preserved raw output: `packages/assets/_archive/raw-generator-cache/codex-generated-images/2026-07-16/raw/019f6d37-6091-7b10-bee9-e73808d06dd9/exec-e67e84c7-331f-4797-bd72-98eca1efd933.png` (generated July 16, promoted July 17).
- Preserved source: `packages/assets/sources/generated/2026-07-17/scourge-survivors/enemies/breach-boss-comic-turnaround-source.png` and keyed front/side/back cutouts.
- Final assets: `enemies/scourge/breach-boss/{front,side,back}.webp`, the matching `enemies/scourge-comic` views, shared entity preview, split action slots, and the patched default runtime atlas.
- Post-processing: removed only border-connected green screen pixels, preserved the enclosed toxic-green organs, trimmed and padded each view to `128x180`, and encoded lossless alpha WebP. Current action slots intentionally repeat the static production pose until authored action sheets are available.
- Notes: Replaces the obsolete tall melee-brute boss with a low-wide, planted breach engine whose bone-caged toxic heart and barrage organs remain readable under the existing hit flash, boss scale, and death FX paths.

## 2026-07-17 - comic bonus and blade icon set

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Role: run upgrades, permanent shop bonuses, and Pyre blade/auto-weapon
  choices.
- Tool: `gpt-image-2` through Codex built-in `image_gen`, followed by Sharp
  chroma cleanup, atlas slicing, alpha trim, and lossless WebP encoding.
- Plan: Codex built-in.
- Source atlas:
  `sources/generated/2026-07-17/scourge-survivors/ui/bonus-icons-comic-atlas-source.png`.
- Preserved raw output:
  `_archive/raw-generator-cache/codex-generated-images/2026-07-17/raw/019f6da4-55d3-7d63-aa0b-e4d5c76d0385/exec-aedb1ce0-7a1f-460f-914b-ea126bf2ae4c.png`.
- Final assets: `ui/icons/comic/*.webp`.
- Prompt sources: `apps/lore/content/CANON.md`, `apps/lore/content/DESIGN.md`,
  `apps/lore/content/Universe/Style-Bible.md`,
  `apps/lore/content/Games/Scourge-Survivors.md`, and the locked comic HUD
  master.
- Notes: the 21 semantic icons form one canonical set shared by the level-up
  draft and permanent-upgrade shop. Existing world pickup sprites remain the
  package-owned runtime set referenced by `runtime.pickups`.

## 2026-07-16 - Scourge enemy matte regression cleanup

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Faction / role: default Scourge static sprites, split animation frames, and
  generated runtime atlas.
- Tool: local deterministic cleanup with `dwebp`,
  `packages/assets/scripts/lib/alpha-fringe.mjs`, and `cwebp`.
- Plan: Codex local cleanup for deadrot.com#17.
- Kind: alpha-preserving magenta/purple chroma-key edge rematte.
- Source assets: the retained static enemy plates and the since-retired 2D
  animation lane.
- Final assets: the static enemy plates remain; the split frames and runtime
  atlas were removed after the game moved to articulated 3D enemy rigs.
- Post-processing: replaced low-green magenta edge pixels from nearby
  non-magenta subject color, then rebuilt the atlas page from all authoritative
  split frames and its committed extrusion map; alpha, dimensions, anchors,
  atlas coordinates, and manifest paths are unchanged.
- Notes: No new raster art was generated. The comic opt-in enemy pack was
  audited separately and already had zero matching fringe pixels.

## 2026-06-24 - edge-quality rematte and weapon sheet padding

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Role: Pyre player side sprites, Pyre muzzle flash, Scourge projectile, and
  Pyre weapon tier sheets.
- Tool: local deterministic cleanup with `dwebp`, a Node RGBA edge-quality pass,
  and `cwebp`.
- Plan: Codex local cleanup for deadrot.com#287.
- Kind: alpha-edge RGB rematte plus transparent per-tier-cell padding.
- Source assets: existing committed runtime WebPs:
  - `players/pyre/vector/side.webp`
  - `players/pyre/ranger/side.webp`
  - `fx/pyre/muzzle-flash.webp`
  - `projectiles/scourge/enemy-spit.webp`
  - `weapons/pyre/smg-tiers.webp`
  - `weapons/pyre/cannon-tiers.webp`
- Final assets: same runtime paths above.
- Post-processing: rematted dark edge RGB from nearby foreground pixels while
  preserving alpha/silhouette; padded `smg-tiers.webp` and `cannon-tiers.webp`
  as equal-width 5-column sheets with transparent margin and updated manifest
  dimensions.
- Notes: No new raster art was generated. This removes baked-in dark matte/halo
  reads and border clipping reported by the asset QA scan.

## 2026-06-17 - comic menu wallpaper exploration

- Status: promoted into runtime menu UI.
- Game: Scourge Survivors.
- Role: title and pause menu wallpaper.
- Tool: built-in `image_gen`.
- Plan: Codex built-in.
- Kind: comic style exploration illustration.
- Source master:
  `packages/assets/masters/art/style-tests/comic-v01/pyre-assault-comic-illustration-v01.png`.
- Final asset: `ui/menu/comic-pyre-assault.webp`.
- Post-processing: encoded from the preserved PNG master to WebP with
  `cwebp -q 88 -m 6`.
- Notes: This is UI wallpaper art only. It is not reused as arena wall/floor
  material.

## 2026-06-08 - Scourge enemy cutout re-extraction

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Faction / role: Scourge host-grunt, spitter-host, winged-host, and breach-boss static and animation sprites.
- Tool: local re-extraction with `ffmpeg`, a deterministic Node pixel pass, and `cwebp`.
- Plan: Codex local cleanup.
- Kind: alpha/matte cleanup of existing generated 2D enemy sprite sheets.
- Source sheets: retired with the 2D animation lane.
- Final assets: `enemies/scourge/**/{front,side,back}.webp`.
- Post-processing: split preserved 6-frame by 3-view sheets, keyed magenta/green matte pixels and white-pink grid fringe to hard alpha, cleared the outer alpha border, resized with nearest-neighbor, and encoded lossless WebP with exact alpha.
- Notes: No new raster art was generated. This refresh removes visible magenta/purple matte rectangles and keeps the runtime sprites aligned with the existing animation source sheets.

## 2026-06-07 - Scourge gib sprite set

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Role: transparent body-part / gore billboard sprites for enemy death FX.
- Tool: `gpt-image-2` via Codex built-in `image_gen`, then Sharp
  crop/chroma-key post-processing and lossless WebP encoding.
- Plan: Codex built-in image generation.
- Kind: generated source sheet cropped into 64x64 transparent WebP gib sprites
  in the Scourge palette.
- Source output:
  `~/.codex/generated_images/019ea1f0-1ea2-7cf3-b0b6-453bfa0ba6cb/ig_080f82b0f8c0b304016a256fcf02e081919b431d468e6996b8.png`.
- Preserved source:
  `packages/assets/_archive/assets-cleanup-2026-06-11/packages/assets/sources/generated/scourge-survivors/gibs/2026-06-07/gpt-image-2-gib-source-sheet.png`.
- Source note: generated as a 3x2 chroma-key source sheet using the locked
  Scourge visual grammar: blood/crimson meat, cracked bone, black chitin,
  claw-limb, acid sac, and bruised wing membrane.
- Final assets:
  - `fx/gibs/gib-meat-chunk.webp`
  - `fx/gibs/gib-skull-shard.webp`
  - `fx/gibs/gib-bone-blade.webp`
  - `fx/gibs/gib-claw-limb.webp`
  - `fx/gibs/gib-acid-sac.webp`
  - `fx/gibs/gib-wing-membrane.webp`
- Notes: Replaces the rock-like procedural corpse chunk meshes with authored
  billboard body-part sprites while keeping the existing physics throw/bounce
  behavior.

## 2026-07-16 - comic-ink arena surface pass

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Role: map-specific floor, wall, block, and column textures for Ashgate, the
  Hollow Lanes, the Maw, and Perdition.
- Tool: deterministic comic-ink texture generator plus lossless `cwebp`.
- Plan: Codex local deterministic generation.
- Kind: generated mathematically seamless 512x512 WebP tiling textures.
- Source recipe:
  `packages/assets/sources/generated/2026-07-16/scourge-survivors/arena-surfaces/generate-arena-textures.ts`.
- Source note: generated from posterized periodic value noise, hard contour
  bands, rivets, cracks, hatching, and map-specific glow marks whose periods
  divide the 512px canvas; every output was reviewed as a 2x2 tile.
- Final assets:
  - `textures/arenas/ashgate/{floor,wall,block,column}.webp`
  - `textures/arenas/hollowlanes/{floor,wall,block,column}.webp`
  - `textures/arenas/maw/{floor,wall,block,column}.webp`
  - `textures/arenas/perdition/{floor,wall,block,column}.webp`
- Notes: Supersedes only the 16 core surface textures from the 2026-06-06
  pass. Existing decals, prop plates, UV repeats, arena geometry, collision,
  sky, fog, and non-colliding environment dressing are unchanged.

## 2026-06-06 - authored breach-arena texture sets

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Role: map-specific floor, wall, block, column, decal, and prop sprite textures for Ashgate, the Hollow Lanes, the Maw, and Perdition.
- Tool: deterministic local procedural texture generator plus `cwebp`.
- Plan: Codex local generation.
- Kind: generated seamless-ish 512x512 WebP tiling textures, floor decal plates, and transparent arena prop sprite plates.
- Source note: generated from the material palettes and pattern recipe documented under `textures/arenas/README.md`.
- Final assets:
  - `textures/arenas/ashgate/{floor,wall,block,column,decal,prop}.webp`
  - `textures/arenas/hollowlanes/{floor,wall,block,column,decal,prop}.webp`
  - `textures/arenas/maw/{floor,wall,block,column,decal,prop}.webp`
  - `textures/arenas/perdition/{floor,wall,block,column,decal,prop}.webp`
- Notes: Replaces the tint-only map read with authored material lanes while keeping the current v1 arena collision footprint unchanged.

## 2026-06-04 - Press Start 2P font

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Role: pixel title/menu display font.
- Creator: CodeMan38.
- Source: Google Fonts, Press Start 2P.
- License: SIL Open Font License 1.1.
- Final asset: `fonts/press-start-2p.ttf`.

## 2026-06-04 - Pyre first-person weapon set

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Faction / role: The Pyre, sniper / shotgun / cannon weapon sprites.
- Tool: built-in `image_gen`.
- Plan: Codex built-in.
- Kind: generated 2D first-person weapon sprites.
- Source outputs: `~/.codex/generated_images/019e9483-c89c-7be0-a448-32cfa1e7738c/`.
- Workspace draft folder: historical app-local draft folder
  `src/assets/sprites/drafts/2026-06-04-pyre-weapon-runtime/`.
- Final assets: current package runtime sheets
  `weapons/pyre/sniper-tiers.webp`, `weapons/pyre/shotgun-tiers.webp`, and
  `weapons/pyre/cannon-tiers.webp`.
- Prompt source: sibling `lore` repo `DESIGN.md`, `Games/Scourge-Survivors.md`, and Pyre palette/canon rules.
- Post-processing: generated on magenta chroma-key background, removed with the bundled imagegen chroma-key helper, then encoded to lossless WebP with `cwebp -lossless -exact`.
- Notes: Replaces legacy cyan/pink cyber-gun sprites with Pyre-compatible blackened gunmetal, bone, blood red, and hellfire orange weapon art. Sniper and cannon were revised to `v02` on 2026-06-05 so the sniper reads as a long marksman weapon and the cannon muzzle clearly points forward.

## 2026-06-05 - weapon-pistol-pyre-v01

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Faction / role: The Pyre, default sidearm / pistol weapon sprite.
- Tool: built-in `image_gen`.
- Plan: Codex built-in.
- Kind: generated 2D first-person weapon sprite.
- Source output: `~/.codex/generated_images/019e9483-c89c-7be0-a448-32cfa1e7738c/ig_07e0e3d430cc82a3016a227f11523c8191807cdb3830854dfa.png`.
- Workspace draft folder: historical app-local draft folder
  `src/assets/sprites/drafts/2026-06-05-pyre-sidearm-runtime/`.
- Final asset: superseded into current package runtime sheet
  `weapons/pyre/pistol-tiers.webp`.
- Prompt source: user direction for a Pyre sidearm default plus Pyre palette/canon rules.
- Post-processing: generated on magenta chroma-key background, removed with the bundled imagegen chroma-key helper, then encoded to lossless WebP with `cwebp -lossless -exact`.
- Notes: Establishes the pistol as the base/default weapon so the long marksman sprite can stay a scoped sniper instead of pretending to be the default gun.

## 2026-06-08 - Pyre sidearm main weapon tier sprites

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Faction / role: The Pyre, default sidearm visible upgrade tiers.
- Tool: `gpt-image-2` via built-in `image_gen`.
- Plan: Codex built-in.
- Kind: generated 2D first-person weapon upgrade sprites.
- Source outputs: `~/.codex/generated_images/019ea531-3224-7cc1-936b-b522c4712745/`.
- Workspace source folder: historical generated source folder
  `sources/generated/scourge-survivors/weapons/pyre/main-sidearm-tiers/2026-06-08/`.
- Final asset: `weapons/pyre/pistol-tiers.webp`.
- Prompt source: existing runtime `weapons/pyre/pistol.webp` as the validated visual reference plus `CANON.md`, `DESIGN.md`, `Universe/Style-Bible.md`, and `Games/Scourge-Survivors.md`.
- Post-processing: generated on green chroma-key backgrounds, removed with the bundled imagegen chroma-key helper using a temporary Pillow venv, then encoded to alpha WebP with `cwebp -q 86 -alpha_q 100 -m 6`.
- Notes: Keeps the existing pistol as the base tier and adds upgraded, advanced, elite, and evolved sidearm visuals for the main weapon progression.

## 2026-06-05 - Scourge enemy sprite refresh

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Faction / role: Scourge melee host, ranged spitter, flying host, and boss billboard sprites.
- Tool: `gpt-image-2` via built-in `image_gen`.
- Plan: Codex built-in.
- Kind: generated 2D enemy sprite sheets.
- Source outputs: `~/.codex/generated_images/019e9483-c89c-7be0-a448-32cfa1e7738c/ig_0fa54e31be871759016a228f47e27c8191b82af19d7dc11c73.png`, `~/.codex/generated_images/019e9483-c89c-7be0-a448-32cfa1e7738c/ig_0fa54e31be871759016a22901e29a081918cd60c25b3ce340a.png`, `~/.codex/generated_images/019e9483-c89c-7be0-a448-32cfa1e7738c/ig_019e874c3e306b3d016a22a851c3c88198b6058191c709624b.png`, `~/.codex/generated_images/019e9483-c89c-7be0-a448-32cfa1e7738c/ig_019e874c3e306b3d016a22a800be588198940edec6f5168db2.png`.
- Workspace draft folders: historical app-local draft folders
  `src/assets/sprites/drafts/2026-06-05-scourge-enemy-runtime/` and
  `src/assets/sprites/drafts/2026-06-05-gpt-image-2-redo/`.
- Final assets:
  `enemies/scourge/host-grunt/{front,side,back}.webp`,
  `enemies/scourge/spitter-host/{front,side,back}.webp`,
  `enemies/scourge/winged-host/{front,side,back}.webp`, and
  `enemies/scourge/breach-boss/{front,side,back}.webp`.
- Prompt source: user direction plus the then-current Deadrot lore rules. This
  is a historical record, not a current generation brief.
- Post-processing: generated on magenta chroma-key background, split into front/side/back columns, removed with the bundled imagegen chroma-key helper, and trimmed into high-resolution source cutouts. Runtime WebPs were then downscaled into low-resolution pixel-art sprites, palette-reduced, hard-alpha padded, given a one-pixel readability outline, and encoded lossless with `cwebp -lossless -exact`.
- Runtime note: source masters are no longer kept inside `packages/assets`;
  `assets.json` marks the enemy families with `filter: "nearest"` so the game
  displays the low-resolution textures without smoothing.
- Notes: Replaces clean armored/mech enemies with Scourge host-takeover art and adds the flying enemy sprite family. The flying enemy explicitly avoids Starblight ship/craft silhouettes. Melee and ranged were regenerated with fresh `gpt-image-2` source sheets on 2026-06-05 so melee reads as a broad claw brute and ranged reads as a hunched toxic acid-spitter.

## 2026-06-05 - locked Scourge melee and boss runtime refresh

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Faction / role: Scourge melee host and breach boss billboard sprites.
- Tool: `gpt-image-2` via built-in `image_gen`.
- Plan: Codex built-in.
- Kind: generated 2D enemy sprite sheets in the then-active medium-chunky pixel
  style (historical; superseded by the comic-ink lock).
- Source outputs:
  - `~/.codex/generated_images/019e9847-b3ba-7de1-996b-bc342ffdd61a/ig_0470aa91021088af016a22ed9b2b6c819197f8d4b4b0ac3443.png`
  - `~/.codex/generated_images/019e9847-b3ba-7de1-996b-bc342ffdd61a/ig_0470aa91021088af016a22ee1ffd2c8191bc6029fcddaa27ad.png`
- Workspace draft folder: historical generated source folder
  `sources/drafts/sprites/2026-06-05-locked-runtime-refresh/`.
- Final assets: `enemies/scourge/host-grunt/{front,side,back}.webp`, `enemies/scourge/breach-boss/{front,side,back}.webp`.
- Prompt source: the now-archived pixel bake-off recipe and style reference,
  plus user direction that melee foes need body-grown swords and the boss is
  getting cut in-game. Historical provenance only.
- Post-processing: generated as three-view sheets on sampled magenta chroma-key, split into front/side/back cells, keyed with ffmpeg `colorkey`, nearest-neighbor downscaled, padded with alpha, and encoded lossless with `cwebp -lossless -exact`.
- Runtime note: melee host sprites are now 128x128 with clear forearm-grown bone sword blades. Boss sprites are now padded 128x180 plates with corrected in-world sprite scale in `assets.json`, preventing the boss art from filling/cutting against the camera while keeping boss mass.
- Notes: The shared entity preview plates for `scourge-swarm` and `breach-boss`
  were refreshed from these runtime sprites.

## 2026-06-05 - Scourge enemy animation pack v01

- Status: retired from runtime on 2026-07-26.
- Game: Scourge Survivors.
- Faction / role: Scourge host-grunt, spitter-host, winged-host, and breach-boss animation frames.
- Tool: `gpt-image-2` via built-in `image_gen`.
- Plan: Codex built-in.
- Kind: generated 2D animation sprite sheets and extracted WebP frames.
- Prompt source: `apps/lore/content/Art/Prompt-Batches/2026-06-05-scourge-animation-pack.md`.
- Workspace assets: removed after enemies moved to articulated 3D rigs.
- Actions:
  - `host-grunt`: `walk`, `slash`, `death`.
  - `spitter-host`: `walk`, `spit`, `death`.
  - `winged-host`: `fly`, `attack`, `death`.
  - `breach-boss`: `lurch`, `barrage`, `death`.
- Readability lanes: melee stays blood-red and heavy, spitter is acid chartreuse and twitchy, flyer has bruised purple membranes and hover physics, boss is deep crimson-black with heavy inertia.
- Post-processing: generated 3x6 sheets, archived the source sheets outside the
  runtime package, split into front/side/back six-frame strips, removed
  `#ff00ff` chroma key, nearest-neighbor downscaled, alpha padded, and encoded
  lossless with `cwebp -lossless -exact`.
- Runtime note: non-boss frames are 128x128; boss frames are 128x180 to keep the boss crop/padding fix.
- Promotion note: the first spitter walk frames and first winged fly frames were also promoted into the current runtime `spitter-host` and `winged-host` static sprites so the color lanes are visible in-game before the animation renderer is wired.

## 2026-06-06 - Winged host green-key regeneration

- Status: static plates retained; 2D animation lane retired on 2026-07-26.
- Game: Scourge Survivors.
- Faction / role: Scourge winged-host static and animation frames.
- Tool: `gpt-image-2` via built-in `image_gen`.
- Kind: regenerated 2D animation sprite sheets on flat `#00ff00` chroma-key backgrounds.
- Source outputs:
  - `~/.codex/generated_images/019e9c96-23f7-7883-a5d9-fa73fe4ca167/ig_0b32ccf368593783016a2408866ae08191b69a47a9f1b4a2b3.png`
  - `~/.codex/generated_images/019e9c96-23f7-7883-a5d9-fa73fe4ca167/ig_0b32ccf368593783016a2409e1f880819180319ad68be9d57a.png`
  - `~/.codex/generated_images/019e9c96-23f7-7883-a5d9-fa73fe4ca167/ig_0b32ccf368593783016a240a39531881919a7bca0fb13e96ec.png`
- Workspace source sheets: retired with the 2D animation lane.
- Final assets: `enemies/scourge/winged-host/{front,side,back}.webp`.
- Post-processing: split 3x6 sheets, square-padded each cell, keyed only the green background, hardened alpha, removed visible green key pixels, filled transparent RGB from neighboring foreground pixels, and encoded lossless WebP with `cwebp -lossless -exact`.
- Runtime note: winged-host frames stay as 128x128 transparent square plates so animation anchors, billboard scale, and wing-motion negative space remain stable. Bruised purple is retained as the flyer wing readability lane; purple, white, and green are not retained as rectangular matte/borders.

## 2026-06-05 - Scourge blood pickup sprite set

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Role: health, ammo, damage bonus, dual weapon, and XP/ichor pickup sprites.
- Tool: `gpt-image-2` via built-in `image_gen`.
- Plan: Codex built-in.
- Kind: generated 2D pixel sprite sheet.
- Source output: `~/.codex/generated_images/019e9483-c89c-7be0-a448-32cfa1e7738c/ig_019e874c3e306b3d016a22a88aadcc8198bd356dd1d31fb189.png`.
- Workspace draft folder: historical app-local draft folder
  `src/assets/sprites/drafts/2026-06-05-gpt-image-2-redo/`.
- Final assets:
  `pickups/health/blood-vial.webp`, `pickups/ammo/bone-cache.webp`,
  `pickups/bonus/damage-boost.webp`, `pickups/bonus/dual-wield.webp`, and
  `pickups/xp/scourge-ichor.webp`.
- Post-processing: generated on magenta chroma-key background, split into five item cells, chroma-keyed, downscaled into 64x64 runtime pixel sprites, hard-alpha padded, and encoded lossless with `cwebp -lossless -exact`.
- Notes: Replaces generic pickup art/mesh gems with blood vial, bone ammo, blood-rage bonus, dual blood-energy core, and Scourge ichor XP shard pickups.

### 2026-06-24 - issue #289 pickup lossless re-encode

- Files: `pickups/health/blood-vial.webp`,
  `pickups/ammo/bone-cache.webp`, and
  `pickups/bonus/damage-boost.webp`.
- Tooling: deterministic local re-encode with `dwebp` and
  `cwebp -lossless -exact` through
  `packages/assets/scripts/fix-brand-alpha-fringe.mjs`.
- Notes: no new raster art was generated. This keeps the three issue-mentioned
  pickup sprites on explicit lossless WebP alongside the brand alpha cleanup.

## 2026-06-04 - weapon-smg-pyre-firstperson-v04

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Faction / role: The Pyre, SMG weapon sprite.
- Tool: built-in `image_gen`.
- Plan: Codex built-in.
- Kind: generated 2D pixel-art sprite.
- Source output: `~/.codex/generated_images/019e9397-d391-7fa1-8dda-cb63905e6288/ig_0f5b7488d608cdb8016a21b89606288191ba1b6b09c8184dea.png`.
- Workspace draft source: historical app-local draft
  `src/assets/sprites/drafts/2026-06-04-pixel-runtime-candidates/weapon-smg-pyre-firstperson-v04-source.png`.
- Workspace draft cutout: historical app-local draft
  `src/assets/sprites/drafts/2026-06-04-pixel-runtime-candidates/weapon-smg-pyre-firstperson-v04-cutout.png`.
- Final asset: `weapons/pyre/smg-tiers.webp`.
- Prompt source: the then-current Deadrot lore design material and Pyre canon
  rules. Historical provenance only.
- Post-processing: generated on chroma-key background, removed with the bundled imagegen chroma-key helper, then encoded to lossless WebP with `cwebp -lossless -exact`.
- Notes: This replaces the previous clean neon/cyberpunk SMG with a Pyre-compatible first-person hand-and-weapon sprite using blackened gunmetal, bone, blood, and hellfire.

## 2026-06-04 - muzzle-flash-pyre-v01

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Faction / role: The Pyre, weapon muzzle flash effect.
- Tool: built-in `image_gen`.
- Plan: Codex built-in.
- Kind: generated 2D pixel-art VFX sprite.
- Source output: `~/.codex/generated_images/019e9397-d391-7fa1-8dda-cb63905e6288/ig_0f5b7488d608cdb8016a21bbd71d8c8191aa78e7ff16a306a0.png`.
- Workspace draft source: historical app-local draft
  `src/assets/sprites/drafts/2026-06-04-pixel-runtime-candidates/muzzle-flash-pyre-v01-source.png`.
- Workspace draft cutout: historical app-local draft
  `src/assets/sprites/drafts/2026-06-04-pixel-runtime-candidates/muzzle-flash-pyre-v01-cutout.png`.
- Final asset: `fx/pyre/muzzle-flash.webp`.
- Prompt source: the then-current Deadrot lore design material and Pyre canon
  rules. Historical provenance only.
- Post-processing: generated on chroma-key background, removed with the bundled imagegen chroma-key helper, scaled to 256x256, then encoded to lossless WebP with `cwebp -lossless -exact`.
- Notes: Replaces the prior flat square muzzle flash with a directional bone-white, blood-hot, and hellfire pixel-art burst.

## 2026-07-17 - purpose-built dual held-weapon tier sheets

- Status: promoted into runtime.
- Game: Scourge Survivors.
- Faction / role: Pyre pistol, SMG, shotgun, and sniper dual-wield view models.
- Tool: `gpt-image-2` via Codex built-in `image_gen`, followed by deterministic
  local alpha cleanup and WebP promotion.
- Plan: Codex built-in, reference-anchored redraw from the approved Pyre
  `weapons/pyre/{pistol,smg,shotgun,sniper}-tiers.webp` runtime sheets.
- Source outputs:
  - `~/.codex/generated_images/019f6f5c-bac3-7ac0-8881-c7cb86fe01e7/call_azOfo1vi9G5CGlbYrWuqyOEu.png`
  - `~/.codex/generated_images/019f6f5c-bac3-7ac0-8881-c7cb86fe01e7/call_KmHRV7ExZz71dOLC1x3inS1a.png`
  - `~/.codex/generated_images/019f6f5c-bac3-7ac0-8881-c7cb86fe01e7/call_P08gr2NAJsBZbe2EcrjtoZpB.png`
  - `~/.codex/generated_images/019f6f5c-bac3-7ac0-8881-c7cb86fe01e7/call_t0OguipFMmAzui2qGGFamph6.png`
- Preserved raw masters:
  `packages/assets/_archive/raw-generator-cache/codex-generated-images/2026-07-17/raw/019f6f5c-bac3-7ac0-8881-c7cb86fe01e7/`.
- Final assets: `weapons/pyre/dual/{pistol,smg,shotgun,sniper}-dual-tiers.webp`.
- Generator: `packages/assets/scripts/generate-scourge-dual-weapons.mjs`.
- Post-processing: flood-clears the baked neutral checkerboard, normalizes each
  sheet to five exact 435px tier cells, and encodes high-quality WebP with exact
  full-quality alpha.
- Notes: every cell is a new uncrossed one-weapon-per-hand pose. The cannon is
  excluded because it is not dual-compatible.

### Ashgate title loop

- Final asset: `ui/menu/ashgate.mp4` (silent six-second loop).
- Generated on 2026-12-17 from `ui/menu/comic-pyre-assault.webp` in Genfeed, Scourge Survivors, Hailuo 2.3 Fast, asset `cmxrquit200ez0eo1eworjp1p`.
- Original: `sources/generated/2026-12-17/games/scourge-survivors/identity/ashgate-source.mp4` under the asset package.
