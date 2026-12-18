/**
 * Clerk is wired only when its publishable key is present (build-time inlined).
 * Accounts are optional: they identify a player for Warline reports. No game
 * needs one to play, and nothing on this site is sold.
 */
export const authEnabled = Boolean(process.env.NEXT_PUBLIC_CLERK_PUBLISHABLE_KEY);
