"use client";

import { ArrowUpRight, Menu, X } from "lucide-react";
import Link from "next/link";
import { useEffect, useState } from "react";

import { DeadrotBrand } from "@/components/site/deadrot-brand";
import { cn } from "@/lib/utils";

const WATCH = "https://youtube.com/@shipshitshow";
// The full canon lives in the published Quartz vault (apps/lore -> lore.deadrot.com),
// a separate static deploy from this Next hub.
const CANON = "https://lore.deadrot.com";
const STUDIO = "https://shipshit.games";

interface NavItem {
  label: string;
  href: string;
  /** Opens in a new tab with the ArrowUpRight icon (Canon, Watch, Studio). */
  external?: boolean;
  /** Accent color override for the link text. */
  accent?: "toxic" | "hellfire";
}

const NAV: NavItem[] = [
  { label: "Releases", href: "/#releases" },
  { label: "Universe", href: "/universe" },
  { label: "Factions", href: "/universe#factions" },
  { label: "Bestiary", href: "/universe#bestiary" },
  { label: "Codex", href: "/codex" },
  { label: "Builds", href: "/builds" },
  { label: "Canon", href: CANON, external: true },
  { label: "Studio", href: STUDIO, external: true },
  { label: "Watch", href: WATCH, external: true, accent: "hellfire" },
];

const DESKTOP_COLOR: Record<NonNullable<NavItem["accent"]> | "default", string> = {
  default: "text-ash transition-colors hover:text-bone",
  toxic: "text-toxic transition-colors hover:text-bone",
  hellfire: "text-hellfire transition-colors hover:text-blood",
};
const MOBILE_COLOR: Record<NonNullable<NavItem["accent"]> | "default", string> = {
  default: "text-ash hover:text-bone",
  toxic: "text-toxic hover:text-bone",
  hellfire: "text-hellfire",
};

function NavLink({ item, mobile, onNavigate }: { item: NavItem; mobile?: boolean; onNavigate?: () => void }) {
  const className = cn(
    item.external && "inline-flex items-center gap-1",
    mobile && "py-2",
    "font-display text-sm font-bold uppercase tracking-widest",
    (mobile ? MOBILE_COLOR : DESKTOP_COLOR)[item.accent ?? "default"],
  );

  const content = (
    <>
      {item.label}
      {item.external ? <ArrowUpRight className="size-3.5" aria-hidden /> : null}
    </>
  );

  if (item.external) {
    return (
      <a href={item.href} target="_blank" rel="noreferrer" onClick={onNavigate} className={className}>
        {content}
      </a>
    );
  }
  return (
    <Link href={item.href} onClick={onNavigate} className={className}>
      {content}
    </Link>
  );
}

export function SiteHeader() {
  const [scrolled, setScrolled] = useState(() => (typeof window === "undefined" ? false : window.scrollY > 24));
  const [open, setOpen] = useState(false);

  useEffect(() => {
    const onScroll = () => setScrolled(window.scrollY > 24);
    window.addEventListener("scroll", onScroll, { passive: true });
    return () => window.removeEventListener("scroll", onScroll);
  }, []);

  return (
    <header
      className={cn(
        "fixed inset-x-0 top-0 z-40 transition-all duration-300",
        scrolled
          ? "border-b border-gunmetal/60 bg-void/85 backdrop-blur-md"
          : "bg-gradient-to-b from-void/80 to-transparent",
      )}
    >
      <div className="mx-auto flex h-16 max-w-7xl items-center justify-between px-6">
        <Link href="/" aria-label="DEADROT home" className="text-bone">
          <DeadrotBrand variant="target" imageClassName="h-9 w-9 sm:h-10 sm:w-10" />
        </Link>

        <nav className="hidden items-center gap-5 xl:flex">
          {NAV.map((i) => (
            <NavLink key={i.href} item={i} />
          ))}
        </nav>

        <button
          onClick={() => setOpen((o) => !o)}
          className="text-bone xl:hidden"
          aria-label="Toggle menu"
          type="button"
        >
          {open ? <X /> : <Menu />}
        </button>
      </div>

      {open ? (
        <nav className="flex flex-col gap-1 border-t border-gunmetal/60 bg-void/95 px-6 py-4 backdrop-blur-md xl:hidden">
          {NAV.map((i) => (
            <NavLink key={i.href} item={i} mobile onNavigate={() => setOpen(false)} />
          ))}
        </nav>
      ) : null}
    </header>
  );
}
