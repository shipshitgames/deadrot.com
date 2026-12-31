import { buildFeedbackUrl, knownIssuesUrl } from "@/lib/feedback";
import { SHOWCASE_GAMES, type ShowcaseGame, STATUS_LINES } from "@/lib/games/showcase";

// The games, their status and their pitch come from the same list as the homepage,
// so this page cannot tell a different story.

export interface CommunityGame extends Pick<ShowcaseGame, "slug" | "title" | "genre" | "blurb" | "browserPath"> {
  statusLine: string;
  bugUrl: string;
  ideaUrl: string;
  knownIssuesUrl: string;
}

export const communityGames: CommunityGame[] = SHOWCASE_GAMES.map((game) => ({
  slug: game.slug,
  title: game.title,
  genre: game.genre,
  blurb: game.blurb,
  browserPath: game.browserPath,
  statusLine: STATUS_LINES[game.status],
  bugUrl: buildFeedbackUrl({ scope: game.slug, scopeLabel: game.title, kind: "bug" }),
  ideaUrl: buildFeedbackUrl({ scope: game.slug, scopeLabel: game.title, kind: "idea" }),
  knownIssuesUrl: knownIssuesUrl(game.slug),
}));

export const FEEDBACK_FACTS: readonly string[] = [
  "The iPhone games are where the work happens. None is on the App Store yet.",
  "The browser versions are early previews. They stay free, but get no new features.",
  "We fix a browser preview when something stops it from working.",
  "Ideas for the iPhone games are welcome. Every report is a public GitHub issue you can follow.",
];

export const SITE_FEEDBACK_URL = buildFeedbackUrl({
  scope: "site",
  scopeLabel: "the deadrot.com site",
  kind: "idea",
});
export const RELEASE_NOTES_URL = "/builds";
export const SITE_KNOWN_ISSUES_URL = knownIssuesUrl();
