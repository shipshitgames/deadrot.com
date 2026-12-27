---
status: locked
type: art-bible
supersedes:
  - Universe/Style-Bible.md (this file — prior draft)
  - Art/Character-Sprite-Direction.md
  - Art/Character-Prompt-Library.md
inherits:
  - DESIGN.md (palette, type tokens, framing, and production boundary — authoritative)
---

# The Scourge Style Bible

**At a glance:** the locked art bible · the one render look every creature/operator/machine wears · interprets [[DESIGN]]'s tokens and production boundary · governs seven playable fronts plus Warline.

> **Status: LOCKED. House medium = clean comic-book / cel-shaded ink** — decided 2026-06-17 after the pixel pass failed the readability and identity tests. The prior medium-chunky pixel-art target is historical scaffolding only. This bible is the canonical visual prose and active prompt skeleton. [[DESIGN]] owns tokens, framing, and custody; sibling-repository studio tooling owns generator implementation. Build on the lock — do not relitigate it or recreate generator configuration in this vault.

---

## 1. Philosophy — what we are making

One parasite, many games, sixty-plus creatures, and a single world that has to read as one world from a billboard ten feet from a player's face down to a tower-defense unit the size of a thumbnail. We do not get coherence by hand-tuning each asset. We get it with two cheap, brutal levers — **one locked style-reference image per game** and **one shared ink-and-colour treatment** — and a prompt skeleton frozen so hard that a noob with no taste can swap one line and get something amazing.

That is the whole bet: **amazing by default from a single prompt, forgiving of variance across the roster, reproducible at scale across providers.** The contours, the flat shadow steps, and the grouped colours homogenize everything else. Optimize for that. Resist the urge to fiddle.

The tone is [[Scourge]]-canon: brutal, fast, gallows-humor, streamable. The naming is hard and short — DEADLANE, lanes, breaches, the Rot, Purgers, Perdition. The look matches: blood on gunmetal, lit by furnace fire. If an asset doesn't feel like that, burn it and reshoot.

The current shorthand is **DOOM x Berserk** for the Scourge and **Berserk x DOOM x Gears of War x God of War** for human operators: DOOM supplies the furnace, gunmetal, speed, and gore; Berserk supplies mass, silhouette cruelty, and the sense that the body has become a weapon; Gears-like infantry weight supplies battered practical armor; God-of-War-like mythic brutality supplies the readable heroic shape. These are taste notes, not a license to copy named characters, costumes, or fantasy decoration. No elegant swords, capes, clean white sci-fi, blue hero glow, or ornate paladin armor.

---

## 2. The house look (locked)

**Clean comic-book / cel-shaded ink game art.** Bold black contour lines, graphic flat shadow shapes, calm grouped colours, few and deliberate wear marks, and strong silhouette signatures. The target read is *XIII* (2003), drawn in Deadrot's own violent world. *XIII* sets **how** things are drawn; DOOM, Berserk, Gears, and God of War set **what** they are: weight, cruelty, armor, and gore. A single subject or deliberate sheet layout sits on a plain background, with crisp cutout-friendly edges and one hellfire rim-light from a low side so it pops.

It **is** comic/cel ink. It is **not** pixel art, **not** halftone dots, **not** stipple, **not** a field of noisy speckles, **not** a soft-shaded 3D render, and **not** photorealistic. Cel-shaded 3D models drawn with this ink are the preferred source for 3D games (§16). Runtime assets still ship as `.webp`, but production sheets should be high enough resolution to survive close FPS views before they are scaled in game.

Silhouette-first is the law of this medium: in a charging horde the **shape** carries the read, not surface noise. Keep rank-and-file bold and simple; reserve fine line density for heroes and bosses. Coherence across the roster is pinned by the **fixed comic ink treatment + the one fixed palette family** — not by per-asset fiddling.

### What DOOM actually means here

DOOM is not "dark fantasy with a red filter." The founding brief was *Evil Dead II crossed with Aliens* — realistic, dirty, more dirty than pretty, nothing beautiful — then shoved through a **heavy-metal-album-cover, comic-book lens**: exaggerated, hero-scaled proportions wearing believable, weathered surface. That tension is the entire subject. You must hit **both at once, never one without the other** — believable damage and anatomy wrapped in an exaggerated heroic silhouette. Draw it cleanly: the world is dirty, the drawing is not. Show dirt and damage as a few clear shapes, never as texture noise.

- **Silhouette first.** The shape must read aggressive and legible in pure black before a single detail lands. Build the power triangle. Give each creature **one iconic shape-signature** and exaggerate that; keep everything else simple.
- **Anatomy as gore.** Bake a mid-damage state into the base design — torn skin, wet muscle, glimpsed bone, lipless maw. Gore is **structural and anatomical, never random splatter.**
- **Three materials, always juxtaposed.** Charred veined flesh; cracked ivory bone worn as armor; rusted hell-metal grafted into living flesh at raw seared seams. The flesh-meets-cold-machine seam is the single most DOOM detail you can add.

---

## 3. Silhouette & proportion

The **first read** is the shape in pure black, before any detail. It must be legible and aggressive as a flat silhouette.

- **Build a top-heavy power triangle:** massive slab shoulders, chest, and arms; narrow waist; hunched, forward-leaning, *coiled-to-charge* posture.
- **Backward-jointed digitigrade legs** ending in cloven hooves or splayed claws (for non-human subjects).
- **One iconic shape-signature per subject** — a single exaggerated silhouette cue (a bloated bomb-ball, a skeletal rig, a single dominant maw) — then let the rest read as a clean action-figure frame.
- Keep it **readable at FPS billboard distance and tower-defense zoom:** bold heads, clear attack limbs, obvious weak-points.

**Never:** slender / elegant / graceful proportions, symmetrical-pretty anatomy, thin limbs, a static neutral standing pose, or a busy unreadable silhouette.

---

## 4. Anatomy & gore — the destructible-demon system, baked in

Gore here is **anatomical and structural, never random splatter.** Bake a *mid-damage* state into the base design:

- Torn skin peels in layers — **striated red muscle → white sinew/tendon → cracked yellowed bone.** Exposed skull, jaw, ribcage, knuckles.
- Skeletal subjects wear **bone on the outside as armor** (horns, plates, spurs, claws).
- Faces are mostly **mouth:** oversized lipless maws, too many teeth, multiple deep-set or sunken glowing eyes.
- Wounds and the maw read **emissive** (see Lighting).

---

## 5. Material language — three materials, always juxtaposed

Every subject puts weathered, heavy materials against each other:

1. **Flesh** — wet, veined, blistered, charred-black at the edges; ashen grey-green or bruised oxblood; scarred and leathery.
2. **Bone** (`bone #e9e3d6`) — yellowed, cracked ivory; used as horns, plates, spurs, claws.
3. **Metal / hell-tech** — heavy slabs of dark `gunmetal`, `rusted iron`, brass pistons and barrels, **grafted directly into living flesh at raw, seared, stitched seams.**

Add slag, soot, dried blood, sinew bundles, cooling-lava cracks. Materials must look **heavy and weathered** — no clean, polished, or shiny-new surfaces; no jewels, filigree, or ornate decoration. **The flesh-meets-cold-machine seam is the single most on-brand detail you can add.**

