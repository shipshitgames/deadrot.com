import { clerkMiddleware } from "@clerk/nextjs/server";
import { gameSlugs } from "@deadrot/catalog";
import { type NextRequest, NextResponse } from "next/server";

import { authEnabled } from "@/lib/access";
import { isGameVisibleSync } from "@/lib/flags";

// Every browser build is a free preview, so nothing here asks for a sign-in or a
// purchase. Two jobs remain, and in prod both run BEFORE the next.config rewrites
// that proxy deadrot.com/<slug>/ to each game's Vercel deploy:
//
//   1. The kill-switch: a game whose visibility flag is off redirects home.
//   2. Clerk's session context, which /api/warline/report needs for `auth()`.
//
// The kill-switch uses the SYNC path (isGameVisibleSync), which honors ONLY the
// FLAG_OVERRIDES env kill-switch + registry default; it deliberately does NOT
// consult PostHog (no network on the edge hot path). A PostHog 0% ramp therefore
// never blocks direct /<slug>/ navigation; set a FLAG_OVERRIDES entry to do that.

const GAME_SLUGS: ReadonlySet<string> = new Set(gameSlugs);

const withClerk = clerkMiddleware();

export default function proxy(req: NextRequest, event: Parameters<typeof withClerk>[1]) {
  const slug = req.nextUrl.pathname.split("/")[1] ?? "";
  if (GAME_SLUGS.has(slug) && !isGameVisibleSync(slug)) {
    return NextResponse.redirect(new URL("/", req.url));
  }
  // clerkMiddleware throws on every matched request when only one of the two keys
  // is set, so a half-configured deploy runs without accounts instead.
  if (!authEnabled || !process.env.CLERK_SECRET_KEY) return NextResponse.next();
  return withClerk(req, event);
}

export const config = {
  matcher: [
    // Skip Next.js internals and static assets — but NOT .html: /<slug>/index.html
    // is the playable Vite entry document and must hit the kill-switch like /<slug>/.
    // Raw js/css/media assets need neither job.
    "/((?!_next|[^?]*\\.(?:css|js(?!on)|jpe?g|webp|png|gif|svg|ttf|woff2?|ico|csv|docx?|xlsx?|zip|webmanifest|wasm|mp3|ogg|wav|glb|gltf)).*)",
    // Always run for API routes
    "/(api|trpc)(.*)",
    // Always run for Clerk-specific frontend API routes
    "/__clerk/(.*)",
  ],
};
