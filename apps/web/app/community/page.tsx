import { Bug, GitBranch, Lightbulb, ListChecks, MessageSquarePlus, Rocket } from "lucide-react";
import Link from "next/link";

import { CommunityGameCard } from "@/components/community/community-game-card";
import { CARD, PageHero, PageSection } from "@/components/site/page-section";
import { Button } from "@/components/ui/button";
import {
  communityGames,
  FEEDBACK_FACTS,
  RELEASE_NOTES_URL,
  SITE_FEEDBACK_URL,
  SITE_KNOWN_ISSUES_URL,
} from "@/lib/community";
import { facts, games, hero, metadata as pageMetadata } from "./content";

export const metadata = pageMetadata;

export default function CommunityPage() {
  return (
    <main>
      <PageHero eyebrow={hero.eyebrow} title={hero.title} lede={hero.lede}>
        <div className="mt-8 flex flex-wrap gap-2.5">
          <Button asChild>
            <a href={SITE_FEEDBACK_URL} target="_blank" rel="noreferrer">
              <MessageSquarePlus aria-hidden />
              Send Site Feedback
            </a>
          </Button>
          <Button asChild variant="inverse">
            <Link href={RELEASE_NOTES_URL}>
              <Rocket aria-hidden />
              Build Notes
            </Link>
          </Button>
          <Button asChild variant="inverse">
            <a href={SITE_KNOWN_ISSUES_URL} target="_blank" rel="noreferrer">
              <ListChecks aria-hidden />
              Open Reports
            </a>
          </Button>
        </div>
      </PageHero>

      <PageSection id="games" eyebrow={games.eyebrow} title={games.title} lede={games.lede}>
        <div className="grid gap-5 sm:grid-cols-2 wide:grid-cols-3">
          {communityGames.map((game) => (
            <CommunityGameCard key={game.slug} game={game} />
          ))}
        </div>
      </PageSection>

      <PageSection eyebrow={facts.eyebrow} title={facts.title}>
        <ol className="grid gap-4 desk:grid-cols-4">
          {FEEDBACK_FACTS.map((fact, index) => (
            <li key={fact} className={CARD}>
              <span className="font-display text-3xl text-(--page-accent)">{index + 1}</span>
              <p className="mt-2 leading-relaxed">{fact}</p>
            </li>
          ))}
        </ol>
        <div className="mt-8 flex flex-wrap gap-2.5">
          <Button asChild>
            <a href={SITE_FEEDBACK_URL} target="_blank" rel="noreferrer">
              <Lightbulb aria-hidden />
              Pitch an Idea
            </a>
          </Button>
          <Button asChild variant="inverse">
            <a href="https://github.com/shipshitgames/deadrot.com" target="_blank" rel="noreferrer">
              <GitBranch aria-hidden />
              Browse the Repo
            </a>
          </Button>
        </div>
        <p className="mt-10 flex max-w-[70ch] gap-3 leading-relaxed text-muted-foreground">
          <Bug aria-hidden className="mt-1 size-5 shrink-0" />
          <span>
            Found something broken in one game? Use its <strong className="text-foreground">Report a bug</strong> button
            above, so we know which game you mean.
          </span>
        </p>
      </PageSection>
    </main>
  );
}
