import { GAME_APPS } from "@deadrot/catalog";
import {
  type Accent,
  bestiary,
  type Character,
  type Creature,
  characters,
  charactersByFaction,
  type Faction,
  type Feature,
  factions,
  type GameLore,
  gameLore,
  getCharacter,
  getCreature,
  getFaction,
  type LoreLocation,
  locations,
  type TimelineEvent,
  timelineEvents,
  type Universe,
  universe,
} from "@shipshitgames/assets/lore";
import type { CSSProperties } from "react";

// The lore tables (canon copy) live in @shipshitgames/assets/lore — the typed
// derivative of the Obsidian vault — so this hub can never drift from canon.
// This module layers the roster metadata from @deadrot/catalog on top.

export type { Accent, Character, Creature, Faction, Feature, LoreLocation, TimelineEvent, Universe };

export interface Game extends GameLore {
  repo?: string;
}

// Only games with an app in the catalog have source here.
const GAME_SOURCE_ROOT = "https://github.com/shipshitgames/deadrot.com/tree/master/apps/games";
const SOURCE_SLUGS: ReadonlySet<string> = new Set(GAME_APPS.map((game) => game.slug));

export const games: Game[] = gameLore.map((game) =>
  SOURCE_SLUGS.has(game.slug) ? { ...game, repo: `${GAME_SOURCE_ROOT}/${game.slug}` } : game,
);
export { bestiary, characters, factions, locations, timelineEvents, universe };

// ── Accent system ────────────────────────────────────────────────────────────
/** The lore accents, light enough to read as text on the dark cards (4.5:1). */
export const ACCENT_HEX: Record<Accent, string> = {
  blood: "#f4604f",
  hellfire: "#ff6a00",
  toxic: "#8bdc1f",
  rust: "#d08558",
  bone: "#e9e3d6",
};

/** Spread onto a wrapper to tint everything under it via `var(--page-accent)`. */
export function accentVars(accent: Accent): CSSProperties {
  return { ["--page-accent" as string]: ACCENT_HEX[accent] } as CSSProperties;
}

// ── Lookups + relations ──────────────────────────────────────────────────────
export const getGame = (slug: string) => games.find((g) => g.slug === slug);
export { charactersByFaction, getCharacter, getCreature, getFaction };

/** Factions that fight in a game. */
export const gameFactions = (slug: string) => factions.filter((f) => f.gameSlugs.includes(slug));
