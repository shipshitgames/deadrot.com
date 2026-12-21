// Confirms every game page on the live hub serves our own build. A Vercel address that
// belongs to another account still answers 200, so this compares the page title with the
// game's index.html and loads the page's script.
import { readFileSync } from "node:fs";
import { fileURLToPath } from "node:url";

import { GAME_APPS, gameRoute } from "../packages/catalog/index.js";
import { findPageProblem } from "./lib/live-game-page.mjs";

const HUB = "https://deadrot.com";
const ATTEMPTS = 5;
const RETRY_MS = 5_000;

const get = (url) => fetch(url, { signal: AbortSignal.timeout(30_000) });

async function checkGame(slug) {
  const expected = readFileSync(fileURLToPath(new URL(`../apps/games/${slug}/index.html`, import.meta.url)), "utf8");
  let problem;
  for (let attempt = 1; attempt <= ATTEMPTS; attempt += 1) {
    try {
      problem = await findPageProblem({ url: `${HUB}${gameRoute(slug)}`, expected, get });
    } catch (error) {
      problem = error.message;
    }
    if (!problem) return null;
    if (attempt < ATTEMPTS) await new Promise((resolve) => setTimeout(resolve, RETRY_MS));
  }
  return problem;
}

const results = await Promise.all(GAME_APPS.map(async ({ slug }) => ({ slug, problem: await checkGame(slug) })));
for (const { slug, problem } of results) console.log(`${slug}: ${problem ?? "OK"}`);
if (results.some(({ problem }) => problem)) process.exitCode = 1;
