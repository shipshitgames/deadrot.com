import type { Metadata } from "next";
import { notFound } from "next/navigation";

import { GameBrief } from "@/components/games/game-brief";
import { GameFighters } from "@/components/games/game-fighters";
import { GameHero } from "@/components/games/game-hero";
import { GamePlay } from "@/components/games/game-play";
import { GameLinks } from "@/components/games/game-strip";
import { GameWorld } from "@/components/games/game-world";
import { Button } from "@/components/ui/button";
import { shareImage } from "@/lib/games/art";
import { videoGameJsonLd } from "@/lib/games/json-ld";
import { getShowcaseGame, SHOWCASE_GAMES, type ShowcaseGame } from "@/lib/games/showcase";
import { createSocialMetadata } from "@/lib/social";

const STRIP_GAMES = SHOWCASE_GAMES.map(({ slug, title }) => ({ slug, title }));

export function generateStaticParams() {
  return SHOWCASE_GAMES.map((game) => ({ slug: game.slug }));
}

export async function generateMetadata({ params }: { params: Promise<{ slug: string }> }): Promise<Metadata> {
  const { slug } = await params;
  const game = getShowcaseGame(slug);
  if (!game) return {};
  const kind = `${game.genre.toLowerCase()} for iPhone`;
  return createSocialMetadata({
    title: `${game.title}, ${kind}`,
    description: `${game.blurb} ${game.summary}`,
    path: `/games/${game.slug}`,
    openGraphTitle: `${game.title} - Deadrot`,
    image: { url: shareImage(game.slug), width: 1200, height: 630, alt: `${game.title}: ${kind}` },
  });
}

function heroActions(game: ShowcaseGame) {
  return (
    <Button asChild>
      {game.footage ? <a href="#play">Watch it played</a> : <a href="#details">About the game</a>}
    </Button>
  );
}

export default async function GamePage({ params }: { params: Promise<{ slug: string }> }) {
  const { slug } = await params;
  const game = getShowcaseGame(slug);
  if (!game) notFound();

  return (
    <main data-theme={game.slug}>
      <script type="application/ld+json">{videoGameJsonLd(game)}</script>
      <GameHero
        games={[game]}
        eagerSlug={game.slug}
        titleTag="h1"
        actions={heroActions}
        strip={<GameLinks games={STRIP_GAMES} current={game.slug} />}
      />
      {game.footage ? <GamePlay games={[game]} /> : null}
      <GameBrief game={game} />
      {game.fighters ? <GameFighters slug={game.slug} heading="Four ways to fight" fighters={game.fighters} /> : null}
      <GameWorld slug={game.slug} />
    </main>
  );
}