---

## 6. Lighting — flat steps + the hellfire rim

- **Base:** one flat lit colour per material, then two hard shadow steps: a broad material shadow and a near-black contact shadow. No gradients. The exact values are in §16.
- **Rim:** one **hard hellfire rim** from a low side angle, on **one side only**, as a thin flat band of `hellfire #ff6a00`. It separates a figure from the background; it does not light the scene.
- **Shadow side:** dark but readable. Black is for contours, contact shadows, and deliberate solid shapes, never for hiding half the subject.
- **Internal heat:** maws, wounds, eyes, and furnace seams can burn from inside, drawn as flat hot shapes with hard edges. No soft glow or bloom. Keep it to one or two places per subject. (Toxic-green is the Scourge-only variant; see §9.)
- **Background:** a plain, mid-tone field that lets black contours show, for single subjects. Scenes and key art use the quiet world colours in §16. Near-black `void` is for UI and for deliberately dark story moments.

**Never:** soft diffuse light, airbrushed shading, chrome reflections, glossy beauty render, or a subject lost in black.

---

## 7. Color discipline

The one rule for characters: **red + fire + metal + bone.** The world behind them stays quieter (§16). The roster should not collapse into one unreadable red-green wall. Bodies stay desaturated — ash, charcoal, oxblood, rust, old bone — and then each host family or combat role gets a **muted material lane** under the same warm tint.

The saturated colors are still controlled: emissive hellfire is hot, and **the Scourge** alone gets `toxic #8bdc1f` in breach cores / organs. Additional lanes exist for readability, not prettiness: acid-ochre sacs, bruised-violet membranes, hazard-yellow stencils, verdigris corrosion. They must belong to the material, never feel painted on top.

| Token | Hex | Use |
|-------|-----|-----|
| `void` | `#0a0a0a` | background, deepest shadow |
| `coal` | `#121214` | near-black surfaces |
| `iron` | `#1e1e22` | raised dark surfaces |
| `gunmetal` | `#34343c` | metal, plates, borders |
| `blood` | `#c1121f` | danger, blood, kill-reads |
| `bloodHot` | `#ff2a18` | hot heat lines, rim falloff |
| `hellfire` | `#ff6a00` | embers, vents, rim key |
| `rust` | `#8a4b2a` | grime, weathered metal, muted accent |
| `bone` | `#e9e3d6` | bone, ceramic, stencils, strong reads |
| `ash` | `#9b958a` | dust, faded markings, dim detail |
| `toxic` | `#8bdc1f` | **the Scourge ONLY** — breach-core / node glow, sparingly |
| `acidOchre` | `#b9a83a` | spore sacs, bile membranes, ranged hazard organs |
| `hazardYellow` | `#d6a21f` | Warden hazard marks, worn industrial stencils |
| `bruisedViolet` | `#5a3a6f` | wing membranes / voidship shadow tissue, muted only |
| `verdigris` | `#3f6b5d` | oxidized old metal, voidship corrosion, never clean teal |

**Forbidden everywhere:** neon, magenta, cyan, cyberpunk glow, a cool blue/teal grade over the whole image, pastels, rainbow saturation. Muted navy and petrol cloth on human gear is allowed. *If it doesn't feel like blood on gunmetal, it's wrong.*

### Color lanes: same tint, clearer reads

Use lanes to answer "what am I looking at?" from one asset to another:

- **Heavy melee / Ripper lane:** blood, oxblood, black chitin, bone blades, tiny toxic core.
- **Ranged / Spitter lane:** acidOchre sacs and sick toxic organs, darker limbs, clear projectile anatomy.
- **Airborne lane:** bruisedViolet membranes, red-black body, bone tips, small toxic organs.
- **Machine-graft lane:** gunmetal, rust, verdigris corrosion, cables as tendrils, toxic engine-organ.
- **Warden lane:** gunmetal and worn steel with hazardYellow stencils, ember hardware, square silhouettes.
- **Pyre lane:** coal / gunmetal armor, bone ceramic plates, hellfire heat seams, bloodHot furnace reads.

The lane color must sit inside the material. A purple membrane is allowed; a purple monster is not. An ochre acid sac is allowed; yellow body paint is not. A verdigris corroded plate is allowed; clean teal tech glow is not.

### Lock the palette in post, not in the model

This applies to generated 2D art. Real-time 3D games set these colours directly in their materials. Image models will not hit the palette reliably on their own, so **the palette is locked in post.** Apply one shared grade as the **last step on every 2D asset**, identically across the whole roster. It must keep colours flat and must not crush the shadows or darken the whole picture:

- **Soft cinematic (default):** one shared `.cube` LUT, batch-applied last. Moves values and temperature toward the palette while keeping flat areas flat.
- **Hard exact lock (when you need an exact snap):** `magick in.png -dither None -remap doom_palette.png out.png`.

That single deterministic step erases most inter-asset color variance for free.

---

## 8. Faction looks

Three readable visual signatures, pinned on six axes — **Shape · Material · Light · Surface · Pose · Gear-read** — so a unit is identifiable in silhouette alone.

### The Pyre — offense

> Zealot order that broke from the Wardens; they descend *into* breaches to cauterize the Scourge at its source. Expendable by choice. The only cure is fire. See [[The-Pyre]].

| Axis | Read |
|------|------|
| **Shape** | triangular, blade-like, flame-split, **forward-leaning** and aggressive |
| **Material** | scorched black `gunmetal` plates + heat-baked `bone`-white ceramic panels |
| **Light** | `hellfire`-orange + `bloodHot` heat lines, furnace-glow visor slit, **dim utilitarian (non-neon) diagnostics** |
| **Surface** | breach burns, soot, scorch, dried blood; sealed against the Scourge |
| **Pose** | coiled, charging, descending — a body spent on purpose |
| **Gear-read** | sealed helmet, air filters, ammo rigs, cauterizer tanks — **suicide-run breach kit** |

Cloth or ash tabards and bone-white sigils appear on the **Zealot** variant but are never mandatory. The Pyre must read as a **fanatic operator built to die close to the source** — *not* a clean military trooper and *not* Warden engineering gear.

**Variation lanes:** **Tactical** (cleaner operator, minimal ritual cloth) · **Zealot** (sigils, ash cloth, bone-white plates, burn marks) · **Perdition** (late-game scarred armor, breach corruption, emergency repairs).

### The Wardens — defense

> Remnant military and engineering corps — the closest thing humanity has to a state. They *outlast* the Scourge: towers, walls, attrition. Every wall held is a generation bought. See [[The-Wardens]].

| Axis | Read |
|------|------|
| **Shape** | square / hexagonal, buttressed, modular, reinforced, **planted** |
| **Material** | worn steel + `gunmetal` slab armor, `bone`/off-white stencils |
| **Light** | ember-lit shield and tool hardware; **`industrial-yellow` hazard markings used sparingly** |
| **Surface** | wear, repair-welds, attrition damage, hazard stripes — kept alive, not new |
| **Pose** | grounded, braced, defensive — holding a line |
| **Gear-read** | tool arms, power packs, welders, rangefinders, deployable wall anchors — **building & holding** |

