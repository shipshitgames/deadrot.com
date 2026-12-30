import { describe, expect, test } from "bun:test";
import { existsSync } from "node:fs";
import path from "node:path";
import { GAME_APPS } from "@deadrot/catalog";
import { ACCENT_HEX, bestiary, characters, factions } from "@/lib/content";
import { ART_WIDTHS, fighterMedia, footageMedia, gameArt, shareImage, sizedArt, UNIVERSE } from "@/lib/games/art";
import { characterPortrait, creaturePortrait, factionFaces } from "@/lib/games/faces";
import { DEADROT_THEME, type GameTheme, SHOWCASE_GAMES, SHOWCASE_SLUGS, STATUS_LINES } from "@/lib/games/showcase";
import { contrastRatio, themeCss } from "@/lib/games/theme-css";

const PACKAGE = path.join(import.meta.dir, "../../../../packages/assets");
const onDisk = (url: string) => existsSync(path.join(PACKAGE, url.replace(/^\/assets\//, "")));

const themes: [string, GameTheme][] = [
  ["deadrot", DEADROT_THEME],
  ...SHOWCASE_GAMES.map((game): [string, GameTheme] => [game.slug, game.theme]),
];

describe("game showcase", () => {
  test("covers exactly the catalog, at the slugs the studio site redirects to", () => {
    expect([...SHOWCASE_SLUGS]).toEqual([
      "scourge-survivors",
      "brawl",
      "pactfall",
      "deadlane",
      "redline",
      "rothulk",
      "starblight",
      "warline",
    ]);
    expect([...SHOWCASE_SLUGS].sort()).toEqual(GAME_APPS.map((game) => game.slug).sort());
  });

  test("three games are in development, five are prototypes", () => {
    const lines = SHOWCASE_GAMES.map((game) => STATUS_LINES[game.status]);
    expect(lines.filter((line) => line === "In development for iPhone")).toHaveLength(3);
    expect(lines.filter((line) => line === "iPhone prototype")).toHaveLength(5);
  });

  test.each(SHOWCASE_GAMES.map((game) => [game.slug, game] as const))("%s has every file it needs", (slug, game) => {
    for (const kind of ["title", "hero", "cover"] as const) {
      for (const width of ART_WIDTHS[kind]) expect(onDisk(sizedArt(gameArt(slug, kind), width))).toBe(true);
    }
    expect(onDisk(shareImage(slug))).toBe(true);
    for (const fighter of game.fighters ?? []) {
      const media = fighterMedia(slug, fighter.slug);
      for (const width of ART_WIDTHS.fighter) expect(onDisk(sizedArt(media.portrait, width))).toBe(true);
      expect(onDisk(media.video)).toBe(true);
      expect(onDisk(media.poster)).toBe(true);
      expect(characters.some((character) => character.slug === fighter.slug)).toBe(true);
    }
    const { video, poster } = footageMedia(slug);
    expect(onDisk(video)).toBe(game.footage !== undefined);
    expect(onDisk(poster)).toBe(game.footage !== undefined);
  });

  test("the universe has its own title, scenes and share image", () => {
    for (const kind of ["title", "hero", "cover"] as const) {
      for (const width of ART_WIDTHS[kind]) expect(onDisk(sizedArt(gameArt(UNIVERSE, kind), width))).toBe(true);
    }
    expect(onDisk(shareImage(UNIVERSE))).toBe(true);
  });

  test("the faces of a faction come from games that faction fights in", () => {
    for (const faction of factions) {
      for (const face of factionFaces(faction.slug)) {
        const game = /showcase\/([^/]+)\//.exec(face.src)?.[1] ?? "";
        expect(faction.gameSlugs).toContain(game);
      }
    }
    expect(factionFaces("the-listeners")).toEqual([]);
  });

  test("a character or creature stands on the cover of a game it appears in", () => {
    for (const [entries, portrait] of [
      [characters, characterPortrait],
      [bestiary, creaturePortrait],
    ] as const) {
      for (const entry of entries) {
        const game = /showcase\/([^/]+)\//.exec(portrait(entry.slug)?.src ?? "")?.[1];
        if (game && game !== UNIVERSE) expect(entry.appearsIn).toContain(game);
      }
    }
  });
});

describe("themes", () => {
  test.each(themes)("%s text meets 4.5:1", (_name, theme) => {
    const pairs: [string, string, string][] = [
      ["text", theme.foreground, theme.background],
      ["muted text", theme.muted, theme.background],
      ["accent text", theme.accent, theme.background],
      ["button", theme.onAccent, theme.accent],
      ["panel", theme.onPanel, theme.panel],
    ];
    expect(pairs.filter(([, a, b]) => contrastRatio(a, b) < 4.5).map(([name]) => name)).toEqual([]);
  });

  // The card colour on every page: 6% white over the page.
  const card = (background: string) =>
    `#${[1, 3, 5]
      .map((start) => Number.parseInt(background.slice(start, start + 2), 16))
      .map((channel) =>
        Math.round(channel * 0.94 + 255 * 0.06)
          .toString(16)
          .padStart(2, "0"),
      )
      .join("")}`;

  test.each(themes)("%s cards keep muted text and every lore accent readable", (_name, theme) => {
    const texts = { muted: theme.muted, ...ACCENT_HEX };
    const failing = Object.entries(texts).filter(([, hex]) => contrastRatio(hex, card(theme.background)) < 4.5);
    expect(failing).toEqual([]);
  });

  test("the stylesheet has one page rule per game", () => {
    expect(themeCss().match(/^:root:has/gm)).toHaveLength(SHOWCASE_GAMES.length);
  });
});

describe("sizedArt", () => {
  test("picks the smallest file that is wide enough", () => {
    const cover = gameArt("brawl", "cover");
    expect(sizedArt(cover, 200)).toBe("/assets/showcase/brawl/cover-320.webp");
    expect(sizedArt(cover, 640)).toBe("/assets/showcase/brawl/cover-640.webp");
    expect(sizedArt(cover, 3000)).toBe("/assets/showcase/brawl/cover-1032.webp");
  });

  test("works behind an asset origin and leaves other images alone", () => {
    expect(sizedArt("https://assets.example/showcase/brawl/hero.webp", 1300)).toBe(
      "https://assets.example/showcase/brawl/hero-1664.webp",
    );
    const { poster } = fighterMedia("scourge-survivors", "bulwark");
    expect(sizedArt(poster, 320)).toBe(poster);
    expect(sizedArt("/assets/entities/render/a.webp", 640)).toBe("/assets/entities/render/a.webp");
  });
});
