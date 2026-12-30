import { Badge } from "@/components/ui/badge";
import type { GameStatus } from "@/lib/content";

/** Build maturity of a browser preview, on the docs page. */
export function StatusBadge({ status }: { status: GameStatus }) {
  return <Badge variant="outline">{status}</Badge>;
}
