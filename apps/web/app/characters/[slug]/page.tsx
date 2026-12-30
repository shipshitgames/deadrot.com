import type { Metadata } from "next";
import Image from "next/image";
import { notFound } from "next/navigation";

import { GameLinksWall } from "@/components/games/game-links-wall";
import { DossierPlate } from "@/components/roster/dossier-plate";
import { CARD, FactList, PageHero, PageSection, Prose } from "@/components/site/page-section";
import { accentVars, characterArtUrl, characterArtVariants, characters, getCharacter } from "@/lib/content";
import { characterPortrait } from "@/lib/games/faces";
import { createEntitySocialMetadata } from "@/lib/social";
import { cn } from "@/lib/utils";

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

  const artVariants = characterArtVariants(character);

  return (
    <main style={accentVars(character.accent)}>
      <PageHero
        back={{ href: `/factions/${character.factionSlug}`, label: character.factionName }}
        eyebrow={character.role}
        title={character.name}
        lede={character.tagline}
        aside={
          <DossierPlate
            name={character.name}
            face={characterPortrait(character.slug)}
            sprite={characterArtUrl(character)}
          />
        }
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

      {artVariants.length ? (
        <PageSection
          eyebrow="Canonical Package Art"
          title="Field Variants"
          lede="One operator, re-framed for each front. Every plate resolves from the shared Deadrot asset catalog."
        >
          <div className="grid gap-5 sm:grid-cols-2 wide:grid-cols-3">
            {artVariants.map((variant) => (
              <figure key={variant.game} className={cn(CARD, "p-0 sm:p-0")}>
                <div className="relative aspect-square bg-background">
                  <Image
                    src={variant.url}
                    alt={`${character.name} — ${variant.gameTitle} field variant`}
                    fill
                    unoptimized
                    className="object-contain p-6"
                  />
                </div>
                <figcaption className="px-5 py-4">
                  <strong className="block font-display text-xl font-normal uppercase">{variant.gameTitle}</strong>
                  {variant.sourceGame !== variant.game ? (
                    <span className="text-[15px] text-muted-foreground">Reuses {variant.sourceGameTitle} plate</span>
                  ) : null}
                </figcaption>
              </figure>
            ))}
          </div>
        </PageSection>
      ) : null}

      {character.appearsIn.length ? (
        <PageSection eyebrow="Deployments" title="Appears In">
          <GameLinksWall slugs={character.appearsIn} />
        </PageSection>
      ) : null}
    </main>
  );
}
