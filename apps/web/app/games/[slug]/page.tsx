import type { Metadata } from "next";
import Image from "next/image";
import Link from "next/link";
import { notFound } from "next/navigation";
import { StatusBadge } from "@/components/game/game-card";
import { EntityCard } from "@/components/roster/entity-card";
import { Backdrop } from "@/components/site/atmosphere";
import { Eyebrow } from "@/components/site/eyebrow";
import { Badge } from "@/components/ui/badge";
import { Button } from "@/components/ui/button";
import {
  accentVars,
  characterArtUrl,
  gameCharacters,
  gameCoverUrl,
  gameCreatures,
  games,
  getFaction,
  getGame,
} from "@/lib/content";
import { createSocialMetadata, SITE_URL } from "@/lib/social";

export function generateStaticParams() {
  return games.map((g) => ({ slug: g.slug }));
}

export async function generateMetadata({ params }: { params: Promise<{ slug: string }> }): Promise<Metadata> {
  const { slug } = await params;
  const game = getGame(slug);
  if (!game) return {};
  const socialImagePath = `/assets/games/${game.slug}/ui/social/og.jpg`;
  const image = {
    url: `${SITE_URL}${socialImagePath}`,
    width: 1200,
    height: 630,
    alt: `${game.title} - DEADROT`,
  };

  return createSocialMetadata({
    title: game.title,
    description: game.tagline,
    path: `/games/${game.slug}`,
    openGraphTitle: `${game.title} - DEADROT`,
    image,
  });
}

