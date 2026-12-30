import type { Metadata } from "next";
import Link from "next/link";

import { GameWall } from "@/components/games/game-wall";
import { SectionHeading } from "@/components/site/section-heading";
import { type ReleaseStatus, SHOWCASE_GAMES } from "@/lib/games/showcase";
import { createSocialMetadata } from "@/lib/social";

export const metadata: Metadata = createSocialMetadata({
  title: "All eight games",
  description: "The eight Deadrot games in the works for iPhone, and how far along each one is.",
  path: "/games",
});

const GROUPS: { status: ReleaseStatus; heading: string }[] = [
  { status: "in-dev", heading: "In development for iPhone" },
  { status: "prototype", heading: "iPhone prototypes" },
];

export default function GamesPage() {
  return (
    <main>
      <section className="page-gutter pb-17 pt-32 desk:pb-24 desk:pt-40">
        <SectionHeading as="h1">All eight games</SectionHeading>
        <p className="mt-5 max-w-[62ch] text-[19px] leading-[1.55]">
          None is on the App Store yet. The games began in the browser, and those early versions are still free to play.
        </p>
        {GROUPS.map(({ status, heading }) => (
          <section key={status} aria-labelledby={`games-${status}`} className="mt-16">
            <h2 id={`games-${status}`} className="mb-10 font-display text-3xl uppercase leading-none">
              {heading}
            </h2>
            <GameWall
              games={SHOWCASE_GAMES.filter((game) => game.status === status)}
              link={(game, card) => (
                <Link href={`/games/${game.slug}`} className="group block">
                  {card}
                </Link>
              )}
              footer={(game) => (
                <a
                  href={game.browserPath}
                  className="mt-1 inline-block py-1 text-[15px] font-bold underline underline-offset-4"
                >
                  Browser preview<span className="sr-only"> of {game.title}</span>
                </a>
              )}
            />
          </section>
        ))}
      </section>
    </main>
  );
}
