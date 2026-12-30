import type { ReactNode } from "react";
import { GameTitle } from "@/components/games/game-title";
import { HeroPicture } from "@/components/games/hero-picture";
import { type ShowcaseGame, STATUS_LINES } from "@/lib/games/showcase";

/**
 * The full-height hero: art, drawn title, pitch, status and actions, with the
 * game strip along the bottom. The homepage passes all eight games and the page
 * theme shows one; a game page passes its own game.
 */
export function GameHero({
  games,
  eagerSlug,
  titleTag: TitleTag,
  actions,
  strip,
  children,
}: {
  games: ShowcaseGame[];
  /** The game whose art is on screen first. The others load when shown. */
  eagerSlug: string;
  titleTag: "h1" | "h2";
  actions: (game: ShowcaseGame) => ReactNode;
  strip: ReactNode;
  children?: ReactNode;
}) {
  return (
    <section
      data-hero
      className="theme-fade relative h-[820px] overflow-hidden bg-background text-foreground desk:h-screen desk:max-h-[1000px] desk:min-h-[760px]"
    >
      {children}
      {games.map((game) => (
        <div key={game.slug} data-for={game.slug} className="hero-slide absolute inset-0">
          <HeroPicture
            slug={game.slug}
            eager={game.slug === eagerSlug}
            className="h-[62%] w-full object-cover object-[50%_0] desk:h-full desk:object-[72%_20%]"
          />
        </div>
      ))}
      <div aria-hidden className="hero-shade pointer-events-none absolute inset-0" />
      <div className="page-gutter absolute inset-x-0 bottom-[150px] z-10 desk:bottom-[216px]">
        {games.map((game) => (
          <div key={game.slug} data-for={game.slug} className="max-w-[560px]">
            <TitleTag>
              <GameTitle
                game={game}
                eager={game.slug === eagerSlug}
                sizes="(min-width: 821px) 560px, 300px"
                className="mb-3.5 h-auto max-h-[150px] w-full object-contain object-[0_100%] desk:mb-5.5 desk:max-h-[330px]"
              />
            </TitleTag>
            <p className="mb-1.5 max-w-[34ch] text-xl leading-[1.55]">{game.blurb}</p>
            <p className="mb-4 text-base text-muted-foreground desk:mb-5.5">
              {game.genre}. {STATUS_LINES[game.status]}.
            </p>
            <div className="flex flex-wrap gap-2.5">{actions(game)}</div>
          </div>
        ))}
      </div>
      {strip}
    </section>
  );
}
