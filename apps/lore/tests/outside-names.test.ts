import assert from "node:assert/strict";
import { readdirSync, readFileSync } from "node:fs";
import { join, resolve } from "node:path";
import { test } from "node:test";

const contentRoot = resolve(import.meta.dirname, "../content");

/** Art direction for the people who draw; readers never see it. */
const INTERNAL = /^(?:Art|Assets|Audits|Design|Templates)\/|^DESIGN\.md$|^Universe\/Style-Bible\.md$/;

/** DOOM is matched in capitals and as "Doom x", so the plain word "doom" stays usable. */
const OUTSIDE_NAMES =
  /\bDOOM\b|\bDoom(?:-| x )|\b(?:Blizzard|Berserk|Zerg|StarCraft|Stargate|Mass Effect|Gears of War|God of War|Galaga|Nova Drift|agar\.io)\b|Vampire[- ]Survivors|Smash-style/i;
const PLAIN_DOOM = /\bdoom\b/g;

test("story pages name no other company's games or works", () => {
  const pages = readdirSync(contentRoot, { recursive: true })
    .map(String)
    .filter((file) => file.endsWith(".md") && !INTERNAL.test(file));
  assert.ok(pages.length > 50, "Expected to find the story pages");

  const hits = pages.flatMap((file) => {
    const match = readFileSync(join(contentRoot, file), "utf8").replace(PLAIN_DOOM, "").match(OUTSIDE_NAMES);
    return match ? [`${file}: ${match[0]}`] : [];
  });
  assert.deepEqual(hits, []);
});
