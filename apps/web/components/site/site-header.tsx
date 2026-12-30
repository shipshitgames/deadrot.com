"use client";

import { Menu, X } from "lucide-react";
import Link from "next/link";
import { usePathname } from "next/navigation";
import { useEffect, useState } from "react";

import { DeadrotBrand } from "@/components/site/deadrot-brand";
import { Button } from "@/components/ui/button";
import { STUDIO_URL, WATCH_URL } from "@/lib/links";

const NAV = [
  { label: "Games", href: "/games" },
  { label: "Universe", href: "/universe" },
  { label: "Factions", href: "/universe#factions" },
  { label: "Bestiary", href: "/universe#bestiary" },
  { label: "Codex", href: "/codex" },
  { label: "Builds", href: "/builds" },
] as const;

const LINK = "text-[15px] font-bold underline-offset-6 hover:underline aria-[current=page]:underline";

function NavLinks({
  pathname,
  onNavigate,
  className = LINK,
}: {
  pathname: string;
  onNavigate?: () => void;
  className?: string;
}) {
  return (
    <>
      {NAV.map(({ label, href }) => (
        <Link
          key={href}
          href={href}
          onClick={onNavigate}
          aria-current={pathname === href || pathname.startsWith(`${href}/`) ? "page" : undefined}
          className={className}
        >
          {label}
        </Link>
      ))}
      <a href={STUDIO_URL} className={className}>
        Studio
      </a>
    </>
  );
}

/** Sits on top of the page in the colours of its theme. */
export function SiteHeader() {
  const pathname = usePathname();
  const [open, setOpen] = useState(false);

  useEffect(() => {
    if (!open) return;
    const close = (event: KeyboardEvent) => {
      if (event.key === "Escape") setOpen(false);
    };
    window.addEventListener("keydown", close);
    return () => window.removeEventListener("keydown", close);
  }, [open]);

  return (
    <header className="absolute inset-x-0 top-0 z-40 text-foreground">
      <div className="page-gutter flex h-[72px] items-center gap-3 wide:gap-7">
        <Link href="/" aria-label="Deadrot home" onClick={() => setOpen(false)} className="mr-auto">
          <DeadrotBrand />
        </Link>
        <nav aria-label="Main" className="hidden items-center gap-7 wide:flex">
          <NavLinks pathname={pathname} />
        </nav>
        <Button asChild size="sm">
          <a href={WATCH_URL}>Watch</a>
        </Button>
        <button
          type="button"
          onClick={() => setOpen(!open)}
          aria-expanded={open}
          aria-controls="site-menu"
          aria-label="Toggle menu"
          className="-mr-2.5 grid size-11 cursor-pointer place-items-center wide:hidden"
        >
          {open ? <X aria-hidden="true" /> : <Menu aria-hidden="true" />}
        </button>
      </div>
      {open ? (
        <nav
          id="site-menu"
          aria-label="Menu"
          className="page-gutter flex flex-col border-y border-foreground/20 bg-background py-3 wide:hidden"
        >
          <NavLinks pathname={pathname} onNavigate={() => setOpen(false)} className="py-3 text-lg font-bold" />
        </nav>
      ) : null}
    </header>
  );
}
