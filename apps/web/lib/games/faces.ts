/**
 * Which game art stands for whom in the story. Every entry follows the canon; a
 * character or faction that is not listed has no approved picture yet.
 */
import { fighterMedia, gameArt, UNIVERSE } from "./art";

export interface Face {
  src: string;
  name: string;
}

const purger = (slug: string, name: string): Face => ({
  src: fighterMedia("scourge-survivors", slug).portrait,
  name,
});

const PURGERS: Record<string, Face> = {
  ranger: purger("ranger", "Ranger"),
  bulwark: purger("bulwark", "Bulwark"),
  vector: purger("vector", "Vector"),
  patch: purger("patch", "Patch"),
};

/** The Purgers have portraits; a hero who leads a game stands on its cover. */
const CHARACTER_FACES: Record<string, Face> = {
  ...PURGERS,
  "pyre-duelist": { src: gameArt("pactfall", "cover"), name: "Pyre Duelist" },
  "pyre-interceptor-pilot": { src: gameArt("starblight", "cover"), name: "Pyre Interceptor Pilot" },
  "pyre-courier": { src: gameArt("redline", "cover"), name: "Pyre Courier" },
  "pyre-saboteur": { src: gameArt("rothulk", "cover"), name: "Pyre Saboteur" },
};

const CREATURE_FACES: Record<string, Face> = {
  scourge: { src: gameArt(UNIVERSE, "cover"), name: "The Scourge" },
  "swarm-ripper": { src: gameArt("scourge-survivors", "cover"), name: "Swarm Ripper" },
};

/** No game hero belongs to the Listeners. */
const FACTION_FACES: Record<string, Face[]> = {
  "the-pyre": Object.values(PURGERS),
  "the-wardens": [
    { src: gameArt("deadlane", "cover"), name: "Warden sentinel" },
    { src: gameArt("brawl", "cover"), name: "Ditch" },
  ],
  scourge: [{ src: gameArt("scourge-survivors", "cover"), name: "Swarm Ripper" }],
};

export function characterPortrait(slug: string): Face | null {
  return CHARACTER_FACES[slug] ?? null;
}

export function creaturePortrait(slug: string): Face | null {
  return CREATURE_FACES[slug] ?? null;
}

export function factionFaces(slug: string): Face[] {
  return FACTION_FACES[slug] ?? [];
}
