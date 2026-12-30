import type { ReactNode } from "react";
import { cn } from "@/lib/utils";

/** Small line above a heading, in the accent of the page or section. */
export function Eyebrow({ children, className }: { children: ReactNode; className?: string }) {
  return <p className={cn("text-base font-bold text-(--page-accent)", className)}>{children}</p>;
}
