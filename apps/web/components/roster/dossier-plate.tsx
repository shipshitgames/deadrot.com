import Image from "next/image";

import type { Face } from "@/lib/games/faces";

/** The picture at the top of a character or creature page. */
export function DossierPlate({ name, face }: { name: string; face: Face }) {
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
