import type { Metadata } from "next";
import Link from "next/link";

import { FACTIONS_HEADING, FACTIONS_TEXT, FactionCards } from "@/components/faction/faction-cards";
import { RosterGrid } from "@/components/roster/roster-grid";
import { Eyebrow } from "@/components/site/eyebrow";
import { CARD, PageSection, Prose } from "@/components/site/page-section";
import { SectionHeading } from "@/components/site/section-heading";
import { StoriesApp } from "@/components/site/stories-app";
import { WorldBanner } from "@/components/site/world-banner";
import { accentVars, bestiary, characters, universe } from "@/lib/content";
import { characterPortrait, creaturePortrait } from "@/lib/games/faces";
import { createSocialMetadata } from "@/lib/social";

export const metadata: Metadata = createSocialMetadata({
  title: "Lore",
  description: "One blood-soaked canon — the Scourge, the Pact, the Choir, and the war for the lanes.",
  path: "/lore",
  openGraphTitle: "Deadrot Lore",
});

const CONTENTS = [
  { label: "The war", href: "#timeline" },
  { label: "Factions", href: "#factions" },
  { label: "Heroes", href: "#heroes" },
  { label: "The Scourge", href: "#bestiary" },
  { label: "iPhone app", href: "#stories" },
  { label: "Codex", href: "/codex" },
] as const;

const [premiseLead, ...premiseRest] = universe.premise.split("\n\n");

export default function LorePage() {
  return (
    <main>
      <WorldBanner top>
        <Eyebrow>Lore</Eyebrow>
        <SectionHeading as="h1" className="mt-3">
          The story of Deadrot
        </SectionHeading>
        <Prose text={premiseLead} className="mt-6" />
        <nav aria-label="On this page" className="mt-8 flex flex-wrap gap-x-6 gap-y-3 text-lg font-bold">
          {CONTENTS.map(({ label, href }) => (
            <Link key={href} href={href} className="underline underline-offset-6">
              {label}
            </Link>
          ))}
        </nav>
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
        <RosterGrid
          entries={characters.map((character) => ({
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

      <PageSection
        id="bestiary"
        style={accentVars("toxic")}
        eyebrow="The Through-Line Enemy"
        title="The Scourge"
        lede="No shape of its own — it wears whatever it infects. Blind it, isolate it, win the night. You can never truly kill it."
      >
        <RosterGrid
          entries={bestiary.map((creature) => ({
            slug: creature.slug,
            href: `/bestiary/${creature.slug}`,
            name: creature.name,
            kicker: creature.tier,
            text: creature.tagline,
            accent: creature.accent,
            face: creaturePortrait(creature.slug),
          }))}
        />
      </PageSection>

      <StoriesApp />
    </main>
  );
}