The Warden read is **an engineer keeping broken infrastructure alive** — methodical, disciplined, *less fanatical than the Pyre.* Not a paladin, not a knight, not a clean white sci-fi soldier.

**Variation lanes:** **Warden Bastion** (tower rig, shield emitter, barricade anchors, square silhouette) · **Lane Gunner** (heavier armor, stabilized weapon platform, ammo feed).

The third faction, [[The-Listeners]], reads visually as battered Warden/Pyre salvage with improvised antennae and breach-listening rigs — no clean signature of its own; lean on the two grammars above and degrade them.

---

## 9. The Scourge — the parasite

> One parasite wearing many conquered worlds. It has **no native form**; it wears what it infects. Closest analogue: the Zerg — a swarming, adapting hive-thing with **no single general.** See [[Scourge]] and [[Scourge-Host-Families]].

**The Scourge is a PARASITE FIRST.** Every Scourge design must show a host or medium being **worn and consumed** — flesh, armor, machinery, ship hull, fungal colony, or battlefield wreckage. The default parasite grammar, present across the whole army:

- **ruptured host flesh** and rupture seams; wet raw tissue, exposed sinew
- **invasive tendrils** pulling through joints, ribs, and seams
- **embedded `toxic-green #8bdc1f` breach cores / nodes** (the only place toxic-green appears in the universe)
- **black chitin growing over stolen bone and metal**
- **fused wreckage or machinery** — host material overwritten, not clean tech
- weapons **grown out of host anatomy:** claws, bone blades, throat sacs, arm-lances, spore vents, projectile organs, shield organs

> **The rule:** if a design lacks this grammar, it is **not Scourge yet — it is only a monster.** Avoid standalone generic demons or clean aliens with no host-corruption read.

**Light & color:** breach energy reads as **toxic-green + sick hellfire** at the core; **never magenta or cyan.** Silhouettes must feel **non-human even when roughly bipedal** — asymmetrical, grown, lunging.

**Readability by tier:** swarm units stay simple and bold (parasite anchors must survive zoom); elites add asymmetry, weapon growths, and armor mutations; **bosses read as breach anatomy made into a war body, not just a bigger soldier** — the chest/head core obvious during movement.

### Host families (variety without breaking cohesion)

Same parasite grammar, different host underneath. Pick a host family per batch; the same threat role can ship as several hosts across games.

| Host family | Visual read | Color lane | Typical use |
|-------------|-------------|------------|-------------|
| **Rot-flesh** | the default first-read: humanoid/animal body split open by parasite growth, ruined armor or bone still visible, wet red tissue, black chitin, toxic-green nodes | oxblood, black chitin, bone, tiny toxic nodes | base swarm, early Scourge-Survivors enemies, common Deadlane waves |
| **Chitin warhost** | conquered shell-world race: hard carapace, mandibles, hooked/blade limbs, claw clusters, tendrils through the joints | dark shell, bone hooks, rust-orange edge wear | fast melee, elite chargers, armored swarm |
| **Mycelial spore host** | fungal colony body: bulging sacs, breathing vents, fibrous root tendrils, spores implied by silhouette, toxic-green nodes | acidOchre sacs, sick toxic organs, ash-grey fibers | spitters, area denial, Starblight mines, breach growth |
| **Machine-graft host** | hijacked machine/weapon/drone: rusted metal shell, cables as tendrils, parasite tissue through the seams, barrels and engines turned into organs | gunmetal, rust, verdigris corrosion, toxic engine-organ | ranged units, tower-breakers, Deadlane siege, infected weapons |
| **Bone-titan host** | huge alien megafauna/warrior frame: horns, rib cages, bone plates, massive limbs bound into a war body by parasite tissue | bone / ash plates, dark marrow red, toxic core | bosses, minibosses, Pactfall neutral objectives, heavy waves |
| **Voidship host** | infected craft / orbital wreckage: hull plates as armor, engines as organs, cables as tendrils, toxic-green breach heart | void-black hull, gunmetal, bruisedViolet shadow tissue, verdigris scarring | Starblight, Scourge-Fighter, Orbital-Breach-Carrier, orbital bosses |

For every Scourge batch, record both the **threat role** (Ripper, Spitter, elite, boss, craft, carrier…) and the **host family** so the army stays varied but coherent.

---

## 10. One look, many cameras — identity never changes

The approved comic-ink master pins the **rendering style and grade;** per-game
**camera framing** changes around it. Same sculpt, same materials, same contours,
same colours — re-shot from the game's angle. The canonical framing map is
in [[DESIGN]]:

| Game | Camera framing |
|---|---|
| [[Scourge-Survivors]] | first-person billboard sprite, front-facing, full body |
| [[Deadlane]] | top-down / high-angle, silhouette readable from above |
| [[Pactfall]] | isometric 3/4 champion scale |
| [[Brawl]] | side-on / 3/4 trench-fighter scale, readable from Duel and arena distance |
| [[Starblight]] | side-on / top-down arcade, crisp readable silhouette |
| [[Redline]] | side-on Sonic-like runner profile |
| [[Rothulk]] | side-on Mario-like platformer profile |

**Framing is allowed to change; the creature's identity — its silhouette signature, its materials, its color — is not.** The per-game style-ref *is* the per-game camera convention made concrete.

---

## 11. Backgrounds — pick one, never mix

| Track | Background | When |
|---|---|---|
| **CUTOUT** (default for game assets) | real transparency | sprites, portraits, weapons, pickups, icons, effects. Render models with alpha, or ask Codex image generation for a transparent background and keep the alpha it returns (checked 2026-12-25). |
| **PLATE** | plain mid-tone field, or a scene in the quiet world colours (§16) | bestiary plates, key art, marketing, title screens, website portraits. In a 3D game, build the scene from the real arena and models. |

Never key black or near-black out: it also erases the ink. Check contours on a mid-grey background before promotion. Near-black void plates made before 2026-12-27 are historical; do not make new ones except for a deliberately dark story moment.

**No separate "hi-fi" or website track.** Key art, marketing plates, and website portraits use the same ink medium (§1–2). Any prompt asking for pixel art, halftone dots, stipple, noisy speckled lights, or dotted texture is off-canon unless explicitly marked as legacy scaffolding.

---

## 12. The negative-prompt set

Style exclusions for isolated subjects and cutouts. For a UI board, drop the text and HUD entries; for a group plate, drop `multiple characters`; for key art and environments, drop the scenery and floor entries. On providers with a real negative prompt these map there; on providers without one, fold them into the positive suffix as `only / single / plain` constraints, or add them once as a closing `Avoid:` list (what `assetgen` does). Pixel art and dotted/noisy effects are exclusions for all new work:

