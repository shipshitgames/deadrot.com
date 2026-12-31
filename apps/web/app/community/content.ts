import { createSocialMetadata } from "@/lib/social";

// Static copy for /community. The live data (games, feedback URLs, facts) is
// derived in @/lib/community; this module only holds the page's prose so the
// layout in page.tsx stays a pure render.

export const metadata = createSocialMetadata({
  title: "Community",
  description: "Play the early browser versions of the Deadrot games, report what breaks and suggest ideas for iPhone.",
  path: "/community",
  openGraphTitle: "Deadrot Community",
});

export const hero = {
  eyebrow: "Community",
  title: "Help shape the games",
  lede: "We are making eight Deadrot games for iPhone. Until they reach the App Store, you can play the early browser versions for free. Tell us what broke and what you want to see on iPhone.",
} as const;

export const games = {
  eyebrow: "The games",
  title: "Pick a game",
  lede: "Each button opens a GitHub issue with the details filled in. You need a free GitHub account to send it.",
} as const;

export const facts = {
  eyebrow: "Good to know",
  title: "What to expect",
} as const;
