/**
 * Turns the typed themes into CSS. A page picks its theme with
 * `<main data-theme="brawl">`, and `:root:has()` carries it to the header, the
 * footer and the body, so the right colours are there on the first paint.
 *
 * Two more hooks follow the same attribute:
 * - `data-for="brawl"` shows an element only in that theme.
 * - `data-pick="brawl"` sets `--picked: 1` on the matching picker tile.
 */
import { type ButtonShape, DEADROT_THEME, GAME_SHOWCASE, type GameTheme } from "@/lib/games/showcase";

const BUTTON_CUTS: Record<ButtonShape, string> = {
  square: "none",
  slant: "polygon(14px 0,100% 0,calc(100% - 14px) 100%,0 100%)",
  notch: "polygon(0 0,calc(100% - 14px) 0,100% 14px,100% 100%,14px 100%,0 calc(100% - 14px))",
  point: "polygon(0 0,calc(100% - 16px) 0,100% 50%,calc(100% - 16px) 100%,0 100%)",
};

function relativeLuminance(hex: string): number {
  const [r, g, b] = [1, 3, 5]
    .map((start) => Number.parseInt(hex.slice(start, start + 2), 16) / 255)
    .map((c) => (c <= 0.04045 ? c / 12.92 : ((c + 0.055) / 1.055) ** 2.4));
  return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}

export function contrastRatio(a: string, b: string): number {
  const [low, high] = [relativeLuminance(a), relativeLuminance(b)].sort((x, y) => x - y);
  return (high + 0.05) / (low + 0.05);
}

function themeTokens(theme: GameTheme): Record<string, string> {
  return {
    "--page": theme.background,
    "--page-foreground": theme.foreground,
    "--background": theme.background,
    "--foreground": theme.foreground,
    "--muted-foreground": theme.muted,
    "--accent": theme.accent,
    "--accent-foreground": theme.onAccent,
    "--page-accent": theme.accent,
    "--primary": theme.accent,
    "--primary-foreground": theme.onAccent,
    "--panel": theme.panel,
    "--panel-foreground": theme.onPanel,
    "--font-display": `var(--font-${theme.font}),Impact,sans-serif`,
    "--display-style": theme.italic ? "italic" : "normal",
    "--button-cut": BUTTON_CUTS[theme.shape],
    "--tile-skew": `${theme.tileSkew}deg`,
  };
}

function rule(selector: string, tokens: Record<string, string>): string {
  const body = Object.entries(tokens)
    .map(([name, value]) => `${name}:${value}`)
    .join(";");
  return `${selector}{${body}}`;
}

export function themeCss(): string {
  return [
    rule(":root", themeTokens(DEADROT_THEME)),
    "[data-for]{display:none}",
    ...Object.entries(GAME_SHOWCASE).flatMap(([slug, { theme }]) => [
      rule(`:root:has(main[data-theme=${slug}])`, themeTokens(theme)),
      `main[data-theme=${slug}] [data-for=${slug}]{display:block;opacity:1}`,
      `main[data-theme=${slug}] [data-pick=${slug}]{--picked:1}`,
    ]),
  ].join("\n");
}
