import { expect, test } from "@playwright/test";

/** Paths the studio site redirects here. They must keep answering. */
const INCOMING = ["/factions/the-pyre/", "/factions/the-wardens/", "/factions/the-listeners/", "/bestiary/scourge/"];

test("the world pages the studio site redirects to all answer", async ({ page }) => {
  for (const path of INCOMING) {
    const response = await page.goto(path, { waitUntil: "domcontentloaded" });
    expect(response?.status(), path).toBe(200);
    expect(new URL(page.url()).pathname).toBe(path);
  }
  await page.goto("/universe/#factions", { waitUntil: "domcontentloaded" });
  await expect(page.locator("#factions")).toBeInViewport();
});

test("faction pages show new art only, and none for the Listeners", async ({ page }) => {
  for (const [slug, pictures] of [
    ["the-pyre", 4],
    ["the-wardens", 2],
    ["the-listeners", 0],
  ] as const) {
    await page.goto(`/factions/${slug}`, { waitUntil: "domcontentloaded" });
    await expect(page.locator("main > section").first().locator("img")).toHaveCount(pictures);
    await expect(page.locator('main img[src*="/assets/games/"], main img[src*="/assets/entities/"]')).toHaveCount(0);
    await expect(page.getByRole("heading", { name: "The crest" })).toBeVisible();
  }
});

test("no world page shows the old sprites", async ({ page }) => {
  const paths = ["/universe", "/codex", "/bestiary/scourge", "/bestiary/quaver", "/characters/ranger"];
  for (const path of [...paths, "/characters/lane-gunner", "/builds", "/community", "/docs"]) {
    await page.goto(path, { waitUntil: "domcontentloaded" });
    const sources = await page
      .locator("main img")
      .evaluateAll((images) => images.map((image) => image.getAttribute("src")));
    expect(
      sources.filter((source) => !source?.includes("/assets/showcase/")),
      path,
    ).toEqual([]);
  }
});

test("no page scrolls sideways on a phone", async ({ page }) => {
  await page.setViewportSize({ width: 360, height: 800 });
  for (const path of [
    "/",
    "/games",
    "/games/scourge-survivors",
    "/games/pactfall",
    "/universe",
    "/factions/the-pyre",
    "/characters/warden-defense-pilot",
    "/bestiary/scourge-host-families",
    "/codex",
    "/builds",
    "/community",
    "/docs",
  ]) {
    await page.goto(path, { waitUntil: "domcontentloaded" });
    const overflow = await page.evaluate(
      () => document.documentElement.scrollWidth - document.documentElement.clientWidth,
    );
    expect(overflow, path).toBeLessThanOrEqual(0);
  }
});

test("the old logo and hero are gone from every page's frame", async ({ page }) => {
  for (const path of ["/", "/universe", "/docs"]) {
    await page.goto(path, { waitUntil: "domcontentloaded" });
    await expect(page.locator('img[src*="/assets/brand/"], img[src*="/universe/hero"]')).toHaveCount(0);
    await expect(page.locator('link[rel="icon"]')).toHaveAttribute("href", /\/icon\.png/);
  }
});
