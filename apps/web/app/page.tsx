import { Gamepad2, Play } from "lucide-react";
import type { Metadata } from "next";
import Image from "next/image";
import Link from "next/link";
import { FactionCardGrid } from "@/components/faction/faction-card-grid";
import { Backdrop } from "@/components/site/atmosphere";
import { Eyebrow } from "@/components/site/eyebrow";
import { Waitlist } from "@/components/site/waitlist";
import { Button } from "@/components/ui/button";
import { assetUrl } from "@/lib/assets";
import { accentVars, universe } from "@/lib/content";
import { createSocialMetadata } from "@/lib/social";

const WATCH = "https://youtube.com/@shipshitshow";
const CANON = "https://lore.deadrot.com";

const RELEASE_PILLARS = [
  {
    title: "Download-only mobile games",
    icon: Gamepad2,
    body: "Deadrot games ship as standalone mobile installs with no browser paywalls. As builds ship, TestFlight invitations and App Store links will appear right here.",
  },
  {
    title: "Built live in the open",
    icon: Play,
    body: "Every prototype, sprite bake, and combat pass is forged in public. Follow the build sessions on YouTube and track changes in the build notes.",
  },
] as const;

export const revalidate = 3600;

export const metadata: Metadata = createSocialMetadata({
  title: "DEADROT",
  description:
    "A blood-soaked Ship Shit Games universe. Watch the builds, explore the factions and lore, and join the waitlist for download-only mobile releases.",
  path: "/",
  openGraphTitle: "DEADROT - Ship Shit Games",
});

