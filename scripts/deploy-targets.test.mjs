import { expect, test } from "bun:test";
import { spawnSync } from "node:child_process";

const script = new URL("./deploy-changed-games.mjs", import.meta.url).pathname;

/** Lists what a run would deploy. `--dry-run` is always on, so nothing ships. */
function plan(...args) {
  const { status, stdout } = spawnSync("node", [script, "--dry-run", ...args], { encoding: "utf8" });
  const targets = [...stdout.matchAll(/^- (\S+) \(/gm)].map((match) => match[1]);
  const buildOnly = [...stdout.matchAll(/^Build only, not deployed: (\S+)/gm)].map((match) => match[1]);
  return { status, targets, buildOnly };
}

test("--only web deploys the website and nothing else", () => {
  expect(plan("--only", "web").targets).toEqual(["web"]);
  expect(plan("--all", "--only", "web").targets).toEqual(["web"]);
  // Works in a shallow checkout too, where there is no branch to compare with.
  expect(plan("--only", "web", "--base", "no-such-ref").targets).toEqual(["web"]);
});

test("--only web,lore deploys the website first, then the lore site, and no game", () => {
  expect(plan("--only", "web,lore").targets).toEqual(["web", "lore"]);
});

test("the game copied into the website is built first, but not deployed", () => {
  expect(plan("--only", "web").buildOnly).toEqual(["scourge-survivors"]);
  // A full release builds it anyway, and the lore site doesn't use it.
  expect(plan("--all").buildOnly).toEqual([]);
  expect(plan("--only", "lore").buildOnly).toEqual([]);
});

test("--all still deploys every game, the website and the lore site", () => {
  const { targets } = plan("--all");
  expect(targets).toContain("web");
  expect(targets).toContain("lore");
  expect(targets).toContain("rothulk");
  expect(targets.length).toBeGreaterThan(8);
});

test("a wrong or missing name stops the run instead of deploying something else", () => {
  for (const args of [["--only", "website"], ["--only", "web,lor"], ["--only", "web,"], ["--only"], ["--only=web"]]) {
    const { status, targets } = plan(...args);
    expect(status, args.join(" ")).toBe(1);
    expect(targets).toEqual([]);
  }
});
