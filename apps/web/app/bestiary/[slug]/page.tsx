import type { Metadata } from "next";
import { notFound } from "next/navigation";

import { GameLinksWall } from "@/components/games/game-links-wall";
import { DossierPlate } from "@/components/roster/dossier-plate";
import { FactList, PageHero, PageSection, Prose } from "@/components/site/page-section";
import { accentVars, bestiary, getCreature } from "@/lib/content";
import { creaturePortrait } from "@/lib/games/faces";
import { createEntitySocialMetadata } from "@/lib/social";

export function generateStaticParams() {
  return bestiary.map((b) => ({ slug: b.slug }));
}

export async function generateMetadata({ params }: { params: Promise<{ slug: string }> }): Promise<Metadata> {
  const { slug } = await params;
  const creature = getCreature(slug);
  if (!creature) return {};
  return createEntitySocialMetadata({
    title: creature.name,
    description: creature.tagline,
    path: `/bestiary/${creature.slug}`,
    kind: "Bestiary",
  });
}

export default async function Page({ params }: { params: Promise<{ slug: string }> }) {
  const { slug } = await params;
  const creature = getCreature(slug);
  if (!creature) notFound();
  const face = creaturePortrait(creature.slug);

  return (
    <main style={accentVars(creature.accent)}>
      <PageHero
        back={{ href: "/universe#bestiary", label: "Bestiary" }}
        eyebrow={`Scourge · ${creature.tier}`}
        title={creature.name}
        lede={creature.tagline}
        aside={face ? <DossierPlate name={creature.name} face={face} /> : undefined}
      />

      <PageSection eyebrow="Threat Dossier">
        <Prose text={creature.overview} />
      </PageSection>

      <PageSection>
        <div className="grid gap-12 desk:grid-cols-2">
          <FactList title="Threat Read" items={creature.gameplayRead} />
          <FactList title="Recognize It" items={creature.visualMotifs} />
        </div>
      </PageSection>

      {creature.appearsIn.length > 0 ? (
        <PageSection eyebrow="Containment Failed" title="Encountered In">
          <GameLinksWall slugs={creature.appearsIn} />
        </PageSection>
      ) : null}
    </main>
  );
}
