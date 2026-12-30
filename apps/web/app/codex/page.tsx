import type { Metadata } from "next";
import Image from "next/image";
import Link from "next/link";

import { CARD, CARD_LINK, PageHero, PageSection } from "@/components/site/page-section";
import { type PublicCodexEntry, publicCodexSections } from "@/lib/codex";
import { accentVars } from "@/lib/content";
import { sizedArt } from "@/lib/games/art";
import { createSocialMetadata } from "@/lib/social";
import { cn } from "@/lib/utils";

export const metadata: Metadata = createSocialMetadata({
  title: "Deadrot Codex",
  description: "The public Deadrot Codex: games, factions, characters, bestiary, locations, and timeline.",
  path: "/codex",
  openGraphTitle: "Deadrot Codex",
});

const totalEntries = publicCodexSections.reduce((total, section) => total + section.entries.length, 0);

export default function CodexPage() {
  return (
    <main>
      <PageHero
        eyebrow={`Public Canon · ${totalEntries} entries`}
        title="Deadrot Codex"
        lede="Everyone still holding a lane, everything trying to take it, and the ground they are fighting over."
      >
        <div className="mt-8 flex flex-wrap gap-x-6 gap-y-3 text-lg font-bold">
          {publicCodexSections.map((section) => (
            <Link key={section.id} href={`#${section.id}`} className="underline underline-offset-6">
              {section.label}
            </Link>
          ))}
        </div>
      </PageHero>

      {publicCodexSections.map((section) => (
        <PageSection
          key={section.id}
          id={section.id}
          eyebrow={`${section.label} · ${section.entries.length} entries`}
          title={section.title}
          lede={section.summary}
        >
          <div className="grid gap-4 sm:grid-cols-2 wide:grid-cols-3">
            {section.entries.map((entry) => (
              <CodexCard key={`${entry.kind}:${entry.slug}`} entry={entry} />
            ))}
          </div>
        </PageSection>
      ))}
    </main>
  );
}

function CodexCard({ entry }: { entry: PublicCodexEntry }) {
  const content = (
    <>
      <div className="flex min-w-0 items-start gap-4">
        {entry.imageUrl ? (
          <Image
            src={sizedArt(entry.imageUrl, 128)}
            alt=""
            width={64}
            height={64}
            unoptimized
            className="size-16 shrink-0 bg-background object-cover object-[50%_12%]"
          />
        ) : null}
        <div className="min-w-0">
          <h3 className="font-display text-2xl uppercase leading-tight">{entry.title}</h3>
          <p className="mt-1 text-[15px] font-bold text-(--page-accent)">{entry.kicker}</p>
        </div>
      </div>
      <p className="mt-4 line-clamp-3 leading-relaxed text-muted-foreground">{entry.summary}</p>
    </>
  );
  const shared = {
    id: entry.anchor,
    "data-testid": "codex-entry",
    "data-kind": entry.kind,
    "data-slug": entry.slug,
    style: accentVars(entry.accent),
  };

  // Locations and events live on this page; the rest have pages of their own.
  if (entry.href.startsWith("/codex#")) {
    return (
      <article {...shared} className={cn(CARD, "scroll-mt-6")}>
        {content}
      </article>
    );
  }
  return (
    <Link {...shared} href={entry.href} className={cn(CARD_LINK, "scroll-mt-6")}>
      {content}
    </Link>
  );
}