```text
photorealistic, photographic skin, shallow depth of field, lens bokeh, soft-shaded 3D render,
painterly rendering, gradients, scattered scratches, heavy grime texture,
subject lost in black shadow, chrome reflections, pixel art, visible square pixel grid, ordered dithering, halftone dots,
stipple, dotted light artifacts, noisy speckles, airbrushed, anime, cute, chibi, slender elegant
graceful proportions, symmetrical pretty anatomy, humanoid fantasy knight in clean
plate armor, medieval robes capes or swords, clean minimal sci-fi, superhero
proportions, soft diffuse lighting, soft glow or bloom,
glossy beauty render, pastel colors, rainbow saturation, cool blue or teal grade,
magenta cyan or any neon glow, clean white background, background scenery or
landscape, floor plane or ground shadow, multiple characters, text watermark or
logo, UI frames or HUD, cropped or close-up framing that hides the silhouette
```

### Drift corrections (apply the matching exclusion when a batch slips)

- **Too generic** → add one or two clear faction marks: scorch, repair weld, breach wound, blood, or rust.
- **Too dark or dirty** → lift the shadows, remove scattered marks, group the colours into fewer, larger areas.
- **Too neon** → strip magenta / cyan / cyberpunk glow.
- **Too fantasy** → strip medieval armor / robes / capes / swords.
- **Too human-for-Scourge** → push parasite takeover (tendrils, ruptured tissue, chitin over bone/metal, breach cores).
- **Too-generic-monster Scourge** → show *what host* it is wearing/consuming.
- **Too-samey Scourge** → keep the grammar, switch host family.

---

## 13. Active Comic Prompt Skeleton

Every recipe inherits the same spine — the comic house look (§2), the colour rules (§7, §16), and the Scourge parasite rule (§9). For 3D games, use prompts for concepts only; the final art is modelled (§16). Build prompts from these blocks and change only the subject, camera, and deliverable:

```text
[HOUSE LOOK]   clean comic-book / cel-shaded ink game asset, bold black contour
               lines, flat colours with two hard shadow steps, calm grouped colours,
               readable silhouette-first design, a few deliberate chips and cracks,
               clean surfaces, crisp cutout-friendly edges
[SUBJECT]      {the variable block — creature, character, weapon, UI, arena}
[FRAMING]      the target game's camera / asset job
[LIGHTING]     one flat lit side, one thin hard hellfire rim on the other, dark
               but readable shadow side, flat hot shapes in wounds, vents and eyes,
               toxic-green only in Scourge parasite cores
[BACKGROUND]   transparent for runtime sheets, plain mid-tone plate for
               lore/marketing (§11), never wallpaper scenery for a sprite sheet
[NEGATIVES]    no pixel art, no halftone dots, no stipple, no dotted light artifacts,
               no noisy speckles, no scattered scratches, no grime texture,
               no painterly sparkle, no text unless UI type is
               the actual deliverable
```

**FPS enemy sheet clause:**

```text
front, true side, and back views of the same design, full body, feet on one
baseline, generous padding, transparent-cutout friendly, clean comic/cel ink,
silhouette readable at first-person combat distance.
```

**FPS weapon sheet clause:**

```text
first-person weapon viewmodel with readable hands, thumb and fingers wrapped
around a natural grip, no side handle, muzzle pointing away from the player into screen space,
not reversed, clean comic/cel ink, transparent-cutout friendly background.
```

**UI / onomatopoeia clause** (layout exploration only; shipping words are live text, see §17):

```text
comic-page UI board with slanted ink panels, heavy black borders, chunky
hand-lettered display type, readable impact words such as KRAK, CHUNK, THUD,
RIP, BURN, HEADSHOT, RELOAD; no pixel font, no halftone, no noisy speckles.
```

## 14. Historical Pixel Recipes

The pixel recipes below are retained for old asset archaeology and temporary scaffolding only. They are **not** the active target for new Deadrot masters. Their void background, grime, and grade wording also predates the current §6, §7, and §11.

Every recipe below inherits the same spine — the house look (§2) and the DOOM grade (§7) — and changes only the **camera, scale/anchor, and background track.** Build each prompt from five frozen blocks plus one variable block; freeze everything except `{...}` fields:

```text
[HOUSE LOOK]   high-detail medium-chunky PIXEL ART game sprite, visible square pixel grid,
               hard crisp edges, ordered dithering, exaggerated readable silhouette
[SUBJECT]      {the variable block — the only thing you rewrite per asset}
[FRAMING]      the GAME_FRAMING string for the target game / asset type
[LIGHTING]     one hard hellfire rim-light, orange→red, deep falloff into crushed shadow,
               internal emissive glow from maw / eyes / wounds / breach cores
[BACKGROUND]   one of the two tracks (§11) — never both in one prompt
[GRADE TAIL]   the DOOM grade tail (below) — in the prompt AND re-locked in post via LUT
```

**The grade tail (paste verbatim on every creature/render recipe):**

```text
high-detail medium-chunky PIXEL ART, visible square pixel grid, hard crisp edges,
ordered dithered shading, fixed limited DOOM palette, blood and rust and gunmetal,
hellfire ember light, grimy industrial, high contrast, heavy shadows, NO neon, no
text, centered, NOT smooth 3D render, NOT photorealistic, NOT painted concept art.
```

**The HERO/VOID background clause (the default, paste in `[BACKGROUND]`):**

```text
plain near-black void background (#0a0a0a), no scenery, no props, no other creatures,
no floor plane, no cast shadow on a ground, no text, no watermark, no logo.
```

### 14.1 Legacy pixel recipe: FPS billboard — `scourge-survivors` (multi-view: front / side / back)

- **Framing:** *first-person game billboard sprite, front-facing, full body.* Subject faces camera dead-on (front); side and back views share the identical design so the engine can mirror the side in code.
- **Scale / anchor:** single centered full-body figure, **feet on one baseline,** no cropped boots, generous even padding. Legacy pixel-grid targets after post were **rank-and-file ≈ 110 px tall; bosses ≈ 180 px tall.** New comic production sheets should keep higher source resolution and clean cutout padding.
- **Look notes:** this is the **hero of the hero track** — seen nose-to-nose. Push the strongest internal emissive. Keep the silhouette legible in pure black at FPS distance. Side view = true profile (mirrorable); back view = rig / backpack / host-rupture readable. All three views are the *same design* — generate as a set or restate invariants between calls.

```text
high-detail medium-chunky PIXEL ART game sprite on a visible square pixel grid, hard crisp edges,
ordered dithered shading, fixed limited DOOM palette, exaggerated readable silhouette. {SUBJECT —
for Scourge use one host family + parasite grammar; for Pyre/Warden use the faction read}. This is
the {front-facing / true-side profile / rear} view — keep the design identical across all views.
First-person game billboard sprite, front-facing, full body, single centered subject, feet
anchored to one baseline, no cropped boots, generous padding.
Lit by one hard hellfire rim-light, orange-to-red from a low side angle, deep falloff into
crushed near-black shadow, internal emissive hellfire glow from the maw / eyes / open wounds
{and toxic-green breach cores if Scourge}.
plain near-black void background (#0a0a0a), no scenery, no props, no other creatures, no floor
plane, no cast shadow, no text, no watermark, no logo.
high-detail medium-chunky PIXEL ART, blood and rust and gunmetal, hellfire ember light, grimy
industrial, high contrast, heavy shadows, NO neon, no text, centered, NOT smooth 3D render.
```

