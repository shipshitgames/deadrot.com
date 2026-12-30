#!/usr/bin/env bun
/**
 * Renders the share images and the site icons from the game art and the typed
 * themes.
 *
 *   bun scripts/share-images.ts
 *
 * Run it after changing a title, a hero or a cover. It needs the network once,
 * for the fonts.
 */
import { readFileSync } from "node:fs";
import path from "node:path";
import { type Browser, chromium } from "@playwright/test";

import { DEADROT_THEME, SHOWCASE_GAMES, STATUS_LINES } from "../lib/games/showcase";

const WEB_ROOT = path.resolve(import.meta.dirname, "..");
const SHOWCASE_ROOT = path.resolve(WEB_ROOT, "../../packages/assets/showcase");

interface Picture {
  file: string;
  width: number;
  height: number;
  html: string;
}

const inline = (file: string) =>
  `data:image/webp;base64,${readFileSync(path.join(SHOWCASE_ROOT, file)).toString("base64")}`;

const { background, foreground } = DEADROT_THEME;
const TITLE = inline("deadrot/title-1120.webp");
const MARK = inline("deadrot/mark.webp");

/** The Deadrot title beside its fighters. */
const universeCard = `<style>
    .h{width:100%;height:100%;object-fit:cover;object-position:100% 30%}
    .t{position:absolute;left:56px;top:0;bottom:0;width:540px;display:flex;flex-direction:column;justify-content:center;gap:30px}
    .t img{width:100%}
  </style><img class="h" src="${inline("deadrot/hero-1664.webp")}">
  <div class="t"><img src="${TITLE}">
  <div style="color:${foreground};font-size:32px">Eight iPhone games. One war.</div></div>`;

function gameCard({ slug, theme, genre, status }: (typeof SHOWCASE_GAMES)[number]): string {
  return `<style>
    .h{width:100%;height:100%;object-fit:cover;object-position:72% 20%}
    .s{position:absolute;inset:0;background:linear-gradient(90deg,${theme.background} 4%,transparent 58%)}
    .t{position:absolute;left:60px;top:70px;bottom:0;width:500px;display:flex;flex-direction:column;justify-content:center;gap:30px}
    .t img{width:100%}
  </style><img class="h" src="${inline(`${slug}/hero-1664.webp`)}"><div class="s"></div>
  <div class="t"><img src="${inline(`${slug}/title-1120.webp`)}">
  <div style="color:${theme.foreground};font-size:28px;line-height:1.4">${genre}.<br>${STATUS_LINES[status]}.</div></div>
  <img src="${TITLE}" style="position:absolute;left:58px;top:36px;width:190px">`;
}

/** The browser tab shows the mark as it is; the home screen needs a solid square. */
const icon = (scale: number, fill: string) =>
  `<style>body{background:${fill}}</style><img src="${MARK}" style="display:block;width:${scale}%;margin:${(100 - scale) / 2}%">`;

const PICTURES: Picture[] = [
  ...SHOWCASE_GAMES.map((game) => ({
    file: path.join(SHOWCASE_ROOT, game.slug, "share.jpg"),
    width: 1200,
    height: 630,
    html: gameCard(game),
  })),
  {
    file: path.join(SHOWCASE_ROOT, "deadrot", "share.jpg"),
    width: 1200,
    height: 630,
    html: universeCard,
  },
  ...[
    { name: "icon.png", size: 192, html: icon(100, "transparent") },
    { name: "apple-icon.png", size: 180, html: icon(84, background) },
  ].map(({ name, size, html }) => ({
    file: path.join(WEB_ROOT, "app", name),
    width: size,
    height: size,
    html,
  })),
];

async function render(browser: Browser, { width, height, file, html }: Picture): Promise<void> {
  const page = await browser.newPage({ viewport: { width, height } });
  await page.setContent(
    `<link href="https://fonts.googleapis.com/css2?family=Archivo:wght@600&display=block" rel="stylesheet">
    <style>*{box-sizing:border-box;margin:0}body{font:600 28px Archivo;overflow:hidden}</style>${html}`,
    { waitUntil: "networkidle" },
  );
  await page.evaluate(() => document.fonts.ready);
  await page.screenshot({
    path: file,
    ...(file.endsWith(".jpg") ? { type: "jpeg", quality: 84 } : { omitBackground: true }),
  });
  await page.close();
}

const browser = await chromium.launch();
await Promise.all(PICTURES.map((picture) => render(browser, picture)));
await browser.close();
console.log(`${PICTURES.length} images`);
