/**
 * Where the game art lives and which widths exist on disk. The files are in
 * `packages/assets/showcase` and come from `scripts/game-media.ts`. The image
 * loader picks between them, so the site serves sensible sizes without an image
 * optimization service.
 */
import { assetUrl } from "@/lib/assets";

/** Folder with the title and scenes of Deadrot itself, next to the games. */
export const UNIVERSE = "deadrot";

export type ArtKind = "title" | "hero" | "cover" | "fighter";

/** Ascending. Each width is a file, e.g. `cover-640.webp`. */
export const ART_WIDTHS: Record<ArtKind, readonly number[]> = {
  title: [480, 1120],
  hero: [1280, 1664],
  cover: [320, 640, 1032],
  fighter: [320, 640],
};

/** The source to give next/image. The loader turns it into a file with `sizedArt`. */
export function gameArt(slug: string, kind: Exclude<ArtKind, "fighter">): string {
  return assetUrl(`/showcase/${slug}/${kind}.webp`);
}

/** Portrait, clip and poster of one fighter. Replace a file to replace what the page shows. */
export function fighterMedia(slug: string, fighter: string) {
  const base = `/showcase/${slug}/fighters/${fighter}`;
  return {
    portrait: assetUrl(`${base}.webp`),
    video: assetUrl(`${base}.mp4`),
    poster: assetUrl(`${base}-poster.webp`),
  };
}

export function footageMedia(slug: string) {
  return {
    video: assetUrl(`/showcase/${slug}/footage.mp4`),
    poster: assetUrl(`/showcase/${slug}/footage-poster.webp`),
  };
}

export function shareImage(slug: string): string {
  return assetUrl(`/showcase/${slug}/share.jpg`);
}

const ART_PATH = /^(.*\/showcase\/[^/]+\/(?:(title|hero|cover)|fighters\/[a-z]+))\.webp$/;

/** The smallest prepared file that covers `width`, or the widest. Other images pass through. */
export function sizedArt(src: string, width: number): string {
  const match = ART_PATH.exec(src);
  if (!match) return src;
  const widths = ART_WIDTHS[(match[2] as ArtKind | undefined) ?? "fighter"];
  const fit = widths.find((candidate) => candidate >= width) ?? widths.at(-1);
  return `${match[1]}-${fit}.webp`;
}
