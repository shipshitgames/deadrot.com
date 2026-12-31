import { expect, test } from "@playwright/test";

/** Paths the studio site redirects here. They must keep answering. */
const INCOMING = ["/factions/the-pyre/", "/factions/the-wardens/", "/factions/the-listeners/", "/bestiary/scourge/"];

test("the world pages the studio site redirects to all answer", async ({ page }) => {
  for (const path of INCOMING) {
    const response = await page.goto(path, { waitUntil: "domcontentloaded" });
    expect(response?.status(), path).toBe(200);
    expect(new URL(page.url()).pathname).toBe(path);
  }
  for (const section of ["factions", "bestiary"]) {
    await page.goto(`/universe/#${section}`, { waitUntil: "domcontentloaded" });
    await expect(page).toHaveURL(new RegExp(`/lore/#${section}$`));
    await expect(page.locator(`#${section}`)).toBeInViewport();
    await page.goto("about:blank");
  }
});

test("the lore page leads to the codex and ends with the iPhone app", async ({ page }) => {
  await page.goto("/lore");
  await expect(page.getByRole("main").getByRole("link", { name: "Codex", exact: true })).toBeVisible();
  const app = page.locator("main > section").last();
  await expect(app.getByRole("heading", { name: "Deadrot Stories" })).toBeVisible();
  await expect(app.getByRole("link", { name: "Join the newsletter" })).toHaveAttribute("href", /#newsletter$/);
  // The app is not out, so nothing may offer a download yet.
  await expect(app.getByRole("link", { name: /App Store/ })).toHaveCount(0);
});

test("the docs don't preload a game as if it were a page of this site", async ({ page }) => {
  const preloads: string[] = [];
  page.on("request", (request) => {
    if (request.url().includes("/warline/")) preloads.push(request.url());
  });
  await page.goto("/docs");
  const link = page.getByRole("main").locator('a[href="/warline/"]').first();
  await link.scrollIntoViewIfNeeded();
  await link.hover();
  await page.waitForTimeout(500);
  expect(preloads).toEqual([]);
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
  const paths = ["/lore", "/codex", "/bestiary/scourge", "/bestiary/quaver", "/characters/ranger"];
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
    "/lore",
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
  for (const path of ["/", "/lore", "/docs"]) {
    await page.goto(path, { waitUntil: "domcontentloaded" });
    await expect(page.locator('img[src*="/assets/brand/"], img[src*="/universe/hero"]')).toHaveCount(0);
    await expect(page.locator('link[rel="icon"]')).toHaveAttribute("href", /\/icon\.png/);
  }
});
