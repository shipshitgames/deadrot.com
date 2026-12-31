import { BookOpen, Boxes, ExternalLink, Gamepad2, GitBranch, ScrollText, Terminal } from "lucide-react";
import type { Metadata } from "next";
import Link from "next/link";
import { Eyebrow } from "@/components/site/eyebrow";
import { Badge } from "@/components/ui/badge";
import { Button } from "@/components/ui/button";
import {
  accentVars,
  bestiary,
  characters,
  factions,
  getCharacter,
  getCreature,
  getGame,
  universe,
} from "@/lib/content";
import { SHOWCASE_GAMES, STATUS_LINES } from "@/lib/games/showcase";
import { createSocialMetadata } from "@/lib/social";
import {
  appSurfaces,
  canonRoles,
  commands,
  contents,
  hostFamilies,
  nextDocs,
  packages,
  principles,
  scourgeFacts,
} from "./content";

export const metadata: Metadata = createSocialMetadata({
  title: "Docs",
  description:
    "Public Deadrot documentation for the games, canon, Warline, shared packages, asset custody, and runtime workflow.",
  path: "/docs",
  openGraphTitle: "DEADROT Docs",
});

// react-doctor-disable-next-line react-doctor/no-giant-component -- This static public docs page is intentionally kept in one scan-friendly document.
export default function DocsPage() {
  return (
    <main>
      <section id="start" className="page-gutter pb-14 pt-32 desk:pb-20 desk:pt-40">
        <div>
          <Eyebrow>Public Docs</Eyebrow>
          <div className="mt-5 grid gap-10 lg:grid-cols-[minmax(0,1fr)_20rem] lg:items-end">
            <div>
              <h1 className="max-w-4xl font-display text-5xl uppercase leading-[0.88] text-foreground sm:text-7xl">
                Everything We Ship
              </h1>
              <p className="mt-6 max-w-2xl text-lg leading-relaxed text-muted-foreground">
                How Deadrot fits together: the eight iPhone games, their early browser previews, the lore, and the
                packages in this repository.
              </p>
              <div className="mt-8 flex flex-wrap items-center gap-3">
                <Button asChild>
                  <Link href="#games">
                    <Gamepad2 aria-hidden />
                    Games
                  </Link>
                </Button>
                <Button asChild variant="inverse">
                  <a href="https://github.com/shipshitgames" target="_blank" rel="noreferrer">
                    <GitBranch aria-hidden />
                    Source
                  </a>
                </Button>
              </div>
            </div>

            <div className="rounded-md border border-border bg-card p-5">
              <p className="font-display text-sm uppercase text-foreground">Contents</p>
              <nav className="mt-4 grid grid-cols-2 gap-2 text-sm lg:grid-cols-1">
                {contents.map((item) => (
                  <a
                    key={item.href}
                    href={item.href}
                    className="rounded-sm border border-border bg-background px-3 py-2 font-bold text-muted-foreground transition-colors hover:border-accent hover:text-foreground"
                  >
                    {item.label}
                  </a>
                ))}
              </nav>
            </div>
          </div>
        </div>
      </section>

      <section className="border-t border-border page-gutter py-12">
        <div className="grid grid-cols-2 gap-4 md:grid-cols-4">
          <Stat label="iPhone Games In The Works" value={String(SHOWCASE_GAMES.length)} />
          <Stat label="Browser Previews" value={String(SHOWCASE_GAMES.length)} />
          <Stat label="Factions" value={String(factions.length)} />
          <Stat label="Roster Entries" value={String(characters.length + bestiary.length)} />
        </div>
      </section>

      <section id="apps" className="scroll-mt-6 border-t border-border page-gutter py-17 desk:py-24">
        <div>
          <Eyebrow>Repository Surfaces</Eyebrow>
          <div className="mt-3 grid gap-6 lg:grid-cols-[24rem_minmax(0,1fr)]">
            <div>
              <h2 className="font-display text-4xl uppercase sm:text-5xl">App Surfaces</h2>
              <p className="mt-4 leading-relaxed text-muted-foreground">
                This repository holds the website, the lore and the browser previews. Each Unreal iPhone game has its
                own repository.
              </p>
            </div>
            <div className="grid grid-cols-1 gap-4 md:grid-cols-3">
              {appSurfaces.map((surface) => {
                const Icon = surface.icon;
                const body = (
                  <>
                    <div className="flex items-center justify-between gap-3">
                      <Icon aria-hidden className="size-5 text-accent" />
                      {surface.href ? <ExternalLink aria-hidden className="size-4 text-muted-foreground" /> : null}
                    </div>
                    <p className="mt-5 break-words font-mono text-xs text-accent">{surface.path}</p>
                    <h3 className="mt-2 font-display text-xl uppercase text-foreground">{surface.title}</h3>
                    <p className="mt-3 text-[15px] leading-relaxed text-muted-foreground">{surface.description}</p>
                  </>
                );

                // A game is a separate app, so Next must not preload it like a page of this one.
                const SurfaceLink = surface.path.startsWith("apps/games/") ? "a" : Link;

                return surface.href ? (
                  <SurfaceLink
                    key={surface.path}
                    href={surface.href}
                    className="group rounded-md border border-border bg-card p-5 transition-all hover:border-accent"
                  >
                    {body}
                  </SurfaceLink>
                ) : (
                  <div key={surface.path} className="rounded-md border border-border bg-card p-5">
                    {body}
                  </div>
                );
              })}
            </div>
          </div>
        </div>
      </section>

      <section id="games" className="scroll-mt-6 border-t border-border page-gutter py-17 desk:py-24">
        <div>
          <Eyebrow>The Arsenal</Eyebrow>
          <div className="mt-3 grid gap-6 lg:grid-cols-[24rem_minmax(0,1fr)]">
            <div>
              <h2 className="font-display text-4xl uppercase sm:text-5xl">The Eight Games</h2>
              <p className="mt-4 leading-relaxed text-muted-foreground">
                None is on the App Store yet. The browser previews are the early versions and are still free to play.
              </p>
            </div>
            <div className="grid gap-5">
              {SHOWCASE_GAMES.map((game) => {
                const lore = getGame(game.slug);
                const humanRoster = (lore?.characterSlugs ?? []).flatMap((slug) => getCharacter(slug)?.name ?? []);
                const scourgeRoster = (lore?.enemySlugs ?? []).flatMap((slug) => getCreature(slug)?.name ?? []);

                return (
                  <article
                    key={game.slug}
                    data-testid="docs-game"
                    style={lore ? accentVars(lore.accent) : undefined}
                    className="rounded-md border border-border bg-card p-5 transition-all hover:border-(--page-accent)"
                  >
                    <div className="flex flex-wrap items-center gap-2">
                      <Badge variant="outline">{STATUS_LINES[game.status]}</Badge>
                      <span className="text-sm text-muted-foreground">{game.genre}</span>
                    </div>

                    <div className="mt-4 grid gap-5 xl:grid-cols-[minmax(0,1fr)_18rem]">
                      <div>
                        <h3 className="font-display text-3xl uppercase leading-none text-foreground">{game.title}</h3>
                        <p className="mt-3 text-[15px] leading-relaxed text-muted-foreground">{game.summary}</p>
                        <p className="mt-4 text-[15px] leading-relaxed text-muted-foreground">
                          <span className="font-bold text-(--page-accent)">In the story:</span> {canonRoles[game.slug]}
                        </p>
                      </div>

                      <div className="rounded-sm border border-border bg-background p-4">
                        <p className="font-display text-sm uppercase text-foreground">Browser preview</p>
                        <RosterLine
                          label="Humans"
                          value={humanRoster.length ? humanRoster.join(", ") : "No fixed character roster"}
                        />
                        <RosterLine
                          label="Scourge"
                          value={scourgeRoster.length ? scourgeRoster.join(", ") : "No fixed Scourge roster"}
                        />
                        <div className="mt-4 flex flex-wrap gap-2">
                          <Button asChild size="sm" variant="inverse">
                            <Link href={`/games/${game.slug}`}>
                              <BookOpen aria-hidden />
                              Page
                            </Link>
                          </Button>
                          <Button asChild size="sm">
                            <a href={game.browserPath}>
                              <Gamepad2 aria-hidden />
                              Play preview
                            </a>
                          </Button>
                          {lore?.repo ? (
                            <Button asChild size="sm" variant="inverse">
                              <a href={lore.repo} target="_blank" rel="noreferrer">
                                <GitBranch aria-hidden />
                                Source
                              </a>
                            </Button>
                          ) : null}
                        </div>
                      </div>
                    </div>
                  </article>
                );
              })}
            </div>
          </div>
        </div>
      </section>

      <section id="packages" className="scroll-mt-6 border-t border-border page-gutter py-17 desk:py-24">
        <div>
          <Eyebrow>Shared Spine</Eyebrow>
          <div className="mt-3 grid gap-6 lg:grid-cols-[24rem_minmax(0,1fr)]">
            <div>
              <h2 className="font-display text-4xl uppercase sm:text-5xl">Packages</h2>
              <p className="mt-4 leading-relaxed text-muted-foreground">
                Shared packages keep the games from drifting into duplicate systems. Public docs should grow from these
                package contracts.
              </p>
            </div>
            <div className="grid gap-4 md:grid-cols-2">
              {packages.map((pkg) => (
                <div key={pkg.name} className="rounded-md border border-border bg-card p-5">
                  <div className="flex items-center gap-3">
                    <Boxes aria-hidden className="size-5 text-accent" />
                    <p className="font-mono text-xs text-accent">{pkg.path}</p>
                  </div>
                  <h3 className="mt-4 font-display text-xl uppercase text-foreground">{pkg.name}</h3>
                  <p className="mt-3 text-[15px] leading-relaxed text-muted-foreground">{pkg.description}</p>
                </div>
              ))}
            </div>
          </div>
        </div>
      </section>

      <section id="canon" className="scroll-mt-6 border-t border-border page-gutter py-17 desk:py-24">
        <div>
          <Eyebrow>One Canon</Eyebrow>
          <div className="mt-3 grid gap-6 lg:grid-cols-[24rem_minmax(0,1fr)]">
            <div>
              <h2 className="font-display text-4xl uppercase sm:text-5xl">Lore Primer</h2>
              <p className="mt-4 leading-relaxed text-muted-foreground">{universe.premise.split("\n\n")[0]}</p>
              <Button asChild variant="inverse">
                <Link href="/lore">
                  <ScrollText aria-hidden />
                  Read The Lore
                </Link>
              </Button>
            </div>
            <div className="grid gap-4 md:grid-cols-2">
              {scourgeFacts.map((fact) => (
                <div key={fact} className="rounded-md border border-border bg-card p-5">
                  <p className="text-[15px] leading-relaxed text-muted-foreground">{fact}</p>
                </div>
              ))}
            </div>
          </div>

          <div className="mt-12 grid gap-4 md:grid-cols-3">
            {factions.map((faction) => (
              <Link
                key={faction.slug}
                href={`/factions/${faction.slug}`}
                style={accentVars(faction.accent)}
                className="rounded-md border border-border bg-card p-5 transition-all hover:border-(--page-accent)"
              >
                <p className="text-sm font-bold text-(--page-accent)">{faction.doctrine}</p>
                <h3 className="mt-3 font-display text-2xl uppercase text-foreground">{faction.name}</h3>
                <p className="mt-3 text-[15px] leading-relaxed text-muted-foreground">{faction.tagline}</p>
              </Link>
            ))}
          </div>

          <div className="mt-12 grid gap-6 lg:grid-cols-[24rem_minmax(0,1fr)]">
            <div>
              <h3 className="font-display text-2xl uppercase text-foreground">Host Families</h3>
              <p className="mt-3 text-[15px] leading-relaxed text-muted-foreground">
                The Scourge can take many conquered forms, but every form must read as parasitic takeover. Toxic-green
                breach cores, chitin, wet tissue, tendrils, rupture seams, and overwritten host material are the
                connective tissue.
              </p>
            </div>
            <div className="grid gap-3 sm:grid-cols-2 xl:grid-cols-3">
              {hostFamilies.map((family) => (
                <div key={family} className="rounded-sm border border-toxic/20 bg-toxic/5 p-4">
                  <p className="font-display text-sm uppercase text-(--page-accent)">{family}</p>
                </div>
              ))}
            </div>
          </div>

          <div className="mt-12 grid gap-4 md:grid-cols-2 xl:grid-cols-5">
            {principles.map((principle) => (
              <div key={principle} className="rounded-md border border-border bg-card p-5">
                <p className="text-[15px] leading-relaxed text-muted-foreground">{principle}</p>
              </div>
            ))}
          </div>
        </div>
      </section>

      <section id="workflow" className="scroll-mt-6 border-t border-border page-gutter py-17 desk:py-24">
        <div>
          <Eyebrow>Build Loop</Eyebrow>
          <div className="mt-3 grid min-w-0 gap-6 lg:grid-cols-[24rem_minmax(0,1fr)]">
            <div className="min-w-0">
              <h2 className="font-display text-4xl uppercase sm:text-5xl">Workflow</h2>
              <p className="mt-4 leading-relaxed text-muted-foreground">
                The commands below are the public entry points for building, checking, generating assets, and turning
                research into rules.
              </p>
            </div>
            <div className="grid min-w-0 gap-4 md:grid-cols-2">
              {commands.map((command) => (
                <div key={command.title} className="min-w-0 rounded-md border border-border bg-card p-5">
                  <div className="flex items-center gap-3">
                    <Terminal aria-hidden className="size-5 text-accent" />
                    <h3 className="font-display text-lg uppercase text-foreground">{command.title}</h3>
                  </div>
                  <pre className="mt-4 max-w-full overflow-x-auto rounded-sm border border-border bg-background p-4 text-[15px] leading-relaxed text-foreground">
                    <code>{command.lines.join("\n")}</code>
                  </pre>
                </div>
              ))}
            </div>
          </div>

          <div className="mt-12 rounded-md border border-border bg-card p-6">
            <h3 className="font-display text-xl uppercase text-foreground">Next Public Docs To Split Out</h3>
            <ul className="mt-4 grid gap-3 text-[15px] leading-relaxed text-muted-foreground md:grid-cols-3">
              {nextDocs.map((item) => (
                <li key={item} className="border-l border-accent pl-4">
                  {item}
                </li>
              ))}
            </ul>
          </div>
        </div>
      </section>
    </main>
  );
}

function Stat({ label, value }: { label: string; value: string }) {
  return (
    <div className="rounded-md border border-border bg-card p-5">
      <p className="font-display text-4xl uppercase text-foreground">{value}</p>
      <p className="mt-1 text-sm font-bold text-muted-foreground">{label}</p>
    </div>
  );
}

function RosterLine({ label, value }: { label: string; value: string }) {
  return (
    <p className="mt-3 text-[15px] leading-relaxed text-muted-foreground">
      <span className="font-bold text-foreground">{label}:</span> {value}
    </p>
  );
}
