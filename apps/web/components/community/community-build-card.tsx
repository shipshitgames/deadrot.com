import { CARD } from "@/components/site/page-section";
import { Button } from "@/components/ui/button";
import type { CommunityBuild } from "@/lib/community";
import { cn } from "@/lib/utils";

// One open-preview build: phase, what feedback is most useful right now, and the
// three GitHub deep links (report a bug, suggest an idea, browse open reports).
export function CommunityBuildCard({ build }: { build: CommunityBuild }) {
  return (
    <article data-testid="community-build" data-slug={build.slug} className={cn(CARD, "flex flex-col")}>
      <h3 className="font-display text-3xl uppercase leading-none">{build.title}</h3>
      <p className="mt-2 text-[15px] text-muted-foreground">
        <span data-testid="community-phase" className="font-bold text-(--page-accent)">
          {build.phase.label}
        </span>{" "}
        · {build.genre}
      </p>
      <p className="mb-6 mt-4 leading-relaxed">
        <strong>Focus:</strong> {build.focus}
      </p>
      <div className="mt-auto flex flex-wrap gap-2">
        <Button asChild size="sm">
          <a href={build.bugUrl} target="_blank" rel="noreferrer" aria-label={`Report a bug in ${build.title}`}>
            Report a bug
          </a>
        </Button>
        <Button asChild size="sm" variant="inverse">
          <a href={build.ideaUrl} target="_blank" rel="noreferrer" aria-label={`Suggest an idea for ${build.title}`}>
            Suggest an idea
          </a>
        </Button>
      </div>
      <a
        href={build.knownIssuesUrl}
        target="_blank"
        rel="noreferrer"
        className="mt-4 self-start text-[15px] font-bold underline underline-offset-4"
      >
        Known issues<span className="sr-only"> in {build.title}</span>
      </a>
    </article>
  );
}