### 14.2 Legacy pixel recipe: Top-down — `deadlane`

- **Framing:** *top-down / high-angle game sprite, silhouette readable from above.* High oblique looking down on the crown, shoulders, and weapon footprint.
- **Scale / anchor:** centered, full body, baseline at the feet / base footprint. Blockier silhouette than the FPS avatar — units are seen small.
- **Look notes:** the head/shoulder mass and the weapon-or-tool footprint are the entire read at TD zoom. **Bias the hellfire rim toward the top edges** (crown, shoulders, pauldrons). Avoid thin limbs that vanish at scale; thicken silhouette-defining features.

```text
high-detail medium-chunky PIXEL ART game sprite on a visible square pixel grid, hard crisp edges,
ordered dithered shading, exaggerated readable silhouette, bold blocky mass that survives shrinking.
{SUBJECT}.
Seen from a high angle looking down on the crown of the head and shoulders.
Top-down / high-angle game sprite, silhouette readable from above, single centered subject,
full body within frame, ground contact at one baseline.
Lit by one hard hellfire rim-light, orange-to-red, biased toward the top edges (crown,
shoulders), deep crushed shadow, internal emissive glow {and toxic-green breach cores if
Scourge}.
plain near-black void background (#0a0a0a), no scenery, no props, no other creatures, no floor
plane, no cast shadow, no text, no watermark, no logo.
high-detail medium-chunky PIXEL ART, blood and rust and gunmetal, hellfire ember light, grimy
industrial, high contrast, heavy shadows, NO neon, no text, centered, NOT smooth 3D render.
```

### 14.3 Legacy pixel recipe: Isometric 3/4 — `pactfall`

- **Framing:** *isometric 3/4-view game sprite, champion scale.* Classic MOBA three-quarter down-angle (~30–45°), body turned slightly so depth and the weapon-side read.
- **Scale / anchor:** centered full body, **feet on one baseline,** champion-hero proportions — more heroic than the PvE games.
- **Look notes:** the **most stylized, most heroic** lane. Exaggerate the power-triangle and the team-read shape so opposing teams are told apart at iso distance. Neutral Scourge units must **interrupt both human palettes** with toxic-green breach corruption, host takeover, and wet bio-gore. Keep the champion grounded — clear contact baseline, no floating.

```text
high-detail medium-chunky PIXEL ART game sprite on a visible square pixel grid, hard crisp edges,
ordered dithered shading, exaggerated heroic champion silhouette. {SUBJECT — push the arena-readable shape;
neutral Scourge must interrupt the human palettes with toxic-green breach corruption and wet
bio-gore}. Body turned slightly into a three-quarter hero pose.
Isometric 3/4-view game sprite, champion scale, single centered subject, full body, feet
anchored to one baseline, generous padding.
Lit by one hard hellfire rim-light, orange-to-red raking across the three-quarter turn to model
volume, deep crushed shadow, internal emissive glow {and toxic-green breach cores if Scourge}.
plain near-black void background (#0a0a0a), no scenery, no props, no other creatures, no floor
plane, no cast shadow, no text, no watermark, no logo.
high-detail medium-chunky PIXEL ART, blood and rust and gunmetal, hellfire ember light, grimy
industrial, high contrast, heavy shadows, NO neon, no text, centered, NOT smooth 3D render.
```

### 14.4 Legacy pixel recipe: Side-on arcade — `starblight`

- **Framing:** *side-on / top-down arcade space-shooter sprite, crisp readable silhouette.* Pure profile or flat top-down for ships — pick the cleanest arcade read.
- **Scale / anchor:** centered, full subject, anchored on its **long axis** (a ship's hull line, a pilot's vertical). Tight, crisp silhouette.
- **Look notes:** silhouette-first, detail-second. Infected craft / carriers: parasite grammar wraps the hull (chitin over plates, tendrils gripping from inside, a toxic-green breach heart), **never** clean sci-fi glow. Pilots: cockpit-sprite / portrait framing with faction visor read. Hard side-rake rim; emissive thruster/breach light is the only saturated color besides the rim.

```text
high-detail medium-chunky PIXEL ART game sprite on a visible square pixel grid, hard crisp edges,
ordered dithered shading, crisp readable arcade silhouette. {SUBJECT — for infected craft wrap the hull in
parasite grammar (chitin over plates, tendrils from inside, toxic-green breach heart), no clean
sci-fi glow; for pilots use cockpit-sprite framing + faction visor read}. Seen in clean profile.
Side-on / top-down arcade space-shooter sprite, crisp readable silhouette, single centered
subject, anchored on its long axis.
Lit by one hard hellfire rim-light, orange-to-red as a hard side-rake, deep crushed shadow,
internal emissive thruster / breach glow {toxic-green if Scourge}.
plain near-black void background (#0a0a0a), no scenery, no props, no other creatures, no floor
plane, no cast shadow, no text, no watermark, no logo.
high-detail medium-chunky PIXEL ART, blood and rust and gunmetal, hellfire ember light, grimy
industrial, high contrast, heavy shadows, NO neon, no text, centered, NOT smooth 3D render.
```

### 14.5 Legacy pixel recipe: Runner — `redline`

- **Framing:** *side-on Sonic-like runner sprite, profile silhouette readable at courier-lane speed.* Strict left/right profile, running / motion pose, mirrorable in code.
- **Scale / anchor:** centered, full body, **feet on one baseline,** forward-leaning run posture (lead and trailing leg both readable).
- **Look notes:** **motion silhouette over surface detail.** Coiled, forward-driving stance with clear limb extension; the outline must parse in a blur, so simplify fussy noise to one bold shape signature. Profile only. Rim rakes from the rear/side to imply forward thrust; keep emissive marks on the leading edge so they streak readably.

```text
high-detail medium-chunky PIXEL ART game sprite on a visible square pixel grid, hard crisp edges,
ordered dithered shading, exaggerated motion silhouette readable in a blur. {SUBJECT — keep
surface noise low, one bold shape signature}. Strict side profile in a forward-leaning,
mid-stride running pose, lead
and trailing legs both readable.
Side-on Sonic-like runner sprite, profile silhouette readable at courier-lane speed, single
centered subject, feet anchored to one baseline.
Lit by one hard hellfire rim-light, orange-to-red raking from the rear/side to imply forward
thrust, deep crushed shadow, internal emissive glow on the leading edge {toxic-green if Scourge}.
plain near-black void background (#0a0a0a), no scenery, no props, no other creatures, no floor
plane, no cast shadow, no text, no watermark, no logo.
high-detail medium-chunky PIXEL ART, blood and rust and gunmetal, hellfire ember light, grimy
industrial, high contrast, heavy shadows, NO neon, no text, centered, NOT smooth 3D render.
```

### 14.6 Legacy pixel recipe: Platformer — `rothulk`

