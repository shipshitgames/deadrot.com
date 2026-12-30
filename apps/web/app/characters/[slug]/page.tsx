import type { Metadata } from "next";
import { notFound } from "next/navigation";

import { GameLinksWall } from "@/components/games/game-links-wall";
import { DossierPlate } from "@/components/roster/dossier-plate";
import { FactList, PageHero, PageSection, Prose } from "@/components/site/page-section";
import { accentVars, characters, getCharacter } from "@/lib/content";
import { characterPortrait } from "@/lib/games/faces";
import { createEntitySocialMetadata } from "@/lib/social";

export function generateStaticParams() {
  return characters.map((c) => ({ slug: c.slug }));
}

export async function generateMetadata({ params }: { params: Promise<{ slug: string }> }): Promise<Metadata> {
  const { slug } = await params;
  const character = getCharacter(slug);
  if (!character) return {};
  return createEntitySocialMetadata({
    title: character.name,
    description: character.tagline,
    path: `/characters/${character.slug}`,
    kind: "Dossier",
  });
}

export default async function CharacterPage({ params }: { params: Promise<{ slug: string }> }) {
  const { slug } = await params;
  const character = getCharacter(slug);
  if (!character) notFound();

  const face = characterPortrait(character.slug);

  return (
    <main style={accentVars(character.accent)}>
      <PageHero
        back={{ href: `/factions/${character.factionSlug}`, label: character.factionName }}
        eyebrow={character.role}
        title={character.name}
        lede={character.tagline}
        aside={face ? <DossierPlate name={character.name} face={face} /> : undefined}
      />
      <PageSection eyebrow="Dossier">
        <Prose text={character.overview} />
      </PageSection>
      <PageSection>
        <div className="grid gap-12 desk:grid-cols-2">
          <FactList title="Gameplay Read" items={character.gameplayRead} />
          <FactList title="Visual Design" items={character.visualMotifs} />
        </div>
      </PageSection>
      {character.appearsIn.length ? (
        <PageSection eyebrow="Deployments" title="Appears In">
          <GameLinksWall slugs={character.appearsIn} />
        </PageSection>
      ) : null}
    </main>
  );
}
