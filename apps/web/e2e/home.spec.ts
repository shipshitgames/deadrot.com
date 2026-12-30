import { expect, type Page, test } from "@playwright/test";
import { SHOWCASE_GAMES } from "../lib/games/showcase";

/**
 * The homepage shows one game at a time and takes on its whole theme. These
 * tests hold the behaviour people rely on: the picker, links to a theme, the
 * slow rotation and what loads when.
 */
const rgb = (hex: string) =>
  `rgb(${[1, 3, 5].map((start) => Number.parseInt(hex.slice(start, start + 2), 16)).join(", ")})`;

const main = (page: Page) => page.locator("main");
const heroTitle = (page: Page) => page.locator("[data-hero]").getByRole("heading", { level: 2 });

async function ready(page: Page, path = "/") {
  await page.goto(path, { waitUntil: "domcontentloaded" });
  // React has attached its props to the picker, so it answers clicks and keys.
  await page.waitForFunction(() => {
    const radio = document.querySelector('input[name="game"]');
    return radio !== null && Object.keys(radio).some((key) => key.startsWith("__reactProps"));
  });
}

test("home is Deadrot's and opens on the first game", async ({ page }) => {
  await ready(page);
  await expect(page.getByRole("heading", { level: 1 })).toHaveText("Deadrot");
  await expect(page.getByRole("banner").getByRole("link", { name: "Deadrot home" })).toBeVisible();
  await expect(main(page)).toHaveAttribute("data-theme", "scourge-survivors");
  await expect(heroTitle(page)).toHaveCount(1);
  await expect(heroTitle(page).getByRole("img", { name: "Scourge Survivors" })).toBeVisible();
});

test("the picker themes the whole page and puts the game in the URL", async ({ page }) => {
  await ready(page);
  // The first game is already on, so it comes last.
  for (const { slug, title, theme } of [...SHOWCASE_GAMES.slice(1), SHOWCASE_GAMES[0]]) {
    await page.locator(`[data-pick="${slug}"]`).click();
    await expect(page.getByRole("radio", { name: title })).toBeChecked();
    await expect(main(page)).toHaveAttribute("data-theme", slug);
    await expect(heroTitle(page).getByRole("img", { name: title })).toBeVisible();
    await expect(page.locator("body")).toHaveCSS("background-color", rgb(theme.background));
    expect(new URL(page.url()).hash).toBe(`#${slug}`);
  }
});

test("the picker works from the keyboard", async ({ page }) => {
  await ready(page);
  await page.getByRole("radio", { name: "Scourge Survivors" }).focus();
  await page.keyboard.press("ArrowRight");
  await expect(page.getByRole("radio", { name: "Brawl" })).toBeFocused();
  await expect(main(page)).toHaveAttribute("data-theme", "brawl");
});

test("a link to a theme is right before the page hydrates", async ({ page }) => {
  await page.route("**/_next/static/**/*.js*", (route) => route.abort());
  await page.goto("/#warline", { waitUntil: "domcontentloaded" });
  await expect(main(page)).toHaveAttribute("data-theme", "warline");
  await expect(page.locator("body")).toHaveCSS("background-color", "rgb(10, 20, 40)");
  await expect(heroTitle(page).getByRole("img", { name: "Warline" })).toBeVisible();
});

test("a linked theme survives hydration without errors", async ({ page }) => {
  const errors: string[] = [];
  page.on("console", (message) => message.type() === "error" && errors.push(message.text()));
  await ready(page, "/#brawl");
  await expect(main(page)).toHaveAttribute("data-theme", "brawl");
  await expect(page.getByRole("radio", { name: "Brawl" })).toBeChecked();
  expect(errors).toEqual([]);
});

test.describe("rotation", () => {
  test("turns to the next game on its own", async ({ page }) => {
    await page.clock.install();
    await ready(page);
    await page.clock.runFor(8100);
    await expect(main(page)).toHaveAttribute("data-theme", "brawl");
    expect(new URL(page.url()).hash).toBe("");
  });

  test("stops for good after a key press", async ({ page }) => {
    await page.clock.install();
    await ready(page);
    await page.keyboard.press("Shift");
    await page.clock.runFor(30_000);
    await expect(main(page)).toHaveAttribute("data-theme", "scourge-survivors");
  });

  test("waits while the reader is further down the page", async ({ page }) => {
    await page.clock.install();
    await ready(page);
    await page.evaluate(() => window.scrollTo({ top: 1200, behavior: "instant" }));
    await page.clock.runFor(30_000);
    await expect(main(page)).toHaveAttribute("data-theme", "scourge-survivors");
  });

  test("never runs for people who prefer reduced motion", async ({ page }) => {
    await page.emulateMedia({ reducedMotion: "reduce" });
    await page.clock.install();
    await ready(page);
    await page.clock.runFor(30_000);
    await expect(main(page)).toHaveAttribute("data-theme", "scourge-survivors");
  });
});

