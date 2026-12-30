import Link from "next/link";
import type { CSSProperties, ReactNode } from "react";

import { Eyebrow } from "@/components/site/eyebrow";
import { SectionHeading } from "@/components/site/section-heading";
import { cn } from "@/lib/utils";

/** Bordered panel used for every card on the world pages. */
export const CARD = "rounded-md border border-border bg-card p-5 sm:p-6";
export const CARD_LINK = `${CARD} transition-colors hover:border-(--page-accent)`;

/** Top of a page that belongs to the world rather than to one game. */
export function PageHero({
  back,
  eyebrow,
  title,
  lede,
  aside,
  children,
}: {
  back?: { href: string; label: string };
  eyebrow: string;
  title: string;
  lede?: string;
  /** Picture or panel beside the title. */
  aside?: ReactNode;
  children?: ReactNode;
}) {
  return (
    <section
      className={cn(
        "page-gutter pb-14 pt-32 desk:pb-20 desk:pt-40",
        aside && "grid items-end gap-10 desk:grid-cols-[minmax(0,1fr)_minmax(0,380px)] desk:gap-16",
      )}
    >
      <div className="min-w-0">
        {back ? (
          <Link href={back.href} className="mb-6 inline-block text-[15px] font-bold underline underline-offset-4">
            {back.label}
          </Link>
        ) : null}
        <Eyebrow>{eyebrow}</Eyebrow>
        <SectionHeading as="h1" className="mt-3 desk:text-[clamp(48px,6.4vw,92px)]">
          {title}
        </SectionHeading>
        {lede ? <p className="mt-5 max-w-[62ch] text-[19px] leading-[1.55]">{lede}</p> : null}
        {children}
      </div>
      {aside}
    </section>
  );
}

/** One section of a world page: a rule, an eyebrow, a heading, then content. */
export function PageSection({
  id,
  eyebrow,
  title,
  lede,
  style,
  children,
}: {
  id?: string;
  eyebrow?: string;
  title?: string;
  lede?: string;
  style?: CSSProperties;
  children: ReactNode;
}) {
  return (
    <section id={id} style={style} className="page-gutter border-t border-border py-17 desk:py-24">
      {eyebrow ? <Eyebrow className="mb-3">{eyebrow}</Eyebrow> : null}
      {title ? <SectionHeading>{title}</SectionHeading> : null}
      {lede ? <p className="mt-4 max-w-[62ch] text-lg leading-relaxed text-muted-foreground">{lede}</p> : null}
      <div className={cn(title ? "mt-10" : eyebrow && "mt-6")}>{children}</div>
    </section>
  );
}

/** Body text stored as paragraphs separated by blank lines. */
export function Prose({ text, className }: { text: string; className?: string }) {
  return (
    <div className={cn("max-w-[68ch] space-y-5 text-lg leading-relaxed", className)}>
      {text.split("\n\n").map((paragraph) => (
        <p key={paragraph}>{paragraph}</p>
      ))}
    </div>
  );
}

/** Short facts with an accent rule on the left. */
export function FactList({ title, items }: { title: string; items: readonly string[] }) {
  return (
    <div>
      <h2 className="font-display text-2xl uppercase">{title}</h2>
      <ul className="mt-6 space-y-3">
        {items.map((item) => (
          <li key={item} className="border-l-2 border-(--page-accent) pl-4 leading-relaxed text-muted-foreground">
            {item}
          </li>
        ))}
      </ul>
    </div>
  );
}
