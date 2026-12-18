import { describe, expect, test } from "bun:test";

import { ACCESS_STATE_LABEL, ACCESS_STATE_ORDER, accessState } from "@/lib/access-state";
import type { GameStatus } from "@/lib/content";

describe("accessState", () => {
  test("maps dev-status to a preview state", () => {
    expect(accessState("PLAYABLE")).toBe("available");
    expect(accessState("IN DEV")).toBe("preview");
    expect(accessState("CONCEPT")).toBe("waitlist");
  });

  test("an unknown status degrades to waitlist (never throws)", () => {
    expect(accessState("MYSTERY" as GameStatus)).toBe("waitlist");
  });

  test("no label sells a game or calls a browser build finished", () => {
    const copy = ACCESS_STATE_ORDER.map((state) => ACCESS_STATE_LABEL[state])
      .join(" ")
      .toLowerCase();
    expect(copy).not.toMatch(/locked|buy|full release|finished game|out now|launched/);
  });
});
