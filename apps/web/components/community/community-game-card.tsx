import { CARD } from "@/components/site/page-section";
import { Button } from "@/components/ui/button";
import type { CommunityGame } from "@/lib/community";
import { cn } from "@/lib/utils";

const LINK = "text-[15px] font-bold underline underline-offset-4";

/** One game: how far along it is, its browser preview and the GitHub feedback links. */
export function CommunityGameCard({ game }: { game: CommunityGame }) {
  return (
    <article data-testid="community-game" data-slug={game.slug} className={cn(CARD, "flex flex-col")}>
      <h3 className="font-display text-3xl uppercase leading-none">{game.title}</h3>
      <p className="mt-2 text-[15px] text-muted-foreground">
        <span className="font-bold text-(--page-accent)">{game.statusLine}</span> · {game.genre}
      </p>
      <p className="mb-6 mt-4 leading-relaxed">{game.blurb}</p>
      <div className="mt-auto flex flex-wrap gap-2">
        <Button asChild size="sm">
          <a href={game.bugUrl} target="_blank" rel="noreferrer" aria-label={`Report a bug in ${game.title}`}>
            Report a bug
          </a>
        </Button>
        <Button asChild size="sm" variant="inverse">
          <a href={game.ideaUrl} target="_blank" rel="noreferrer" aria-label={`Suggest an idea for ${game.title}`}>
            Suggest an idea
          </a>
        </Button>
      </div>
      <div className="mt-4 flex flex-wrap gap-x-5 gap-y-2">
        <a href={game.browserPath} className={LINK}>
          Browser preview<span className="sr-only"> of {game.title}</span>
        </a>
        <a href={game.knownIssuesUrl} target="_blank" rel="noreferrer" className={LINK}>
          Known issues<span className="sr-only"> in {game.title}</span>
        </a>
      </div>
    </article>
  );
}
