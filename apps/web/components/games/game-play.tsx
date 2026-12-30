import { GameFootage } from "@/components/games/game-footage";
import { SectionHeading } from "@/components/site/section-heading";
import { Button } from "@/components/ui/button";
import { footageMedia } from "@/lib/games/art";
import type { ShowcaseGame } from "@/lib/games/showcase";
import { NEWSLETTER_URL, WATCH_URL } from "@/lib/links";
import { cn } from "@/lib/utils";

/** The coloured gameplay band. Games without a clip show the words alone. */
export function GamePlay({ games }: { games: ShowcaseGame[] }) {
  return (
    <section id="play" className="scope-panel theme-fade page-gutter bg-background py-17 text-foreground desk:py-24">
      {games.map((game) => {
        const { footage } = game;
        return (
          <div key={game.slug} data-for={game.slug}>
            <div className={cn(footage && "desk:grid desk:grid-cols-[1.7fr_1fr] desk:items-center desk:gap-14")}>
              {footage ? (
                <GameFootage
                  title={game.title}
                  {...footageMedia(game.slug)}
                  {...footage}
                  className="border-6 border-(--page)"
                />
              ) : null}
              <div className={cn(footage && "mt-6.5 desk:mt-0")}>
                <SectionHeading>{game.playHeading}</SectionHeading>
                <p className="mb-6 mt-4 max-w-[44ch] text-[19px] leading-[1.55]">{game.playBody}</p>
                <Button asChild>
                  {footage ? <a href={WATCH_URL}>More videos</a> : <a href={NEWSLETTER_URL}>Follow this game</a>}
                </Button>
              </div>
            </div>
          </div>
        );
      })}
    </section>
  );
}