- **Framing:** *side-on Mario-like platformer sprite, profile silhouette, clear readable pose.* Side profile, neutral/idle or a clear action pose that reads at small scale, mirrorable.
- **Scale / anchor:** centered, full body, **feet on one baseline,** slightly more compact and chunky than the runner — stable, grounded, instantly-parsed shape at small size. Generous padding for jump/attack frames if the asset is a sheet base.
- **Look notes:** **clarity and chunkiness at small scale.** Keep the pose unambiguous, thicken silhouette-defining features, avoid spindly limbs. Still DOOM-graded — grimy, hellfire-lit, **never cute or toy-like** despite the genre.

```text
high-detail medium-chunky PIXEL ART game sprite on a visible square pixel grid, hard crisp edges,
ordered dithered shading, chunky readable silhouette legible at small platformer scale. {SUBJECT — thicken
silhouette-defining features, no thin spindly limbs, keep it grimy and DOOM-graded, never cute}.
Strict side profile in a clear, unambiguous platformer pose.
Side-on Mario-like platformer sprite, profile silhouette, clear readable pose, single centered
subject, feet anchored to one baseline, generous padding.
Lit by one hard hellfire rim-light, orange-to-red from the side, deep crushed shadow, internal
emissive glow {toxic-green if Scourge}.
plain near-black void background (#0a0a0a), no scenery, no props, no other creatures, no floor
plane, no cast shadow, no text, no watermark, no logo.
high-detail medium-chunky PIXEL ART, blood and rust and gunmetal, hellfire ember light, grimy
industrial, high contrast, heavy shadows, NO neon, no text, centered, NOT smooth 3D render.
```

### 14.7 Legacy pixel recipe: Boss

- **Framing:** **use the host game's framing string** — a `scourge-survivors` boss is a front-facing FPS billboard; a `starblight` Orbital-Breach-Carrier is a side-on arcade silhouette. The boss recipe is a *modifier* on the game skeleton, not a separate camera.
- **Scale / anchor:** centered, full body, baseline at feet/footprint. Bigger final pixel-grid target (**bosses ≈ 180 px tall**) and a more complex, asymmetrical silhouette than any base unit — but the **chest/head core stays readable during movement.**
- **Look notes:** a boss is **breach anatomy made into a war body, not a bigger soldier.** One dominant shape signature (horn/mandible crown, shield-organ ring, fused battlefield wreckage) built around a pulsing toxic-green breach core in the chest. The **breach core is the gameplay weak-point** — the brightest emissive element, obvious from play distance. Push internal emissive harder than on fodder.

```text
high-detail medium-chunky PIXEL ART game sprite on a visible square pixel grid, hard crisp edges,
ordered dithered shading, monstrous asymmetrical boss silhouette — breach anatomy made into a war body, not a
larger soldier. {SUBJECT — one dominant shape signature (horn/mandible crown, shield-organ ring,
fused battlefield wreckage) built around a pulsing toxic-green breach core in the chest as the
obvious weak-point}.
{paste the host game's framing string}, single centered subject, full body, feet/footprint on
one baseline.
Lit by one hard hellfire rim-light modeling the bulk, deep crushed shadow, strong internal
emissive hellfire glow, and the brightest emissive element is the toxic-green chest breach core
(the weak-point), readable during movement.
plain near-black void background (#0a0a0a), no scenery, no props, no other creatures, no floor
plane, no cast shadow, no text, no watermark, no logo.
high-detail medium-chunky PIXEL ART, blood and rust and gunmetal, hellfire ember light, grimy
industrial, high contrast, heavy shadows, NO neon, no text, centered, NOT smooth 3D render.
```

### 14.8 Legacy pixel recipe: Tiling texture

- **Framing:** flat, orthographic, **straight-on — no perspective, no rim-light, no single subject.** The one asset type that breaks the creature-render framing. The generator already swaps `kind` to *seamless tileable texture;* let that drive framing — do **not** add the hero/void or chroma clauses.
- **Scale / anchor:** edge-to-edge **seamless tile,** no focal subject, no vignette, even flat lighting so it tiles without seams or hotspots. Square, power-of-two friendly.
- **Look notes:** material-first, palette-locked. The DOOM material set — blackened/scorched gunmetal, rusted iron, battered alloy, riveted/stencilled plate, cracked basalt, soot, dried blood; **Scourge** textures add chitin, wet rupture seams, tendril mesh, and toxic-green node specks (the only place toxic-green appears outside a Scourge subject). No hellfire rim, no internal glow, no centered subject — those are creature-only. Grade to the DOOM palette in post like everything else.

```text
seamless tileable texture, flat orthographic straight-on view, edge-to-edge repeating material,
no subject, no focal point, no vignette, even flat lighting so it tiles cleanly with no visible
seam or hotspot. {SUBJECT — material, e.g. scorched riveted gunmetal plate / rusted battered
alloy / cracked basalt with cooling-lava cracks / Scourge chitin with wet rupture seams and
toxic-green node specks}. Weathered, heavy, grimy: soot, dried blood, scraped edges, chipped paint.
DOOM palette only — void / coal / iron / gunmetal / rust / bone, blood-red grime, hellfire embers
sparingly; toxic-green only on Scourge growth; NO neon, no text, no watermark, no logo.
dark, gritty, DOOM-like, high contrast.
```

### 14.9 Legacy pixel recipe: UI icon

- **Framing:** flat, centered, **single graphic glyph** — not a 3D render. Front-on, no perspective, no rim-light, no environment. Reads as a sigil/marker, not a creature.
- **Scale / anchor:** centered in a square frame with even padding; must **read at small HUD size** (~24–32 px). Hard near-square edges, `rounded.sm` (2px) feel — consistent with [[DESIGN]]'s shape language. Ship flat SVG/vector where possible.
- **Look notes:** one clear silhouette per icon, palette-locked, **ember glow only and sparingly.** **Pyre** = triangular aggressive flame sigil (blood-red + hellfire); **Warden** = square shield/tower sigil (gunmetal + bone); **Scourge** = asymmetrical predatory form with a toxic-green breach node; **Breach** = circular rift with a sickly-green corona; **Lane** = directional corridor marker. No readable letters, no fine gradients that die small, no soft/large glow.

```text
flat centered UI glyph icon, single bold graphic sigil, front-on, no perspective, no 3D render,
no environment, no character. {SUBJECT — icon concept, e.g. Pyre triangular flame sigil / Warden
square shield-tower sigil / Scourge asymmetrical predatory form with toxic breach node / circular
breach rift / directional lane marker}. Hard near-square edges, one clear silhouette, readable at
small HUD size (~24–32 px), even padding in a square frame.
DOOM palette only — {ICON COLORS, e.g. blood-red + hellfire orange for Pyre / gunmetal + bone for
Warden / toxic-green node for Scourge}; sparse ember glow only, no soft large glow, no neon. No
readable text or letters, no watermark, no logo. Flat solid background for clean vectorization.
```

### 14.10 Legacy pixel recipe: FX — blood / ember / muzzle / breach

