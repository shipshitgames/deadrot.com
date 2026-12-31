import { expect, test } from "bun:test";
import { readdirSync, readFileSync } from "node:fs";

import { GAME_APPS } from "../packages/catalog/index.js";

const read = (path) => readFileSync(new URL(`../${path}`, import.meta.url), "utf8");
const slugs = (table) => new Set(JSON.parse(read(`packages/assets/lore/${table}.json`)).map(({ slug }) => slug));
const { redirects } = JSON.parse(read("apps/lore/vercel.json"));
const HUB = "https://deadrot.com";

const SECTIONS = {
  Bestiary: { slugs: slugs("bestiary"), page: (slug) => `/bestiary/${slug}/` },
  Characters: { slugs: slugs("characters"), page: (slug) => `/characters/${slug}/` },
  Factions: { slugs: slugs("factions"), page: (slug) => `/factions/${slug}/` },
  Games: { slugs: new Set(GAME_APPS.map(({ slug }) => slug)), page: (slug) => `/games/${slug}/` },
  Locations: { slugs: slugs("locations"), page: (slug) => `/codex/#codex-location-${slug}` },
};

test("every vault page with a page on deadrot.com redirects to it", () => {
  const targets = new Map(redirects.map(({ source, destination }) => [source, destination]));
  const files = readdirSync(new URL("../apps/lore/content", import.meta.url), { recursive: true });
  let matched = 0;
  for (const file of files.filter((name) => name.endsWith(".md"))) {
    const path = `/${file.slice(0, -".md".length)}`;
    const section = SECTIONS[path.split("/")[1]];
    const slug = path.split("/").at(-1).toLowerCase();
    if (!section?.slugs.has(slug)) continue;
    matched += 1;
    expect(targets.get(path), path).toBe(HUB + section.page(slug));
  }
  expect(matched).toBeGreaterThan(50);
});

test("everything else goes to /lore/, and that rule comes last", () => {
  expect(redirects.at(-1)).toEqual({ source: "/(.*)", destination: `${HUB}/lore/`, permanent: false });
  const sources = redirects.map(({ source }) => source);
  expect(new Set(sources).size).toBe(sources.length);
});
