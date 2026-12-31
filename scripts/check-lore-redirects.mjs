// Confirms the closed lore site sends every address to its page on deadrot.com, and
// that each of those pages answers. Run after a release that includes the lore site.
import { readFileSync } from "node:fs";

const LORE = "https://lore.deadrot.com";
const ATTEMPTS = 5;
const RETRY_MS = 5_000;

const { redirects } = JSON.parse(readFileSync(new URL("../apps/lore/vercel.json", import.meta.url), "utf8"));
const checks = redirects.map(({ source, destination }) => ({
  path: source === "/(.*)" ? "/any-other-page" : source,
  destination,
}));
checks.push({ path: "/", destination: redirects.at(-1).destination });

async function findProblem({ path, destination }) {
  const options = { signal: AbortSignal.timeout(30_000) };
  const response = await fetch(LORE + path, { ...options, redirect: "manual" });
  const location = response.headers.get("location");
  if (location !== destination) return `${response.status} to ${location}, expected ${destination}`;
  const page = await fetch(destination, options);
  return page.ok ? null : `${destination} answers ${page.status}`;
}

async function check(item) {
  let problem;
  for (let attempt = 1; attempt <= ATTEMPTS; attempt += 1) {
    problem = await findProblem(item).catch((error) => error.message);
    if (!problem) return null;
    if (attempt < ATTEMPTS) await new Promise((resolve) => setTimeout(resolve, RETRY_MS));
  }
  return `${item.path}: ${problem}`;
}

const problems = (await Promise.all(checks.map(check))).filter(Boolean);
for (const problem of problems) console.error(problem);
console.log(`${checks.length - problems.length} of ${checks.length} lore addresses redirect correctly.`);
if (problems.length) process.exitCode = 1;