export default function Home() {
  const premiseLead = universe.premise.split("\n\n")[0];

  return (
    <main>
      {/* ── HERO ─────────────────────────────────────────────────────────── */}
      <section
        style={accentVars("hellfire")}
        className="relative flex min-h-screen flex-col items-center justify-center overflow-hidden px-6 text-center"
      >
        <Backdrop />
        {/* Pixel hero banner (locked house style #62) */}
        <Image
          src={assetUrl("/universe/hero.webp")}
          alt=""
          aria-hidden
          fill
          priority
          sizes="100vw"
          className="pointer-events-none absolute inset-0 h-full w-full object-cover opacity-25"
          style={{ imageRendering: "pixelated" }}
        />
        <div aria-hidden className="absolute inset-0 bg-gradient-to-t from-void via-void/70 to-void/40" />
        <div aria-hidden className="hero-particles" />

        <div className="relative z-10 flex flex-col items-center">
          <Eyebrow>A Ship Shit Games universe</Eyebrow>
          <h1 className="mt-5 w-[min(760px,94vw)] sm:w-[min(820px,90vw)] md:w-[min(880px,82vw)]">
            <Image
              src={assetUrl("/brand/title.webp")}
              alt="DEADROT"
              width={1120}
              height={450}
              className="h-auto w-full drop-shadow-[0_18px_34px_rgba(0,0,0,0.78)]"
            />
          </h1>
          <p className="mt-7 max-w-xl text-lg leading-relaxed text-ash">
            We lost the sky. Now we burn it back. One brutal, blood-soaked universe —{" "}
            <span className="text-bone">DOOM&apos;s gore with Blizzard&apos;s cohesion.</span> Forged in public for our
            upcoming lineup of download-only mobile games.
          </p>
          <div className="mt-9 flex flex-wrap items-center justify-center gap-3">
            <Button asChild size="xl" className="font-display uppercase tracking-widest shadow-ember">
              <a href={WATCH} target="_blank" rel="noreferrer">
                <Play aria-hidden="true" />
                Watch the builds
              </a>
            </Button>
            <Button
              asChild
              size="xl"
              variant="outline"
              className="border-gunmetal font-display uppercase tracking-widest text-bone hover:border-hellfire hover:text-hellfire"
            >
              <a href="#waitlist">Join the waitlist</a>
            </Button>
          </div>
        </div>

        <a
          href="#releases"
          className="animate-bob absolute bottom-8 z-10 text-xs font-bold uppercase tracking-[0.3em] text-ash transition-colors hover:text-bone"
        >
          ▼ scroll
        </a>
      </section>

      {/* ── RELEASES ─────────────────────────────────────────────────────── */}
      <section
        id="releases"
        style={accentVars("hellfire")}
        className="relative scroll-mt-16 border-t border-gunmetal/40 px-6 py-24"
      >
        <div className="mx-auto max-w-7xl">
          <Eyebrow>2027 lineup · Download only</Eyebrow>
          <h2 className="mt-3 font-display text-4xl font-bold uppercase tracking-tight text-bone sm:text-5xl">
            Built for mobile
          </h2>
          <p className="mt-4 max-w-2xl leading-relaxed text-ash">
            Deadrot is Ship Shit Games&apos; flagship universe. Follow the builds as we take prototypes from live
            sessions to standalone mobile releases.
          </p>
          <div className="mt-10 grid gap-4 md:grid-cols-2">
            {RELEASE_PILLARS.map(({ title, icon: Icon, body }) => (
              <article key={title} className="border-l border-hellfire bg-coal p-7">
                <Icon className="size-7 text-hellfire" aria-hidden="true" />
                <h3 className="mt-5 font-display text-2xl font-bold uppercase text-bone">{title}</h3>
                <p className="mt-3 max-w-lg leading-relaxed text-ash">{body}</p>
              </article>
            ))}
          </div>
          <div className="mt-8 flex flex-wrap gap-6 text-sm font-bold">
            <Link href="/builds" className="text-hellfire hover:underline">
              Read build notes →
            </Link>
            <Link href="/codex" className="text-ash transition-colors hover:text-bone">
              Browse the Codex →
            </Link>
          </div>
        </div>
      </section>

      {/* ── UNIVERSE ─────────────────────────────────────────────────────── */}
      <section
        id="universe"
        style={accentVars("toxic")}
        className="relative scroll-mt-16 overflow-hidden border-t border-gunmetal/40 px-6 py-24"
      >
        <Backdrop />
        <div className="relative z-10 mx-auto max-w-7xl">
          <Eyebrow>One Canon</Eyebrow>
          <h2 className="mt-3 max-w-3xl font-display text-4xl font-bold uppercase leading-tight tracking-tight text-bone sm:text-5xl">
            The Scourge eats worlds. We just make it pay.
          </h2>
          <p className="mt-5 max-w-2xl leading-relaxed text-ash">{premiseLead}</p>

          <div className="mt-10 grid grid-cols-1 gap-4 sm:grid-cols-2 lg:grid-cols-4">
            {universe.pillars.map((p) => (
              <div key={p.title} className="rounded-md border border-gunmetal bg-coal/60 p-5">
                <h3 className="font-display text-lg font-bold uppercase tracking-tight text-[var(--page-accent)]">
                  {p.title}
                </h3>
                <p className="mt-2 text-sm leading-relaxed text-ash">{p.desc}</p>
              </div>
            ))}
          </div>

          <div className="mt-10 flex flex-wrap gap-3">
            <Button
              asChild
              variant="outline"
              className="border-toxic/50 font-display uppercase tracking-widest text-toxic hover:bg-toxic/10 hover:text-toxic"
            >
              <Link href="/universe">Enter the Universe →</Link>
            </Button>
            <Button
              asChild
              variant="outline"
              className="border-gunmetal font-display uppercase tracking-widest text-bone hover:border-hellfire hover:text-hellfire"
            >
              <a href={CANON} target="_blank" rel="noreferrer">
                Read the Lore Vault ↗
              </a>
            </Button>
          </div>
        </div>
      </section>

      {/* ── FACTIONS ─────────────────────────────────────────────────────── */}
      <section id="factions" className="relative scroll-mt-16 border-t border-gunmetal/40 px-6 py-24">
        <FactionCardGrid />
      </section>

      {/* ── WAITLIST ─────────────────────────────────────────────────────── */}
      <section
        id="waitlist"
        style={accentVars("hellfire")}
        className="relative scroll-mt-16 border-t border-gunmetal/40 px-6 py-24"
      >
        <div className="mx-auto flex max-w-7xl flex-col items-start">
          <Eyebrow>Through the breach</Eyebrow>
          <h2 className="mt-3 max-w-3xl font-display text-4xl font-bold uppercase leading-tight tracking-tight text-bone sm:text-5xl">
            Be first through the breach
          </h2>
          <p className="mt-5 max-w-xl leading-relaxed text-ash">
            Get build clips, TestFlight invitations, and download links the moment Deadrot mobile releases go live. No
            spam, just the war.
          </p>
          <div className="relative mt-9 w-full">
            <Waitlist />
          </div>
        </div>
      </section>
    </main>
  );
}
