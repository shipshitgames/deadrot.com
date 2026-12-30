import type { Metadata } from "next";

import { FACTIONS_HEADING, FACTIONS_TEXT, FactionCards } from "@/components/faction/faction-cards";
import { EntityCard } from "@/components/roster/entity-card";
import { Eyebrow } from "@/components/site/eyebrow";
import { CARD, PageSection, Prose } from "@/components/site/page-section";
import { SectionHeading } from "@/components/site/section-heading";
import { WorldBanner } from "@/components/site/world-banner";
import { accentVars, bestiary, characterArtUrl, characters, spriteUrl, universe } from "@/lib/content";
import { characterPortrait } from "@/lib/games/faces";
import { createSocialMetadata } from "@/lib/social";

export const metadata: Metadata = createSocialMetadata({
  title: "The Universe",
  description: "One blood-soaked canon — the Scourge, the Pact, the Choir, and the war for the lanes.",
  path: "/universe",
  openGraphTitle: "The DEADROT Universe",
});

const [premiseLead, ...premiseRest] = universe.premise.split("\n\n");
const ROSTER = "grid grid-cols-2 gap-4 desk:grid-cols-4 desk:gap-5";

export default function UniversePage() {
  return (
    <main>
      <WorldBanner top>
        <Eyebrow>The Canon</Eyebrow>
        <SectionHeading as="h1" className="mt-3">
          The Scourge Universe
        </SectionHeading>
        <Prose text={premiseLead} className="mt-6" />
      </WorldBanner>

      <PageSection>
        <Prose text={premiseRest.join("\n\n")} />
      </PageSection>

      <PageSection id="pillars" eyebrow="The Foundations" title="The Pillars">
        <div className="grid gap-5 desk:grid-cols-2">
          {universe.pillars.map((pillar) => (
            <div key={pillar.title} className={CARD}>
              <h3 className="font-display text-2xl uppercase">{pillar.title}</h3>
              <p className="mt-3 leading-relaxed text-muted-foreground">{pillar.desc}</p>
            </div>
          ))}
        </div>
      </PageSection>

      <PageSection id="timeline" eyebrow="The Chronicle" title="The War, In Order">
        <ol className="max-w-3xl space-y-9 border-l-2 border-(--page-accent) pl-7">
          {universe.eras.map((era) => (
            <li key={era.name}>
              <h3 className="font-display text-2xl uppercase">{era.name}</h3>
              <p className="mt-2 leading-relaxed text-muted-foreground">{era.blurb}</p>
            </li>
          ))}
        </ol>
      </PageSection>

      <PageSection id="factions" eyebrow="The Factions" title={FACTIONS_HEADING} lede={FACTIONS_TEXT}>
        <FactionCards />
      </PageSection>

      <PageSection
        id="heroes"
        eyebrow="The Pact"
        title="The Heroes"
        lede="The ones who hold the lanes, and what it costs them."
      >
        <ul className={ROSTER}>
          {characters.map((character) => (
            <li key={character.slug}>
              <EntityCard
                href={`/characters/${character.slug}`}
                name={character.name}
                kicker={character.role}
                accent={character.accent}
                face={characterPortrait(character.slug)}
                sprite={characterArtUrl(character)}
              />
            </li>
          ))}
        </ul>
      </PageSection>

      <PageSection
        id="bestiary"
        style={accentVars("toxic")}
        eyebrow="The Through-Line Enemy"
        title="The Scourge"
        lede="No shape of its own — it wears whatever it infects. Blind it, isolate it, win the night. You can never truly kill it."
      >
        <ul className={ROSTER}>
          {bestiary.map((creature) => (
            <li key={creature.slug}>
              <EntityCard
                href={`/bestiary/${creature.slug}`}
                name={creature.name}
                kicker={creature.tier}
                accent={creature.accent}
                sprite={spriteUrl(creature.spriteBase)}
              />
            </li>
          ))}
        </ul>
      </PageSection>
    </main>
  );
}
