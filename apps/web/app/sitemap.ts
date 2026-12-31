import type { MetadataRoute } from "next";
import { buildNotes } from "@/lib/build-notes";
import { bestiary, characters, factions } from "@/lib/content";
import { SHOWCASE_GAMES } from "@/lib/games/showcase";
import { SITE_URL } from "@/lib/social";

const paths = (folder: string, entries: readonly { slug: string }[]) =>
  entries.map((entry) => `/${folder}/${entry.slug}/`);

/** Every public page of the site. The browser previews are their own apps and are not listed. */
export default function sitemap(): MetadataRoute.Sitemap {
  return [
    "/",
    "/games/",
    "/lore/",
    "/codex/",
    "/builds/",
    "/community/",
    "/docs/",
    ...paths("games", SHOWCASE_GAMES),
    ...paths("factions", factions),
    ...paths("characters", characters),
    ...paths("bestiary", bestiary),
    ...paths("builds", buildNotes),
  ].map((path) => ({ url: `${SITE_URL}${path}` }));
}
