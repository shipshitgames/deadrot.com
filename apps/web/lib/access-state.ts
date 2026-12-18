import type { GameStatus } from "@/lib/content";

// Player-facing state of a game's browser build (#355). Every browser build is a
// free, frozen preview; the shipped games are mobile downloads. Distinct from the
// dev-status (`GameStatus`: PLAYABLE / IN DEV / CONCEPT, which is build maturity).

export type AccessState = "available" | "preview" | "waitlist";

/** The states in presentation order. */
export const ACCESS_STATE_ORDER = ["available", "preview", "waitlist"] as const;

export function accessState(status: GameStatus): AccessState {
  switch (status) {
    case "PLAYABLE":
      return "available";
    case "IN DEV":
      return "preview";
    default:
      // CONCEPT: a design target, nothing to play yet.
      return "waitlist";
  }
}

export const ACCESS_STATE_LABEL: Record<AccessState, string> = {
  available: "Web preview",
  preview: "Early preview",
  waitlist: "Waitlist",
};