- **Framing:** flat, centered **VFX burst on a plain near-black field,** front-on, no subject. Built as a particle/impact sprite (one cell or a sheet).
- **Scale / anchor:** centered radial or directional burst with **falloff to transparent at the edges,** built to composite additively over the void scene. Square frame, generous bleed room. Final delivery on transparent alpha.
- **Look notes:** palette discipline is the whole job — colors are **locked: blood splatter** = `#c1121f` gore burst on dark; **ember burst** = `#ff6a00` with fading spark trails; **muzzle flash** = blood-hot red into hellfire orange; **breach glow** = `#8bdc1f` radiant pulse (Scourge cores — the only FX that uses toxic-green). High contrast against near-black, hard ember light, no neon, no soft pastel haze.

```text
centered VFX burst sprite on a plain near-black field, front-on, no subject, no character, no
scenery. {SUBJECT — effect, e.g. gore blood-splatter impact burst / hellfire ember projectile
burst with fading spark trails / weapon muzzle flash / toxic-green Scourge breach pulse}. Radial
{or directional} burst with crisp hot core and falloff to dark/transparent at the edges, generous
bleed room, designed to composite additively.
DOOM palette only — {FX COLOR: blood-red #c1121f / hellfire orange #ff6a00 / blood-hot red into
hellfire orange / toxic-green #8bdc1f for Scourge breach only}; high contrast against near-black,
hard ember light, NO neon, no soft pastel haze, no text, no watermark.
```

---

## 15. Consistency at scale — the workflow

Coherence comes from **conditioning, not seeds.** Seeds are a weak, provider-specific tiebreaker that break the moment an image input is added — never promise reproducibility on a style-ref path. Pin the look with two levers and a discipline.

### The style-reference strategy

Use a reviewed comic-ink master for the target game and asset family; record its
path in the design lock or [[Generation-History]]. Historical pixel reference
files are not active pins. Every generation should be instructed to *match the
rendering style, lighting, and palette; new subject described below.*

> **frozen prompt skeleton + swapped `{SUBJECT}` line + the game's pinned style-ref.**

Studio tooling lives in `../shipshitgames`; it may consume the approved master
as a provider reference, but the tool configuration is not canon stored here.
Deadrot records the resulting original, master, and promotion provenance.

### Per provider

- **gpt-image-2** (default — best amazing-from-one-prompt + prompt adherence): pass the ref via the edit/multi-image endpoint (up to 16 refs). **No seed exists — do not pass one. No transparent background — `opaque`/`auto` only,** so generate on a plain mid-grey background and cut out in post. No negative-prompt field — fold every exclusion into positive `only/single/plain` phrasing. Fix size across the roster (1024×1536 portrait full-body), quality `high`, format `png`.
- **FLUX / fal** (reproducible scriptable workhorse): anchor with **Redux or IP-Adapter at LOW `image_prompt_strength` (0.10–0.25)** so the ref pins *style, not silhouette* — push higher and every creature collapses toward the ref's shape. Real seeds and real `negative_prompt` here (`seed:42`, `guidance_scale ~3.5`, `num_inference_steps ~28`). For per-creature consistency edits use **FLUX Kontext** and restate the invariants. Seed reproducibility breaks once an image ref is attached — treat it as a tiebreaker, not a guarantee.
- **codex / ChatGPT image path:** same gpt-image family underneath — a no-seed, conversational gpt-image-2. Good for the noob loop, not for deterministic batch.

### The noob loop (per asset)

1. frozen skeleton + swapped `{SUBJECT}` line + a reviewed comic-ink master
2. generate 4 candidates
3. eye-pick the best — do **not** tune parameters between picks
4. **rembg** cutout (anime/object model variant for stylized subjects)
5. apply the shared colour LUT / remap, last, identically

### Batch discipline — change one axis at a time

Freeze the approved master, the prompt skeleton, the provider, the model version, the size, and (on FLUX) the seed for a batch. When an asset misses, alter exactly **one** of `{subject line | approved master | one parameter}`, regenerate, and **log what changed** in [[Generation-History]] (the provenance ledger). Vary the host family or faction read; never rewrite the whole prompt.

---

## 16. Comic presentation grammar

The house look (§2) says how a thing is drawn. This section says how the comic page behaves around it. The original *XIII* (2003) is the target for the whole look, not only for panels: real 3D characters drawn as a playable comic. This is settled (Vincent, 2026-12-27); show finished work instead of asking for a style choice. Borrow the technique only: never copy its assets, characters, layouts, lettering, or title treatment. The research is in [[Comic-Style-Exploration-v01]].

Every value marked † is a starting value to tune on a real iPhone build. All sizes are screen points (pt), so they hold on every iPhone display.

**The action comes first.** The fight owns the main panel. Never cover the crosshair, a live threat, its attack path, a weak point, a landing edge, or a touch control. If the space closes, drop the decoration at once.

### Panels and gutters

- Open a new panel only for a change of place, time, or consequence. Continuous action stays in one frame.
- Use a black keyline, a hard offset shadow, and a clean bone gutter: 2 pt† rule, 8 pt† gutter. On a void gutter, switch the keyline to bone so the edge stays visible.
- Slant a panel edge toward an attack. Use square divisions for comparing or choosing.
- Keep labels level and gutters empty.

### Insets

- An inset is earned by a decisive event the player might miss: a precision kill on an elite's core, a breach sealing offscreen, a clue that reveals a hidden route.
- Never use one for routine hits, repeated kills, or tutorial reminders during danger. Never stop play or move the camera for one.
- Try the upper leading corner inside the safe area, then the opposite corner. If neither is clear, skip it.
- At most 25%† of usable width, one at a time, 0.9 s† on screen, 3 s† between insets.
- Any clue shown in an inset must also stay available in the codex or dossier.

### Captions and speech cards

- Location, time, and orders go in rectangular strips with no tail.
- Speech goes on bone with a black edge and a short tail aimed at the speaker. Over comms, replace the tail with a callsign and radio mark. Only a speaker gets a tail; buttons and cards never do.
- The reader advances story cards and can reopen past dialogue.

### Sound words as drawn objects

- Draw the word at runtime from localized text in the display face. Apply the shape, outline, and offset with text transforms or vector paths, never as a baked image.
- Shape the word like its force: sharp rising wedges for a fracture, a wide squat baseline for a landing.
- Bone letters, heavy black outline. Add a blood offset for damage or a hellfire edge for heat. **Never toxic-green lettering.**
- Place it beside the contact point, in open space along the recoil. It may cross only its own burst or inset border, by at most 10%† of letter height, and never a gutter.
- One† sound word on screen at a time, for 0.5 s†. A volley merges into its strongest beat. A banner or callout may show beside it; if they compete for space, the sound word goes first.
- Every decorative sound word must be removable without losing an instruction.

### Menus as pages

- Pause frames the frozen action beside a column of verbs, with objective and kit in a lower strip. Resume has the strongest contrast.
- Mark selection three ways: a pointer, a changed outline, and a blood fill.
- Dossiers combine a portrait, gear, and field notes. On narrow screens, stack them in reading order and keep the main action in reach.

### Line, shadow, and the 3D cel look

Rules for the Unreal games, so 3D reads as the same comic:

