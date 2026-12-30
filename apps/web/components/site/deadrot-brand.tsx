import Image from "next/image";

import { gameArt, UNIVERSE } from "@/lib/games/art";
import { cn } from "@/lib/utils";

/** The drawn Deadrot title. */
export function DeadrotBrand({ className }: { className?: string }) {
  return (
    <Image
      src={gameArt(UNIVERSE, "title")}
      alt="Deadrot"
      width={1946}
      height={754}
      sizes="150px"
      loading="eager"
      className={cn("h-auto w-[128px] desk:w-[150px]", className)}
    />
  );
}
