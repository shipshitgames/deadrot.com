import { describe, expect, test } from "bun:test";

import { communityGames, SITE_FEEDBACK_URL, SITE_KNOWN_ISSUES_URL } from "@/lib/community";
import { FEEDBACK_REPO } from "@/lib/feedback";
import { SHOWCASE_GAMES, STATUS_LINES } from "@/lib/games/showcase";

const labelsOf = (url: string) => (new URL(url).searchParams.get("labels") ?? "").split(",");

describe("communityGames", () => {
  test("lists the homepage games, in the same order and with the same status", () => {
    expect(communityGames.map(({ slug, statusLine }) => [slug, statusLine])).toEqual(
      SHOWCASE_GAMES.map(({ slug, status }) => [slug, STATUS_LINES[status]]),
    );
  });

  test("bug and idea links open a new issue with the game's label", () => {
    for (const game of communityGames) {
      for (const [url, prefix, kind] of [
        [game.bugUrl, "[Bug]", "bug"],
        [game.ideaUrl, "[Idea]", "enhancement"],
      ] as const) {
        expect(new URL(url).pathname).toBe(`/${FEEDBACK_REPO}/issues/new`);
        expect(new URL(url).searchParams.get("title")).toBe(`${prefix} ${game.title}: `);
        expect(labelsOf(url)).toEqual([`game:${game.slug}`, kind]);
      }
    }
  });

  test("known issues filter by the game's label", () => {
    for (const game of communityGames) {
      expect(new URL(game.knownIssuesUrl).searchParams.get("q")).toBe(`is:issue is:open label:"game:${game.slug}"`);
    }
  });
});

describe("site-level feedback URLs", () => {
  test("site feedback opens an idea without a game label", () => {
    expect(new URL(SITE_FEEDBACK_URL).pathname).toBe(`/${FEEDBACK_REPO}/issues/new`);
    expect(labelsOf(SITE_FEEDBACK_URL)).toEqual(["enhancement"]);
  });

  test("open reports lists every open issue", () => {
    expect(new URL(SITE_KNOWN_ISSUES_URL).searchParams.get("q")).toBe("is:issue is:open");
  });
});
