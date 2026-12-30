import Link from "next/link";

import { GameWall } from "@/components/games/game-wall";
import { showcaseGames } from "@/lib/games/showcase";

/** Covers that link to the game pages, for the games a lore entry names. */
export function GameLinksWall({ slugs }: { slugs: readonly string[] }) {
  return (
    <GameWall
      games={showcaseGames(slugs)}
      link={(game, card) => (
        <Link href={`/games/${game.slug}`} className="group block">
          {card}
        </Link>
      )}
    />
  );
}
