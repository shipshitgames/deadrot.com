import type { Metadata } from "next";
import Link from "next/link";

import { CARD_LINK, PageHero, PageSection } from "@/components/site/page-section";
import { buildNotes } from "@/lib/build-notes";
import { createSocialMetadata } from "@/lib/social";

export const metadata: Metadata = createSocialMetadata({
  title: "Build Notes",
  description:
    "Recent Deadrot build notes with highlights, game updates, validation evidence, and shippability checks.",
  path: "/builds",
  openGraphTitle: "Deadrot Build Notes",
});

export default function BuildsPage() {
  return (
    <main>
      <PageHero
        eyebrow="News / Builds"
        title="Build Notes"
        lede="Player-facing updates for preview builds: what changed, what it affects, and which validation commands ran."
      />
      <PageSection>
        <div className="grid gap-5">
          {buildNotes.map((note) => (
            <Link key={note.slug} href={`/builds/${note.slug}`} data-testid="build-note" className={CARD_LINK}>
              <p className="font-bold text-(--page-accent)">
                {note.date} · {note.validation.length} checks
              </p>
              <h2 className="mt-2 font-display text-3xl uppercase leading-tight">{note.title}</h2>
              <p className="mt-4 max-w-[80ch] leading-relaxed text-muted-foreground">{note.summary}</p>
              <ul className="mt-5 grid gap-3 desk:grid-cols-2">
                {note.highlights.slice(0, 4).map((highlight) => (
                  <li key={highlight} className="border-l-2 border-(--page-accent) pl-3 leading-relaxed">
                    {highlight}
                  </li>
                ))}
              </ul>
            </Link>
          ))}
        </div>
      </PageSection>
    </main>
  );
}
