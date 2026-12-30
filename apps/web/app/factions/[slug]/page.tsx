import type { Metadata } from "next";
import { notFound } from "next/navigation";

import { FaceRow } from "@/components/faction/faction-cards";
import { ListenersCrest } from "@/components/faction/listeners-crest";
import { GameLinksWall } from "@/components/games/game-links-wall";
import { RosterGrid } from "@/components/roster/roster-grid";
import { CARD, PageHero, PageSection, Prose } from "@/components/site/page-section";
import { accentVars, charactersByFaction, factions, getFaction } from "@/lib/content";
import { characterPortrait, factionFaces } from "@/lib/games/faces";
import { createEntitySocialMetadata } from "@/lib/social";

export function generateStaticParams() {
  return factions.map((faction) => ({ slug: faction.slug }));
}

export async function generateMetadata({ params }: { params: Promise<{ slug: string }> }): Promise<Metadata> {
  const { slug } = await params;
  const faction = getFaction(slug);
  if (!faction) return {};
  return createEntitySocialMetadata({
    title: faction.name,
    description: faction.tagline,
    path: `/factions/${faction.slug}`,
    kind: "Faction",
  });
}

export default async function FactionPage({ params }: { params: Promise<{ slug: string }> }) {
  const { slug } = await params;
  const faction = getFaction(slug);
  if (!faction) notFound();

  const roster = charactersByFaction(faction.slug);
  const faces = factionFaces(faction.slug);
  const notes = [
    { title: "Playstyle", text: faction.playstyle },
    { title: "The Pact / Rivalry", text: faction.rivalry },
    { title: "The crest", text: `${faction.crestMotif.charAt(0).toUpperCase()}${faction.crestMotif.slice(1)}.` },
  ];

  return (
    <main style={accentVars(faction.accent)}>
      <PageHero
        back={{ href: "/universe#factions", label: "All factions" }}
        eyebrow={faction.doctrine}
        title={faction.name}
        lede={faction.tagline}
        aside={
          faces.length > 0 ? (
            <FaceRow faces={faces} className="h-[420px]" />
          ) : (
            <ListenersCrest className="mx-auto w-full max-w-[340px] text-(--page-accent)" />
          )
        }
      />

      <PageSection eyebrow="Dossier">
        <Prose text={faction.overview} />
      </PageSection>

      <PageSection eyebrow="The Way of War" title="Doctrine">
        <div className="grid gap-5 desk:grid-cols-3">
          {notes.map((note) => (
            <div key={note.title} className={CARD}>
              <h3 className="font-display text-2xl uppercase">{note.title}</h3>
              <p className="mt-3 leading-relaxed text-muted-foreground">{note.text}</p>
            </div>
          ))}
        </div>
      </PageSection>

      {roster.length > 0 ? (
        <PageSection eyebrow="The Faithful" title={`Heroes of ${faction.name}`}>
          <RosterGrid
            entries={roster.map((character) => ({
              slug: character.slug,
              href: `/characters/${character.slug}`,
              name: character.name,
              kicker: character.role,
              text: character.tagline,
              accent: character.accent,
              face: characterPortrait(character.slug),
            }))}
          />
        </PageSection>
      ) : null}

      {faction.gameSlugs.length > 0 ? (
        <PageSection eyebrow="The Front Lines" title="Where They Fight">
          <GameLinksWall slugs={faction.gameSlugs} />
        </PageSection>
      ) : null}
    </main>
  );
}
