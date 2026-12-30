import { Bug, GitBranch, Lightbulb, ListChecks, MessageSquarePlus, Rocket } from "lucide-react";
import Link from "next/link";

import { CommunityBuildCard } from "@/components/community/community-build-card";
import { CARD, PageHero, PageSection } from "@/components/site/page-section";
import { Button } from "@/components/ui/button";
import {
  CONTRIBUTOR_PRINCIPLES,
  communityBuilds,
  RELEASE_NOTES_URL,
  SITE_FEEDBACK_URL,
  SITE_KNOWN_ISSUES_URL,
} from "@/lib/community";
import { builds, hero, metadata as pageMetadata, principles } from "./content";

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

      <PageSection id="builds" eyebrow={builds.eyebrow} title={builds.title} lede={builds.lede}>
        <div className="grid gap-5 sm:grid-cols-2 wide:grid-cols-3">
          {communityBuilds.map((build) => (
            <CommunityBuildCard key={build.slug} build={build} />
          ))}
        </div>
      </PageSection>

      <PageSection
        eyebrow={principles.eyebrow}
        title={principles.title}
        lede="A short, honest contract for working in the open. No NDAs, no roadmaps set in stone — just builds you can shape while they are still soft."
      >
        <ol className="grid gap-4 desk:grid-cols-4">
          {CONTRIBUTOR_PRINCIPLES.map((principle, index) => (
            <li key={principle} className={CARD}>
              <span className="font-display text-3xl text-(--page-accent)">{index + 1}</span>
              <p className="mt-2 leading-relaxed">{principle}</p>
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
            Found something broken in a specific game? Use that build's{" "}
            <strong className="text-foreground">Report a bug</strong> button above — it tags the right build so we can
            triage fast.
          </span>
        </p>
      </PageSection>
    </main>
  );
}
