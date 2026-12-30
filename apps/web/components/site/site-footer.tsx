import Link from "next/link";

import { DeadrotBrand } from "@/components/site/deadrot-brand";
import { LORE_URL, STUDIO_URL, WATCH_URL } from "@/lib/links";

const LINKS = [
  { label: "Games", href: "/games" },
  { label: "Universe", href: "/universe" },
  { label: "Codex", href: "/codex" },
  { label: "Build notes", href: "/builds" },
  { label: "Community", href: "/community" },
  { label: "Docs", href: "/docs" },
  { label: "Lore vault", href: LORE_URL },
  { label: "GitHub", href: "https://github.com/shipshitgames" },
  { label: "Skills", href: "https://github.com/shipshitgames/skills" },
  { label: "YouTube", href: WATCH_URL },
] as const;

const LINK = "underline-offset-4 hover:text-foreground hover:underline";

export function SiteFooter() {
  return (
    <footer className="page-gutter border-t border-border py-11.5 text-[15px] text-muted-foreground">
      <div className="flex flex-wrap items-center gap-x-7 gap-y-4">
        <DeadrotBrand className="mr-auto" />
        <nav aria-label="Footer" className="flex flex-wrap gap-x-7 gap-y-4 max-desk:w-full">
          {LINKS.map(({ label, href }) => (
            <Link key={href} href={href} className={LINK}>
              {label}
            </Link>
          ))}
        </nav>
      </div>
      <p className="mt-6">
        Deadrot is made by{" "}
        <a href={STUDIO_URL} className="font-bold text-foreground underline underline-offset-4">
          Ship Shit Games
        </a>
        .
      </p>
    </footer>
  );
}
