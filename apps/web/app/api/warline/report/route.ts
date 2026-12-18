import { auth } from "@clerk/nextjs/server";
import { PLAYABLE_GAME_SLUGS, type PlayableGameSlug } from "@deadrot/catalog";

import { authEnabled } from "@/lib/access";
import { createWarlineReportHandler, readWarlineBrokerConfig, type WarlineAuthorization } from "@/lib/warline-report";

// Authenticated same-origin broker for game -> Warline reports. Vite games never
// receive an authoritative credential: Clerk establishes the player identity on
// this server, and only this route can attach the PartyKit reporter credential.

async function authorizeGame(): Promise<WarlineAuthorization> {
  if (!authEnabled || !process.env.CLERK_SECRET_KEY) return { status: "unavailable" };

  try {
    const { userId } = await auth();
    return userId ? { status: "allowed", userId } : { status: "signed-out" };
  } catch {
    // Authentication/provider failures must never fall through to an anonymous
    // authoritative write, and must not log provider/config details.
    return { status: "unavailable" };
  }
}

function isReportingGame(value: unknown): value is PlayableGameSlug {
  return typeof value === "string" && (PLAYABLE_GAME_SLUGS as readonly string[]).includes(value);
}

export const POST = createWarlineReportHandler({
  authorizeGame,
  config: readWarlineBrokerConfig,
  fetch: (...args) => fetch(...args),
  isReportingGame,
  now: Date.now,
});
