/**
 * Which game art stands for whom in the story. Every entry follows the canon; a
 * character or faction that is not listed has no approved picture yet.
 */
import { fighterMedia, gameArt } from "./art";

export interface Face {
  src: string;
  name: string;
}

const purger = (slug: string, name: string): Face => ({
  src: fighterMedia("scourge-survivors", slug).portrait,
  name,
});

const PORTRAITS: Record<string, Face> = {
  ranger: purger("ranger", "Ranger"),
  bulwark: purger("bulwark", "Bulwark"),
  vector: purger("vector", "Vector"),
  patch: purger("patch", "Patch"),
};

/** No game hero belongs to the Listeners. */
const FACTION_FACES: Record<string, Face[]> = {
  "the-pyre": Object.values(PORTRAITS),
  "the-wardens": [
    { src: gameArt("deadlane", "cover"), name: "Warden sentinel" },
    { src: gameArt("brawl", "cover"), name: "Ditch" },
  ],
  scourge: [{ src: gameArt("scourge-survivors", "cover"), name: "Swarm Ripper" }],
};

export function characterPortrait(slug: string): Face | null {
  return PORTRAITS[slug] ?? null;
}

export function factionFaces(slug: string): Face[] {
  return FACTION_FACES[slug] ?? [];
}
