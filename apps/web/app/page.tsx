import type { Metadata } from "next";
import Link from "next/link";

import { FACTIONS_HEADING, FACTIONS_TEXT, FactionCards } from "@/components/faction/faction-cards";
import { GameHero } from "@/components/games/game-hero";
import { GamePlay } from "@/components/games/game-play";
import { GamePicker } from "@/components/games/game-strip";
import { GameWall } from "@/components/games/game-wall";
import { ShowcaseLink, ShowcaseProvider } from "@/components/home/showcase-provider";
import { PageSection } from "@/components/site/page-section";
import { SectionHeading } from "@/components/site/section-heading";
import { WorldBanner } from "@/components/site/world-banner";
import { Button } from "@/components/ui/button";
import { universe } from "@/lib/content";
import { DEFAULT_GAME, SHOWCASE_GAMES, type ShowcaseGame } from "@/lib/games/showcase";
import { LORE_URL } from "@/lib/links";
import { createSocialMetadata, SITE_DESCRIPTION } from "@/lib/social";

const TITLE = "Deadrot: eight iPhone games, one war";

export const metadata: Metadata = {
  ...createSocialMetadata({ title: TITLE, description: SITE_DESCRIPTION, path: "/", openGraphTitle: TITLE }),
  title: { absolute: TITLE },
};

const STRIP_GAMES = SHOWCASE_GAMES.map(({ slug, title }) => ({ slug, title }));

function heroActions(game: ShowcaseGame) {
  return (
    <>
      {game.footage ? (
        <Button asChild>
          <a href="#play">Watch it played</a>
        </Button>
      ) : null}
      <Button asChild variant={game.footage ? "inverse" : "default"}>
        <Link href={`/games/${game.slug}`}>
          Game page<span className="sr-only">: {game.title}</span>
        </Link>
      </Button>
    </>
  );
}

export default function Home() {
  return (
    <ShowcaseProvider>
      <h1 className="sr-only">Deadrot</h1>
      <GameHero
        games={SHOWCASE_GAMES}
        eagerSlug={DEFAULT_GAME}
        titleTag="h2"
        actions={heroActions}
        strip={<GamePicker games={STRIP_GAMES} />}
      />
      <GamePlay games={SHOWCASE_GAMES} />
      {/* Old links to /#releases land here. */}
      <span id="releases" />
      <section id="games" className="page-gutter py-17 desk:py-24">
        <SectionHeading className="mb-10">All eight games</SectionHeading>
        <GameWall
          games={SHOWCASE_GAMES}
          link={(game, card) => (
            <ShowcaseLink slug={game.slug} className="group block">
              {card}
            </ShowcaseLink>
          )}
        />
      </section>
      <WorldBanner id="universe">
        <SectionHeading>We lost the sky. Now we burn it back.</SectionHeading>
        <p className="mt-5 text-[19px] leading-[1.6]">{universe.premise.split("\n\n")[0]}</p>
        <div className="mt-7 flex flex-wrap gap-2.5">
          <Button asChild>
            <Link href="/universe">Read the story</Link>
          </Button>
          <Button asChild variant="inverse">
            <a href={LORE_URL}>Open the lore vault</a>
          </Button>
        </div>
      </WorldBanner>
      <PageSection id="factions" title={FACTIONS_HEADING} lede={FACTIONS_TEXT}>
        <FactionCards />
      </PageSection>
    </ShowcaseProvider>
  );
}
