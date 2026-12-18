import { ArrowUpRight } from "lucide-react";
import Link from "next/link";

import { DeadrotBrand } from "@/components/site/deadrot-brand";

const LINKS: { label: string; href: string; ext?: boolean }[] = [
  { label: "Releases", href: "/#releases" },
  { label: "Build Notes", href: "/builds" },
  { label: "Community", href: "/community" },
  { label: "Codex", href: "/codex" },
  { label: "Universe / Lore", href: "/universe" },
  { label: "Docs", href: "/docs" },
  { label: "Ship Shit Games", href: "https://shipshit.games", ext: true },
  { label: "Lore Vault", href: "https://lore.deadrot.com", ext: true },
  { label: "GitHub", href: "https://github.com/shipshitgames", ext: true },
  { label: "Skills", href: "https://github.com/shipshitgames/skills", ext: true },
  { label: "shipshitshow", href: "https://youtube.com/@shipshitshow", ext: true },
];

export function SiteFooter() {
  return (
    <footer className="relative z-10 border-t border-gunmetal/60 bg-void">
      <div className="mx-auto max-w-7xl px-6 py-12">
        <DeadrotBrand markClassName="h-10 w-10" textClassName="text-2xl" />
        <p className="mt-2 max-w-md text-sm leading-relaxed text-ash">
          One blood-soaked universe — DOOM × Blizzard — built in public on shipshitshow. A{" "}
          <a
            href="https://shipshit.games"
            target="_blank"
            rel="noreferrer"
            className="text-bone underline decoration-gunmetal underline-offset-2 hover:decoration-blood"
          >
            Ship Shit Games
          </a>{" "}
          universe.
        </p>
        <div className="mt-6 flex flex-wrap gap-x-6 gap-y-2 text-xs font-bold uppercase tracking-widest">
          {LINKS.map((l) =>
            l.ext ? (
              <a
                key={l.label}
                href={l.href}
                target="_blank"
                rel="noreferrer"
                className="inline-flex items-center gap-1 text-hellfire transition-colors hover:text-blood"
              >
                {l.label}
                <ArrowUpRight className="size-3" aria-hidden />
              </a>
            ) : (
              <Link key={l.label} href={l.href} className="text-hellfire transition-colors hover:text-blood">
                {l.label}
              </Link>
            ),
          )}
        </div>
        <p className="mt-8 text-[0.65rem] uppercase tracking-widest text-gunmetal">
          © DEADROT · A Ship Shit Games universe · Built in public
        </p>
      </div>
    </footer>
  );
}
