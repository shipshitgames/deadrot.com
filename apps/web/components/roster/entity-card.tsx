import Image from "next/image";
import Link from "next/link";

import { CARD_LINK } from "@/components/site/page-section";
import { type Accent, accentVars } from "@/lib/content";
import type { Face } from "@/lib/games/faces";
import { cn } from "@/lib/utils";

/**
 * Tile for a character or creature. `face` is approved game art and fills the
 * tile; `sprite` is an older cut-out and stands in it. Without either, the tile
 * is text only.
 */
export function EntityCard({
  href,
  name,
  kicker,
  text,
  accent,
  face,
  sprite,
}: {
  href: string;
  name: string;
  kicker: string;
  text?: string;
  accent: Accent;
  face?: Face | null;
  sprite?: string | null;
}) {
  return (
    <Link
      href={href}
      style={accentVars(accent)}
      className={cn(CARD_LINK, "group flex h-full flex-col overflow-hidden p-0 sm:p-0")}
    >
      {face ? (
        <span className="relative block aspect-4/5 overflow-hidden">
          <Image
            src={face.src}
            alt=""
            fill
            sizes="(min-width: 821px) 24vw, 50vw"
            className="object-cover object-[50%_12%] transition-transform duration-350 group-hover:scale-105"
          />
        </span>
      ) : sprite ? (
        <span className="relative block aspect-4/5 bg-background">
          <Image src={sprite} alt="" fill unoptimized className="object-contain p-4" />
        </span>
      ) : null}
      <span className="block p-4 desk:p-5">
        <span className="block font-display text-xl uppercase leading-tight desk:text-2xl">{name}</span>
        <span className="mt-1.5 block text-[15px] font-bold text-(--page-accent)">{kicker}</span>
        {text ? <span className="mt-3 block leading-relaxed text-muted-foreground">{text}</span> : null}
      </span>
    </Link>
  );
}
