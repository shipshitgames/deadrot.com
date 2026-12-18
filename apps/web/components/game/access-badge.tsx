import { Badge } from "@/components/ui/badge";
import { ACCESS_STATE_LABEL, type AccessState, accessState } from "@/lib/access-state";
import type { GameStatus } from "@/lib/content";
import { cn } from "@/lib/utils";

const STATE_STYLES: Record<AccessState, string> = {
  available: "border-toxic/50 bg-toxic/10 text-toxic",
  preview: "border-hellfire/50 bg-hellfire/10 text-hellfire",
  waitlist: "border-gunmetal bg-iron text-ash",
};

export function GameAccessBadge({ status, className }: { status: GameStatus; className?: string }) {
  const state = accessState(status);
  return (
    <Badge variant="outline" className={cn("font-display tracking-widest", STATE_STYLES[state], className)}>
      {ACCESS_STATE_LABEL[state]}
    </Badge>
  );
}
