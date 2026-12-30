/**
 * The one place that says what each iPhone game is and how it looks on the site:
 * pitch, status, colours, display font, button shape, drawn title and gameplay
 * footage. The homepage, the gallery, the game pages and the share images all
 * read it. Titles and browser routes come from the shared catalog.
 */
import { GAME_APPS, gameRoute } from "@deadrot/catalog";

/** Gallery order. */
export const SHOWCASE_SLUGS = [
  "scourge-survivors",
  "brawl",
  "pactfall",
  "deadlane",
  "redline",
  "rothulk",
  "starblight",
  "warline",
] as const;

export type GameSlug = (typeof SHOWCASE_SLUGS)[number];

/** Keys of the next/font variables declared in app/fonts.ts. */
export type DisplayFont =
  | "anton"
  | "bowlby"
  | "cinzel"
  | "saira-stencil"
  | "racing"
  | "bangers"
  | "michroma"
  | "black-ops";

export type ButtonShape = "square" | "slant" | "notch" | "point";

/** How far along the iPhone game is. None is on the App Store. */
export type ReleaseStatus = "in-dev" | "prototype";

export interface GameTheme {
  font: DisplayFont;
  /** Slants the display font. */
  italic?: boolean;
  background: string;
  foreground: string;
  muted: string;
  accent: string;
  /** Text on a button filled with the accent. */
  onAccent: string;
  /** The gameplay band. */
  panel: string;
  onPanel: string;
  shape: ButtonShape;
  /** Slant of the picker tiles, in degrees. */
  tileSkew: number;
}

export interface GameFighter {
  /** File name in the game's `fighters` folder and slug of the character page. */
  slug: string;
  name: string;
  line: string;
}

export interface GameShowcase {
  status: ReleaseStatus;
  genre: string;
  blurb: string;
  summary: string;
  highlights: string[];
  theme: GameTheme;
  /** Pixel size of the drawn title, for its aspect ratio. */
  titleSize: readonly [width: number, height: number];
  playHeading: string;
  playBody: string;
  /** Size of `footage.mp4`. Absent for games without a clip. */
  footage?: { width: number; height: number };
  /** Playable fighters, each with a portrait and a clip. */
  fighters?: GameFighter[];
}

/** Pages that belong to the whole universe rather than to one game. */
export const DEADROT_THEME: GameTheme = {
  font: "anton",
  italic: true,
  background: "#0d0d0f",
  foreground: "#efe8d9",
  muted: "#a8a196",
  accent: "#ff6a00",
  onAccent: "#0d0d0f",
  panel: "#ff6a00",
  onPanel: "#0d0d0f",
  shape: "slant",
  tileSkew: -7,
};

