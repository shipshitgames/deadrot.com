import Image from "next/image";
import Link from "next/link";

import { ListenersCrest } from "@/components/faction/listeners-crest";
import { CARD_LINK } from "@/components/site/page-section";
import { accentVars, bestiary, factions } from "@/lib/content";
import { type Face, factionFaces } from "@/lib/games/faces";
import { cn } from "@/lib/utils";

export const FACTIONS_HEADING = "Humanity split over how to survive.";
export const FACTIONS_TEXT =
  "The Wardens wall up and outlast. The Pyre walk into the breach and burn the source. The Listeners commit the heresy of trying to understand it. Whatever the feud, when a breach opens, every human stands on the same side of the wall.";

/** The faces of a side, next to each other. */
export function FaceRow({ faces, className }: { faces: Face[]; className?: string }) {
  return (
    <div className={cn("flex overflow-hidden", className)}>
      {faces.map((face) => (
        <div key={face.name} className="relative min-w-0 flex-1">
          <Image
            src={face.src}
            alt=""
            fill
            sizes={faces.length > 2 ? "160px" : "(min-width: 821px) 25vw, 100vw"}
            className="object-cover object-[50%_12%] transition-transform duration-350 group-hover:scale-105"
          />
        </div>
      ))}
    </div>
  );
}

const scourge = bestiary.find((creature) => creature.slug === "scourge");

const SIDES = [
  ...factions.map((faction) => ({ ...faction, kicker: faction.doctrine, href: `/factions/${faction.slug}` })),
  ...(scourge ? [{ ...scourge, kicker: "the enemy", href: "/bestiary/scourge" }] : []),
];

/** The three factions and what they fight. The Listeners have no face yet, so they show their crest. */
export function FactionCards() {
  return (
    <ul className="grid gap-5 desk:grid-cols-2">
      {SIDES.map((side) => {
        const faces = factionFaces(side.slug);
        return (
          <li key={side.slug} style={accentVars(side.accent)}>
            <Link
              href={side.href}
              className={cn(
                CARD_LINK,
                "group flex h-full flex-col overflow-hidden border-(--page-accent)/45 p-0 sm:p-0",
              )}
            >
              {faces.length > 0 ? (
                <FaceRow faces={faces} className="h-64 desk:h-80" />
              ) : (
                <div className="flex h-64 items-center justify-center bg-(--page-accent)/12 p-6 desk:h-80">
                  <ListenersCrest className="h-full text-(--page-accent)" />
                </div>
              )}
              <div className="p-5">
                <h3 className="font-display text-3xl uppercase leading-none">{side.name}</h3>
                <p className="mt-2 text-[15px] font-bold text-(--page-accent)">{side.kicker}</p>
                <p className="mt-3 leading-relaxed text-muted-foreground">{side.tagline}</p>
              </div>
            </Link>
          </li>
        );
      })}
    </ul>
  );
}