export default async function Page({ params }: { params: Promise<{ slug: string }> }) {
  const { slug } = await params;
  const game = getGame(slug);
  if (!game) notFound();

  const faction = game.factionSlug ? getFaction(game.factionSlug) : undefined;

  const roster = gameCharacters(game);
  const foes = gameCreatures(game);
  const gameImage = gameCoverUrl(game.slug);

  return (
    <main style={accentVars(game.accent)}>
      {/* ── HERO ─────────────────────────────────────────────────────────── */}
      <section className="relative flex min-h-[560px] items-center overflow-hidden px-6 pt-32 pb-16">
        <Backdrop />
        {/* Pixel game cover, shared with the game cards. */}
        <Image
          src={gameImage}
          alt=""
          aria-hidden
          fill
          priority
          sizes="100vw"
          className="pointer-events-none absolute inset-0 h-full w-full object-cover opacity-65 saturate-125"
          style={{ imageRendering: "pixelated" }}
        />
        <div className="absolute inset-0 bg-gradient-to-r from-void via-void/75 to-void/25" />
        <div className="absolute inset-0 bg-gradient-to-t from-void via-transparent to-void/60" />
        <div className="vignette absolute inset-0" />

        <div className="relative z-10 mx-auto max-w-7xl">
          <Link
            href="/"
            className="text-xs font-bold uppercase tracking-[0.2em] text-ash transition-colors hover:text-bone"
          >
            ← Home
          </Link>

          <div className="mt-6 max-w-3xl">
            <Eyebrow>{game.genre}</Eyebrow>
            <h1 className="text-glow mt-4 font-display text-5xl font-bold uppercase leading-[0.85] tracking-tight text-bone sm:text-7xl">
              {game.title}
            </h1>
            <p className="mt-6 max-w-2xl text-lg leading-relaxed text-ash">{game.tagline}</p>

            <div className="mt-6 flex flex-wrap items-center gap-4">
              <StatusBadge status={game.status} />
              {faction ? (
                <Link
                  href={`/factions/${faction.slug}`}
                  className="text-sm uppercase tracking-widest text-[var(--page-accent)] transition-colors hover:text-bone"
                >
                  Faction: {game.factionName}
                </Link>
              ) : (
                <span className="text-sm uppercase tracking-widest text-ash">{game.factionName}</span>
              )}
            </div>

            <div className="mt-8 flex flex-wrap items-center gap-3">
              {game.demo ? (
                <Button asChild size="xl" className="font-display uppercase tracking-widest shadow-ember">
                  <a href={game.demo} target="_blank" rel="noreferrer">
                    Play web preview
                  </a>
                </Button>
              ) : (
                <Badge variant="outline" className="border-gunmetal bg-iron font-display tracking-widest text-ash">
                  Concept
                </Badge>
              )}
              {game.repo ? (
                <Button
                  asChild
                  size="xl"
                  variant="outline"
                  className="border-gunmetal font-display uppercase tracking-widest text-bone hover:border-[var(--page-accent)] hover:text-[var(--page-accent)]"
                >
                  <a href={game.repo} target="_blank" rel="noreferrer">
                    Source
                  </a>
                </Button>
              ) : null}
            </div>
            {game.demo ? (
              <p className="mt-4 max-w-2xl text-sm text-ash">
                Free browser preview, kept online as is. New work goes into the mobile game.
              </p>
            ) : null}
          </div>
        </div>
      </section>

      {/* ── OVERVIEW ─────────────────────────────────────────────────────── */}
      <section className="relative border-t border-gunmetal/40 px-6 py-20 sm:py-24">
        <div className="mx-auto max-w-7xl">
          <div className="mb-12 max-w-3xl rounded-md border border-[var(--page-accent)]/30 bg-coal p-6">
            <Eyebrow>Warline operation</Eyebrow>
            <p
              data-testid="warline-operation"
              data-slug={game.slug}
              className="mt-3 font-display text-2xl font-bold uppercase tracking-tight text-bone"
            >
              {game.warlineRole.operation}
            </p>
            <p className="mt-2 leading-relaxed text-ash">{game.warlineRole.line}</p>
          </div>

          <Eyebrow>The Mission</Eyebrow>
          <h2 className="mt-3 font-display text-4xl font-bold uppercase tracking-tight text-bone sm:text-5xl">
            Overview
          </h2>
          <div className="mt-6 max-w-3xl space-y-4">
            {game.overview.split("\n\n").map((p) => (
              <p key={p} className="leading-relaxed text-ash">
                {p}
              </p>
            ))}
          </div>
        </div>
      </section>

      {/* ── FEATURES ─────────────────────────────────────────────────────── */}
      {game.features.length ? (
        <section className="relative border-t border-gunmetal/40 px-6 py-20 sm:py-24">
          <div className="mx-auto max-w-7xl">
            <Eyebrow>What Makes It Hurt</Eyebrow>
            <h2 className="mt-3 font-display text-4xl font-bold uppercase tracking-tight text-bone sm:text-5xl">
              Features
            </h2>
            <div className="mt-12 grid grid-cols-1 gap-4 sm:grid-cols-3">
              {game.features.map((f) => (
                <div key={f.title} className="rounded-md border border-gunmetal bg-coal p-6">
                  <h3 className="font-display text-lg font-bold uppercase tracking-tight text-[var(--page-accent)]">
                    {f.title}
                  </h3>
                  <p className="mt-2 text-sm leading-relaxed text-ash">{f.desc}</p>
                </div>
              ))}
            </div>
          </div>
        </section>
      ) : null}

      {/* ── PLAYABLE HEROES ──────────────────────────────────────────────── */}
      {roster.length ? (
        <section className="relative border-t border-gunmetal/40 px-6 py-20 sm:py-24">
          <div className="mx-auto max-w-7xl">
            <Eyebrow>The Pact</Eyebrow>
            <h2 className="mt-3 font-display text-4xl font-bold uppercase tracking-tight text-bone sm:text-5xl">
              Playable Heroes
            </h2>
            <div className="mt-12 grid grid-cols-2 gap-4 sm:grid-cols-3 lg:grid-cols-4">
              {roster.map((c) => (
                <EntityCard
                  key={c.slug}
                  href={`/characters/${c.slug}`}
                  name={c.name}
                  kicker={c.role}
                  tag={c.factionName}
                  accent={c.accent}
                  imageUrl={characterArtUrl(c, game.slug)}
                />
              ))}
            </div>
          </div>
        </section>
      ) : null}

      {/* ── THE SCOURGE ──────────────────────────────────────────────────── */}
      {foes.length ? (
        <section className="relative border-t border-gunmetal/40 px-6 py-20 sm:py-24">
          <div className="mx-auto max-w-7xl">
            <Eyebrow>The Scourge</Eyebrow>
            <h2 className="mt-3 font-display text-4xl font-bold uppercase tracking-tight text-bone sm:text-5xl">
              What You&apos;re Killing
            </h2>
            <div className="mt-12 grid grid-cols-2 gap-4 sm:grid-cols-3 lg:grid-cols-4">
              {foes.map((b) => (
                <EntityCard
                  key={b.slug}
                  href={`/bestiary/${b.slug}`}
                  name={b.name}
                  kicker={b.tier}
                  tag="The Scourge"
                  accent={b.accent}
                  spriteBase={b.spriteBase}
                />
              ))}
            </div>
          </div>
        </section>
      ) : null}
    </main>
  );
}
