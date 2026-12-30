import Link from "next/link";

import { CARD, CARD_LINK } from "@/components/site/page-section";
import { SectionHeading } from "@/components/site/section-heading";
import { gameFactions, getGame } from "@/lib/content";
import type { GameSlug } from "@/lib/games/showcase";

/** What the game is in the war, and who fights in it. */
export function GameWorld({ slug }: { slug: GameSlug }) {
  const lore = getGame(slug);
  if (!lore) return null;
  const { operation, line } = lore.warlineRole;
  const factions = gameFactions(slug);

  return (
    <section id="world" className="page-gutter border-t border-border py-17 desk:py-24">
      <SectionHeading>Its place in the war</SectionHeading>
      <div className="mt-10 grid gap-5 desk:grid-cols-[1.4fr_1fr]">
        <div data-testid="warline-operation" data-slug={slug} className={CARD}>
          <h3 className="font-display text-3xl uppercase leading-none">{operation}</h3>
          <p className="mt-4 max-w-[56ch] text-lg leading-relaxed">{line}</p>
        </div>
        <ul className="grid gap-3">
          {factions.map((faction) => (
            <li key={faction.slug}>
              <Link href={`/factions/${faction.slug}`} className={`${CARD_LINK} block h-full`}>
                <span className="block font-display text-2xl uppercase leading-none">{faction.name}</span>
                <span className="mt-2 block text-muted-foreground">{faction.tagline}</span>
              </Link>
            </li>
          ))}
          <li>
            <Link href="/bestiary/scourge" className={`${CARD_LINK} block h-full`}>
              <span className="block font-display text-2xl uppercase leading-none">The Scourge</span>
              <span className="mt-2 block text-muted-foreground">The enemy in every Deadrot game.</span>
            </Link>
          </li>
        </ul>
      </div>
    </section>
  );
}
