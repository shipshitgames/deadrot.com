// Data-only content for the public docs page. No JSX lives here; the sibling
// page.tsx is pure layout over these records.
import { BookOpen, type LucideIcon, RadioTower, Swords } from "lucide-react";

import type { GameSlug } from "@/lib/games/showcase";

export const contents = [
  { label: "Start", href: "#start" },
  { label: "Apps", href: "#apps" },
  { label: "Games", href: "#games" },
  { label: "Packages", href: "#packages" },
  { label: "Lore", href: "#canon" },
  { label: "Workflow", href: "#workflow" },
];

/** Where each game sits in the story. */
export const canonRoles: Record<GameSlug, string> = {
  "scourge-survivors":
    "A lone Purger goes where the Wardens can only hold the line: down into the breach, to burn it at the source.",
  brawl: "Lost soldiers meet in a shell hole after the lane breaks, with the Scourge close enough to hear them.",
  pactfall: "The Pyre and Wardens settle doctrine grudges in sanctioned arenas. The Pact bends, but it must not break.",
  deadlane: "Engineers, gunners and wall-builders break up the horde at a chokepoint before it reaches the holdouts.",
  redline: "Couriers outrun the Choir's predictions to keep severed holdouts talking.",
  rothulk: "A saboteur climbs a beached Scourge breach-ship, reaches the breach-core and ignites it.",
  starblight:
    "Pilots burn Scourge spores, infected wreckage and living carrier-ships out of orbit before they reach the ground.",
  warline:
    "The war console of the Resistance era tracks where the Pact holds and which operations buy the world more time.",
};

export const principles = [
  "Canon lives in apps/lore/content. This site reflects it; it does not replace it.",
  "The Scourge are parasites and host-takeover organisms, never generic monsters.",
  "Toxic green belongs to Scourge infection, breach cores, and parasite nodes.",
  "The browser games are frozen previews. New game work happens on the iPhone games, in their own repositories.",
  "Bun and Turbo are the default workspace tools.",
];

export const scourgeFacts = [
  "Host-dependent parasite with no native form. It wears flesh, machines, ships, fungus, and dead-world biology.",
  "Not evil in the moral sense. It is an AI-like survival optimizer with no off-switch and no mercy.",
  "The Choir is the connection, not a single boss. There is no general to assassinate.",
  "The Choir has limited radius. Repeaters and dense swarm mass extend it; sever them and the local horde goes feral.",
  "Humanity wins locally through isolation and starvation. You buy the world time; you do not erase the whole Scourge.",
];

export const hostFamilies = [
  "Rot-infested flesh hosts",
  "Chitin warhosts",
  "Mycelial spore hosts",
  "Machine-graft hosts",
  "Bone titan hosts",
  "Voidship hosts",
];

export const appSurfaces: {
  icon: LucideIcon;
  path: string;
  title: string;
  href?: string;
  description: string;
}[] = [
  {
    icon: BookOpen,
    path: "apps/web",
    title: "Public Site And Docs",
    href: "/",
    description: "The deadrot.com site: home page, games, lore, bestiary, characters, and these docs.",
  },
  {
    icon: BookOpen,
    path: "apps/lore",
    title: "Lore Vault",
    href: "/lore/",
    description: "The Obsidian-rooted canon vault at apps/lore/content. The public story is on the lore page.",
  },
  {
    icon: Swords,
    path: "apps/games/{scourge-survivors,deadlane,pactfall,brawl,starblight,redline,rothulk}",
    title: "Seven Browser Previews",
    description: "Early versions of seven of the games. They are free to play and get no new features.",
  },
  {
    icon: RadioTower,
    path: "apps/games/warline",
    title: "Warline Browser Preview",
    href: "/warline/",
    description: "The early version of the war map, which collects results from the other browser previews.",
  },
];

export const packages = [
  {
    name: "@deadrot/catalog",
    path: "packages/catalog",
    description:
      "Single source of truth for the game roster, routes, ports, deployment records, and seven-fronts-plus-Warline architecture.",
  },
  {
    name: "@deadrot/game-kit",
    path: "packages/game-kit",
    description:
      "Shared Deadrot game runtime: audio, VFX/juice, core utilities, codex mapping, and cross-game war records.",
  },
  {
    name: "@shipshitgames/ui",
    path: "packages/ui",
    description:
      "Private Deadrot workspace UI: React components, CSS-first classes, settings, music, menu configuration, and lobby navigation.",
  },
  {
    name: "@shipshitgames/assets",
    path: "packages/assets",
    description: "Canon asset catalog, entity matrix, shared FX/UI/audio/font records, and typed asset resolvers.",
  },
  {
    name: "@shipshitgames/warline",
    path: "packages/warline",
    description: "Pure world-state model, reducers, commands, operation contract, summary helpers, and client SDK.",
  },
];

export const commands = [
  {
    title: "Install And Build",
    lines: ["bun install", "bun run build", "bun run typecheck"],
  },
  {
    title: "Package Checks",
    lines: [
      "cd packages/ui && bun run typecheck",
      "cd packages/game-kit && bun run test:unit",
      "cd packages/warline && bun run test",
      "cd packages/catalog && bun run test",
    ],
  },
  {
    title: "Asset Custody",
    lines: ["bun run --cwd packages/assets assets:check", "bun run --cwd packages/assets assets:index:check"],
  },
  {
    title: "Repository Catalog",
    lines: ["bun run docs:catalog", "bun run docs:catalog:check"],
  },
];

export const nextDocs = [
  "Split this page into /docs/games, /docs/catalog, /docs/assets, and /docs/warline when the material gets deeper.",
  "Promote package README content into public docs while keeping code-level API details close to each package.",
  "Add contribution docs once the open-core repo, game repos, and lore repo policies settle.",
];
