import { expect, test } from "@playwright/test";
import { SHOWCASE_GAMES } from "../lib/games/showcase";

test("the gallery groups the games by how far along they are", async ({ page }) => {
  await page.goto("/games");
  await expect(page.getByRole("heading", { level: 1 })).toHaveText("All eight games");
  const group = (name: string) => page.getByRole("region", { name }).getByTestId("game-card");
  await expect(group("In development for iPhone")).toHaveCount(3);
  await expect(group("iPhone prototypes")).toHaveCount(5);
});

test("every game page has its own theme, title, share image and browser link", async ({ page }) => {
  for (const { slug, title } of SHOWCASE_GAMES) {
    const response = await page.goto(`/games/${slug}/`, { waitUntil: "domcontentloaded" });
    expect(response?.status()).toBe(200);
    await expect(page.locator("main")).toHaveAttribute("data-theme", slug);
    await expect(page.getByRole("heading", { level: 1, name: title })).toBeVisible();
    await expect(page.locator('meta[property="og:image"]')).toHaveAttribute(
      "content",
      new RegExp(`/assets/showcase/${slug}/share\\.jpg$`),
    );
    await expect(page.locator("#details").getByRole("link", { name: /early version/i })).toHaveAttribute(
      "href",
      `/${slug}/`,
    );
    // Old art, and other studios' games, stay off these pages.
    await expect(page.locator('main img[src*="/assets/games/"], main img[src*="/assets/entities/"]')).toHaveCount(0);
    await expect(page.locator("main")).not.toContainText(/doom|blizzard|vampire/i);
  }
});

test("a game page says what the game is in the war", async ({ page }) => {
  await page.goto("/games/scourge-survivors");
  const operation = page.getByTestId("warline-operation");
  await expect(operation).toBeVisible();
  await expect(operation).toContainText("Breach Purge");
  await expect(page.locator("#world").getByRole("link", { name: /The Pyre/ })).toHaveAttribute(
    "href",
    /^\/factions\/the-pyre\/?$/,
  );
});

test("scourge survivors shows its four fighters, each with a clip", async ({ page }) => {
  await page.goto("/games/scourge-survivors", { waitUntil: "domcontentloaded" });
  const fighters = page.locator("#fighters li");
  await expect(fighters.locator("h3")).toHaveText(["Ranger", "Bulwark", "Vector", "Patch"]);
  // Nothing loads until the reader gets there.
  await expect(fighters.locator("video[src]")).toHaveCount(0);
  await fighters.first().scrollIntoViewIfNeeded();
  await expect(fighters.first().locator("video")).toHaveAttribute(
    "src",
    "/assets/showcase/scourge-survivors/fighters/ranger.mp4",
  );
});

test("a clip is loaded before it is played, whichever observer fires first", async ({ page }) => {
  // Loading after play() cancels the play, which left clips standing still.
  await page.addInitScript(() => {
    // Hold back the observer that loads early, so the one that plays goes first.
    const Observer = window.IntersectionObserver;
    window.IntersectionObserver = class extends Observer {
      constructor(callback: IntersectionObserverCallback, options?: IntersectionObserverInit) {
        const isLoader = options?.rootMargin === "400px 0px";
        super(
          (entries, observer) =>
            isLoader ? void setTimeout(() => callback(entries, observer), 500) : callback(entries, observer),
          options,
        );
      }
    };
    const play = HTMLMediaElement.prototype.play;
    HTMLMediaElement.prototype.play = function () {
      const { played = "" } = document.documentElement.dataset;
      document.documentElement.dataset.played = played + (this.hasAttribute("src") ? "y" : "n");
      return play.call(this);
    };
  });
  await page.goto("/games/scourge-survivors", { waitUntil: "load" });
  await page
    .locator("main video")
    .first()
    .evaluate((clip) => clip.scrollIntoView({ block: "center" }));
  await expect(page.locator("html")).toHaveAttribute("data-played", /^y+$/);
});

test("a game without a clip goes straight from the top to its details", async ({ page }) => {
  await page.goto("/games/deadlane", { waitUntil: "domcontentloaded" });
  await expect(page.locator("#details")).toBeVisible();
  await expect(page.locator("#play")).toHaveCount(0);
});
