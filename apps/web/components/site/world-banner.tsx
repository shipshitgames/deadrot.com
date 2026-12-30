import type { ReactNode } from "react";

import { HeroPicture } from "@/components/games/hero-picture";
import { UNIVERSE } from "@/lib/games/art";
import { cn } from "@/lib/utils";

/** The Deadrot scene with words beside it: above the words on phones, behind them on wide screens. */
export function WorldBanner({
  id,
  top = false,
  children,
}: {
  id?: string;
  /** First thing on the page, so the art loads at once and the header sits on it. */
  top?: boolean;
  children: ReactNode;
}) {
  return (
    <section id={id} className={cn("relative overflow-hidden", !top && "border-t border-border")}>
      <div aria-hidden className="relative max-desk:aspect-square desk:absolute desk:inset-0">
        <HeroPicture
          slug={UNIVERSE}
          eager={top}
          className="absolute inset-0 size-full object-cover object-[50%_0] desk:object-[100%_30%]"
        />
        <div className="world-shade absolute inset-0" />
        {top ? <div className="absolute inset-x-0 top-0 h-48 bg-linear-to-b from-background to-transparent" /> : null}
      </div>
      <div
        className={cn(
          "page-gutter relative flex flex-col justify-center pb-17 desk:min-h-[760px] desk:py-24",
          top && "desk:pt-32",
        )}
      >
        <div className="desk:max-w-[min(46%,620px)]">{children}</div>
      </div>
    </section>
  );
}