export const GAME_SHOWCASE: Record<GameSlug, GameShowcase> = {
  "scourge-survivors": {
    status: "in-dev",
    genre: "First-person horde shooter",
    blurb: "Pick a fighter. Hold Ashgate. Kill the Ashen Crown.",
    summary:
      "Pick a Pyre fighter, survive six waves of Scourge and beat the Ashen Crown. A full run takes about three minutes.",
    highlights: [
      "Four Pyre fighters, each with a different weapon",
      "Six waves, then the Ashen Crown",
      "Twin-stick touch controls with optional auto-fire",
    ],
    theme: DEADROT_THEME,
    titleSize: [1774, 887],
    playHeading: "471 kills in. The Crown is awake.",
    playBody: "Bulwark at wave seven, with the horde behind him and the boss in front.",
    footage: { width: 1280, height: 590 },
    fighters: [
      { slug: "ranger", name: "Ranger", line: "Aim for the head, from any distance." },
      { slug: "bulwark", name: "Bulwark", line: "Get close and blast them back." },
      { slug: "vector", name: "Vector", line: "Keep moving to fire faster." },
      { slug: "patch", name: "Patch", line: "Set them alight, then back off." },
    ],
  },
  brawl: {
    status: "in-dev",
    genre: "One-on-one fighting",
    blurb: "Two fighters, one trench. Read the blow before it lands.",
    summary:
      "Fight as Ditch against a Scourge Ripper in a trench crater. Step, jab, charge a heavy blow or guard, and watch for the tell before each attack.",
    highlights: [
      "Tap to jab, hold to charge a heavy blow",
      "Two enemy attacks, each with its own tell and answer",
      "A rival that punishes button mashing",
    ],
    theme: {
      font: "bowlby",
      background: "#1a0f07",
      foreground: "#f6e6c8",
      muted: "#bfa27c",
      accent: "#f0a01e",
      onAccent: "#1a0f07",
      panel: "#f0a01e",
      onPanel: "#1a0f07",
      shape: "square",
      tileSkew: 0,
    },
    titleSize: [1758, 872],
    playHeading: "Guard the slash. Step out of the cleave.",
    playBody: "Tap to jab, hold for a heavy. Swing without thinking and the rival makes you pay.",
    footage: { width: 1280, height: 640 },
  },
  pactfall: {
    status: "in-dev",
    genre: "Lane battle",
    blurb: "Lead the Pyre across the Sunder and break the Warden seal.",
    summary:
      "Lead the Pyre Duelist across the Sunder. Fight the Warden Bastion, escort your troops to the enemy seal and keep your own standing.",
    highlights: [
      "Play as the Pyre Duelist against the Warden Bastion",
      "Escort your side to the enemy seal",
      "Three abilities to tap or aim by hand",
    ],
    theme: {
      font: "cinzel",
      background: "#141216",
      foreground: "#e9dfcd",
      muted: "#a59b8b",
      accent: "#ff6b2c",
      onAccent: "#141216",
      panel: "#e9dfcd",
      onPanel: "#141216",
      shape: "point",
      tileSkew: 6,
    },
    titleSize: [1768, 885],
    playHeading: "Bring the troops, or the tower stays shut.",
    playBody: "A braced tower barely takes a scratch. Walk your soldiers up to it, then strike while it is open.",
    footage: { width: 1280, height: 590 },
  },
  deadlane: {
    status: "prototype",
    genre: "Tower defence",
    blurb: "Eight tower sites, five waves and one lane to hold.",
    summary: "Build and upgrade towers along the lane and hold the gate through five waves.",
    highlights: ["Five waves to survive", "Eight tower sites to build and upgrade"],
    theme: {
      font: "saira-stencil",
      background: "#081b1d",
      foreground: "#d9efe9",
      muted: "#84aaa6",
      accent: "#2fd6c0",
      onAccent: "#081b1d",
      panel: "#2fd6c0",
      onPanel: "#081b1d",
      shape: "notch",
      tileSkew: 0,
    },
    titleSize: [1766, 862],
    playHeading: "Hold the lane.",
    playBody: "Build on eight sites, upgrade your towers and keep the swarm off the gate.",
  },
  redline: {
    status: "prototype",
    genre: "Courier runner",
    blurb: "Over the barriers, under the gates. Never stop.",
    summary: "Carry the message as far as you can. Jump the barriers, roll under the gates and keep moving.",
    highlights: ["Jump over barriers and roll under gates", "Go for distance and beat your best run"],
    theme: {
      font: "racing",
      background: "#24061a",
      foreground: "#ffe6d6",
      muted: "#c98ea8",
      accent: "#ffb300",
      onAccent: "#24061a",
      panel: "#c21a5b",
      onPanel: "#ffe6d6",
      shape: "slant",
      tileSkew: -16,
    },
    titleSize: [1920, 551],
    playHeading: "Stopping is not an option.",
    playBody: "Jump the barriers, roll under the gates and beat your best distance.",
  },
  rothulk: {
    status: "prototype",
    genre: "Infiltration platformer",
    blurb: "Climb inside the hulk, stomp the parasites and reach the core.",
    summary: "Cross nine decks of a bio-ship, stomp the parasites and reach the core.",
    highlights: ["Nine decks to cross", "Stomp parasites on the way to the core"],
    theme: {
      font: "bangers",
      background: "#141c08",
      foreground: "#eef0cf",
      muted: "#a0a97a",
      accent: "#ff8a1f",
      onAccent: "#141c08",
      panel: "#8dbb2a",
      onPanel: "#141c08",
      shape: "square",
      tileSkew: 4,
    },
    titleSize: [1772, 874],
    playHeading: "The way out is further in.",
    playBody: "Cross the decks, stomp the parasites and get to the core.",
  },
  starblight: {
    status: "prototype",
    genre: "Space shooter",
    blurb: "Dodge the orbital fire and bring the carrier down.",
    summary:
      "Drag to fly while the guns fire by themselves. Clear the swarm, dodge the orbital fire and destroy the carrier.",
    highlights: ["Drag to fly, with auto-fire", "Dodge the beam before it lands", "Destroy the carrier to win"],
    theme: {
      font: "michroma",
      background: "#150a24",
      foreground: "#efe2ff",
      muted: "#a48fc4",
      accent: "#ff7a2e",
      onAccent: "#150a24",
      panel: "#7a35c9",
      onPanel: "#ffffff",
      shape: "notch",
      tileSkew: -7,
    },
    titleSize: [1917, 747],
    playHeading: "The sky is already burning.",
    playBody: "Dodge its fire, stay alive and take the carrier apart.",
  },
  warline: {
    status: "prototype",
    genre: "Turn-based strategy",
    blurb: "Six districts to secure in fifteen turns.",
    summary: "Invest in mills, raise armies and secure six districts in fifteen turns.",
    highlights: ["Six districts, fifteen turns", "Balance your economy against your army"],
    theme: {
      font: "black-ops",
      background: "#0a1428",
      foreground: "#dfe8f5",
      muted: "#8398b8",
      accent: "#5aa9ff",
      onAccent: "#0a1428",
      panel: "#1d4f96",
      onPanel: "#ffffff",
      shape: "square",
      tileSkew: 0,
    },
    titleSize: [1774, 887],
    playHeading: "Fifteen turns to win it.",
    playBody: "Invest in mills, raise armies and take the districts one by one.",
  },
};

export interface ShowcaseGame extends GameShowcase {
  slug: GameSlug;
  title: string;
  /** Path of the free browser version. */
  browserPath: string;
}

function catalogTitle(slug: GameSlug): string {
  const app = GAME_APPS.find((game) => game.slug === slug);
  if (!app) throw new Error(`${slug} is not in the catalog`);
  return app.title;
}

export const SHOWCASE_GAMES: ShowcaseGame[] = SHOWCASE_SLUGS.map((slug) => ({
  ...GAME_SHOWCASE[slug],
  slug,
  title: catalogTitle(slug),
  browserPath: gameRoute(slug),
}));

export const DEFAULT_GAME: GameSlug = "scourge-survivors";

export function getShowcaseGame(slug: string): ShowcaseGame | undefined {
  return SHOWCASE_GAMES.find((game) => game.slug === slug);
}

/** Resolves slugs from the lore tables to games, in gallery order. */
export function showcaseGames(slugs: readonly string[]): ShowcaseGame[] {
  return SHOWCASE_GAMES.filter((game) => slugs.includes(game.slug));
}

export function isGameSlug(value: string): value is GameSlug {
  return Object.hasOwn(GAME_SHOWCASE, value);
}

/** What the site says about how far along each iPhone game is. */
export const STATUS_LINES: Record<ReleaseStatus, string> = {
  "in-dev": "In development for iPhone",
  prototype: "iPhone prototype",
};
