import Image from "next/image";

import type { Face } from "@/lib/games/faces";

/** The picture at the top of a character or creature page. */
export function DossierPlate({
  name,
  face,
  sprite,
}: {
  name: string;
  face?: Face | null;
  /** Older cut-out, used when there is no approved game art. */
  sprite: string | null;
}) {
  if (face) {
    return (
      <div className="relative aspect-4/5 overflow-hidden">
        <Image
          src={face.src}
          alt={name}
          fill
          loading="eager"
          sizes="(min-width: 821px) 380px, 100vw"
          className="object-cover object-[50%_12%]"
        />
      </div>
    );
  }
  if (!sprite) return null;
  return (
    <div className="relative aspect-4/5 rounded-md border border-border bg-card">
      <Image src={sprite} alt={name} fill unoptimized loading="eager" className="object-contain p-6" />
    </div>
  );
}