test("a phone starts with one full-size cover, two fonts and no video", async ({ page }) => {
  await page.setViewportSize({ width: 390, height: 844 });
  const requests: string[] = [];
  page.on("request", (request) => requests.push(new URL(request.url()).pathname));
  await page.goto("/", { waitUntil: "load" });
  await page.waitForTimeout(1000);

  expect(requests.filter((path) => path.endsWith(".mp4"))).toEqual([]);
  expect(requests.filter((path) => /\/hero(-\d+)?\.webp$/.test(path))).toEqual([]);
  // Below the first screen the browser's own lazy loading decides, with files
  // sized for the layout. On the first screen: one cover, the rest thumbnails.
  const firstScreen = await page.evaluate(() =>
    [...document.images]
      .filter((image) => image.getBoundingClientRect().top < window.innerHeight)
      .map((image) => ({ eager: image.loading === "eager", src: image.currentSrc }))
      .filter(({ src }) => src.includes("/cover-")),
  );
  const eager = firstScreen.filter((image) => image.eager);
  expect(eager).toHaveLength(1);
  expect(eager[0]?.src).toContain("/showcase/scourge-survivors/");
  const thumbnails = firstScreen.filter(({ src }) => !src.includes("/scourge-survivors/"));
  expect(thumbnails).toHaveLength(7);
  for (const { src } of thumbnails) expect(src).toContain("/cover-320.webp");
  expect(requests.filter((path) => path.endsWith(".woff2"))).toHaveLength(2);
});

test("footage loads when the reader gets there, muted", async ({ page }) => {
  await ready(page, "/#brawl");
  const clip = page.locator('#play [data-for="brawl"] video');
  await clip.scrollIntoViewIfNeeded();
  await expect(clip).toHaveAttribute("src", "/assets/showcase/brawl/footage.mp4");
  await expect(clip).toHaveAttribute("poster", "/assets/showcase/brawl/footage-poster.webp");
  await expect(clip).toHaveJSProperty("muted", true);
});

test("a cover switches the page and returns to the top", async ({ page }) => {
  await ready(page);
  const cards = page.locator("#games").getByTestId("game-card");
  await expect(cards).toHaveCount(8);
  await expect(cards.filter({ hasText: "In development for iPhone" })).toHaveCount(3);
  await expect(cards.filter({ hasText: "iPhone prototype" })).toHaveCount(5);

  await page.locator('#games [data-game-slug="warline"] a').click();
  await expect(main(page)).toHaveAttribute("data-theme", "warline");
  await expect.poll(() => page.evaluate(() => window.scrollY)).toBe(0);
  await expect(page.getByRole("radio", { name: "Warline" })).toBeFocused();
  await expect(page.locator("[data-hero]").getByRole("link", { name: /game page/i })).toHaveAttribute(
    "href",
    /^\/games\/warline\/?$/,
  );
});

test("the world comes after the games", async ({ page }) => {
  await ready(page);
  await expect(page.locator("#releases")).toHaveCount(1);
  await expect(page.locator("#universe").getByRole("link", { name: "Read the story" })).toBeVisible();
  const sides = page.locator("#factions li a");
  await expect(sides).toHaveCount(4);
  for (const href of ["the-pyre", "the-wardens", "the-listeners", "scourge"]) {
    await expect(page.locator(`#factions a[href*="/${href}"]`)).toHaveCount(1);
  }
});

test("home sells nothing and links back to the studio", async ({ page }) => {
  await ready(page);
  await expect(page.getByLabel("Email address")).toHaveCount(0);
  await expect(page.locator('a[href^="/warline"]')).toHaveCount(0);
  await expect(page.locator('a[href^="/unlock"]')).toHaveCount(0);
  await expect(page.locator('footer a[href="https://shipshit.games"]').first()).toBeVisible();
});
