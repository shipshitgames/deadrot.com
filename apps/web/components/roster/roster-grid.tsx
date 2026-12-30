import { EntityCard } from "@/components/roster/entity-card";
import type { Accent } from "@/lib/content";
import type { Face } from "@/lib/games/faces";
import { cn } from "@/lib/utils";

export interface RosterEntry {
  slug: string;
  href: string;
  name: string;
  kicker: string;
  text: string;
  accent: Accent;
  face: Face | null;
}

/** Characters or creatures: the ones with approved game art first, the rest as text. */
export function RosterGrid({ entries }: { entries: RosterEntry[] }) {
  const pictured = entries.filter((entry) => entry.face);
  const others = entries.filter((entry) => !entry.face);
  const wide = pictured.length <= 2;
  return (
    <div className="space-y-5">
      {pictured.length > 0 ? (
        <ul className={cn("grid grid-cols-2 gap-4 desk:gap-5", !wide && "desk:grid-cols-4")}>
          {pictured.map(({ slug, ...entry }) => (
            <li key={slug}>
              <EntityCard {...entry} wide={wide} />
            </li>
          ))}
        </ul>
      ) : null}
      {others.length > 0 ? (
        <ul className="grid gap-4 sm:grid-cols-2 desk:gap-5 wide:grid-cols-3">
          {others.map(({ slug, ...entry }) => (
            <li key={slug}>
              <EntityCard {...entry} />
            </li>
          ))}
        </ul>
      ) : null}
    </div>
  );
}