- Ink visible silhouettes and major overlaps with an unbroken black contour: 3 pt† for hands and held weapons, 2 pt† for near figures, 1.5 pt† for midrange figures, 1 pt† for distant threats and the world. Interior lines are lighter. Drop them before they shimmer or fill the gaps between limbs.
- Draw the contour as geometry: a slightly larger black copy behind the model. Shading that only darkens faces turned away from the camera leaves flat-sided guns without an outline. Limit the copies to hands, weapons, and the nearest eight† figures.
- Below the lit base, use two† hard shadow steps: one broad material shadow and one near-black contact shadow. No smooth falloff.
- Keep the low hellfire rim on one side only.
- Group wear into deliberate chips, cracks, and welds. No scattered procedural nicks or hatching. Suppress fine texture and normal-map noise with distance; far scenery becomes broad flat masses.
- No halftone, stipple, speckle, or dithering in textures, shaders, or effects.

### Colour in the 3D world

- The world stays quiet: dusty ochre, brown, ash, and grey-violet, grouped into broad masses. Hands, weapons, and enemies must stand out from it.
- Each strong colour has one owner. Saturated red is Scourge flesh and blood. Toxic-green is Scourge organs and acid. Hellfire orange is Pyre heat and attacks. Pale tones are hands and bone.

### Hands and held weapons

- Hands come first. Thumb, knuckles, and fingers are readable and touch the weapon where a person would hold it. No side handle or bracket added only to give a hand a place.
- Pistols take one hand. Long weapons take one hand on the grip and one under the barrel.
- Build a weapon from one large shape and two smaller ones. It must be recognisable as a solid black shape 100 pt† wide. An upgrade changes a large shape, not the trim.
- A single weapon takes at most a third† of the screen width, below the crosshair. Paired weapons enter from the two lower corners at slightly different heights, fire alternately, and leave the centre open.
- The hands and sleeves identify the character; the weapon identifies its power. Each character differs in material, thickness, and cuff shape, readable in greyscale.

### Models, not paintings

- Portraits, title art, weapons, pickups, and upgrade items in a 3D game are cel-shaded models in the same ink as the game. Remove the painted or pixel version when its replacement ships.

### iPhone and accessibility checks

- In SwiftUI narrative pages, support Dynamic Type and reflow panels before shrinking text. Start body copy at 17 pt† and touch targets at 44 × 44 pt. VoiceOver order matches reading order.
- With Reduce Motion on, replace shakes, zooms, and sliding panels with still cuts. Keep the timing and meaning.
- Pair every danger colour with its own shape and label.
- Test on the smallest supported iPhone: in motion, muted, in greyscale, and at large text sizes. The player must still find the attacker, the selected action, and the next objective.

---

## 17. Lettering and voice

Words on the page are instruments, not wallpaper: bold, sparse, readable at a glance.

### Three kinds of combat word

| Kind | Job | Rule |
|---|---|---|
| **Sound word** | decoration: the noise of an impact | may vanish without loss; hidden from VoiceOver |
| **Callout** | information: `HEADSHOT!`, `RELOAD`, `EMPTY`, `LOCKED` | stays in a HUD status card; has a VoiceOver equivalent |
| **Banner** | a change in the fight: `BREACH SURGE`, `BREACH SEALED`, `BREACH-BOSS`, `ELITE WAVE` | keeps its space first, then callouts, then sound words; has a VoiceOver equivalent |

### Rules

- **Silence is the default.** No words for footsteps, chip damage, burn ticks, single pellets, stray wall shots, or ordinary swarm deaths.
- **Length.** Sound word: one word, ten characters at most. Callout, banner, menu item: one to three words. Caption: twelve words at most, one beat per panel.
- **Case.** Sound words, callouts, banners, and headers are ALL CAPS in the display face. Dialogue in balloons and radio cards is ALL CAPS in the comic lettering face; VoiceOver still reads it in sentence case. Captions and codex notes are sentence case.
- **Punctuation.** Sound words take no end punctuation; a hyphen inside a compound such as `KA-CHUNK` is fine. A callout or banner may take one `!` for a lethal headshot, a boss arrival, or an emergency. Never `!!`, `?!`, or an ellipsis.
- **Repetition.** Wait at least 0.5 s† before the same event type letters again. One word per trigger pull or swing, never per pellet or per enemy hit.
- **Live text only.** Never bake sound words, captions, labels, or menu text into sprites, textures, or panel art. Shipping copy comes from localized strings.

### Approved sound words

Each word belongs to one event, so a player can learn it.

| Event | Words | Use |
|---|---|---|
| Light hit | `TAK`, `THUP` | clean single shots only |
| Heavy hit | `CHUNK`, `CRUNCH` | close shotgun blast, high-knockback hit |
| Weak-point break | `KRAK` | non-lethal break; a lethal headshot uses the `HEADSHOT!` callout |
| Blade | `RIP`, `SLASH` | one per connecting swing |
| Explosion | `BOOM`, `KRA-BOOM` | replaces any smaller word |
| Fire | `BURN`, `FWOOSH` | ignition or burst, never burn ticks |
| Reload | `CLACK`, `KA-CHUNK` | beside the `RELOAD` callout |
| Empty weapon | `CLICK` | beside the `EMPTY` callout |
| Shield or armour | `PING`, `CLANG` | shield deflect; metal plate |
| Heavy landing or wall | `THUD` | large bodies and concrete |
| Breach opening | `REND` | beside the breach banner |
| Scourge death | `SPLAT`, `BURST` | elites, ruptures, isolated kills |
| Boss arrival | `THOOM` | beside the boss banner |

### Who speaks, and how

- **[[The-Pyre]]:** clipped orders, burn counts, dry gallows math. Never sermons.
- **[[The-Wardens]]:** flat logbook prose about walls, clocks, reserves, and cost. Never glory.
- **[[The-Listeners]]:** quiet field-tape notes: counts, gaps, open questions. They never claim proof.
- **The [[Scourge]]:** no dialogue, speech card, or narrator. The Choir may replay the voices of the dead and the taken ([[CANON]]). Show that only as a degraded, unverified recording, never as Scourge speech, and never confirm that a person remains.

Voice examples, not new lore:

> **Pyre:** "One repeater left. One tank left. Fair trade."
> **Warden:** "Hold the choke five minutes. Drop the shutter at red."
> **Listener:** "Three pulses before the pack reconnects. Record it. Never answer."

---

## 18. Pointers — where the rest lives

- **Tokens (authoritative):** [[DESIGN]] — the 11-color palette, type, UI, shape, and component tokens. Never relitigate them here.
- **Production boundary:** [[DESIGN]] identifies the Deadrot custody paths; reusable generator tooling lives in `../shipshitgames`.
- **Provenance:** [[Generation-History]] — the per-batch ledger; every generation logs prompt, provider, params, and what one axis changed.
- **Canon to honor:** [[Scourge]], [[Scourge-Host-Families]], the Bestiary tier entries, and [[The-Pyre]] / [[The-Wardens]] / [[The-Listeners]].
- **World & tone:** [[Premise]] and the per-game pages.

This bible supersedes the old `Character-Sprite-Direction.md` and `Character-Prompt-Library.md` — their useful content (faction blocks, host-family blocks, the drift menu, the per-game framing) is folded in above. Point at this file; do not maintain parallel prompt copies.
