import type { Metadata } from "next";
import { notFound } from "next/navigation";

import { CARD, PageHero, PageSection } from "@/components/site/page-section";
import { buildNotes, getBuildNote } from "@/lib/build-notes";
import { createSocialMetadata } from "@/lib/social";

export function generateStaticParams() {
  return buildNotes.map((note) => ({ slug: note.slug }));
}

export async function generateMetadata({ params }: { params: Promise<{ slug: string }> }): Promise<Metadata> {
  const { slug } = await params;
  const note = getBuildNote(slug);
  if (!note) return {};
  return createSocialMetadata({
    title: `${note.title} Build Notes`,
    description: note.summary,
    path: `/builds/${note.slug}`,
    openGraphTitle: `${note.title} - Deadrot Build Notes`,
  });
}

export default async function BuildNotePage({ params }: { params: Promise<{ slug: string }> }) {
  const { slug } = await params;
  const note = getBuildNote(slug);
  if (!note) notFound();

  return (
    <main>
      <PageHero
        back={{ href: "/builds", label: "Build notes" }}
        eyebrow={note.date}
        title={note.title}
        lede={note.summary}
      />

      <BuildSection title="Highlights" items={note.highlights} />
      <BuildSection title="Game Updates" items={note.gameUpdates} />
      <BuildSection title="Warline / Meta" items={note.warlineAndMeta} />
      <BuildSection title="Assets / Audio" items={note.assetsAndAudio} />
      <BuildSection title="Mobile / Accessibility" items={note.mobileAndAccessibility} />

      <PageSection eyebrow="Validation" title="Evidence">
        <div className="grid gap-4">
          {note.validation.map((item) => (
            <div key={item.command} className={CARD}>
              <code className="block break-words font-mono text-[15px] text-(--page-accent)">{item.command}</code>
              <p className="mt-3 leading-relaxed text-muted-foreground">{item.result}</p>
            </div>
          ))}
        </div>
      </PageSection>
    </main>
  );
}

function BuildSection({ title, items }: { title: string; items: string[] }) {
  return (
    <PageSection eyebrow={title}>
      <ul className="grid gap-4 desk:grid-cols-2">
        {items.map((item) => (
          <li key={item} className={`${CARD} leading-relaxed`}>
            {item}
          </li>
        ))}
      </ul>
    </PageSection>
  );
}
