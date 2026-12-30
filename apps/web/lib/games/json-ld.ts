import { SITE_URL } from "@/lib/social";
import { gameArt, sizedArt } from "./art";
import type { ShowcaseGame } from "./showcase";

/** Structured data for a game page, ready for a `<script type="application/ld+json">`. */
export function videoGameJsonLd(game: ShowcaseGame): string {
  return JSON.stringify({
    "@context": "https://schema.org",
    "@type": "VideoGame",
    name: game.title,
    url: `${SITE_URL}/games/${game.slug}/`,
    image: new URL(sizedArt(gameArt(game.slug, "cover"), 1032), SITE_URL).href,
    description: game.summary,
    genre: game.genre,
    gamePlatform: "iOS",
    applicationCategory: "Game",
    publisher: { "@type": "Organization", name: "Ship Shit Games", url: "https://shipshit.games" },
  }).replaceAll("<", "\\u003c");
}
