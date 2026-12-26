import { expect, test } from "@playwright/test";

// Smoke coverage for the Deadrot homepage. Runs under both
// the web:desktop and web:mobile projects (playwright.config.ts).

test.describe("home download-only landing surface", () => {
  test("home frames Deadrot as download-only mobile releases without browser paywalls", async ({ page }) => {
    await page.goto("/");

    const releases = page.locator("#releases");
    await expect(releases).toBeVisible();
    await expect(releases).toContainText(/download-only mobile games/i);
    await expect(releases).toContainText(/2027/i);

    await expect(page.locator("#universe")).toBeVisible();
    await expect(page.locator("#factions")).toBeVisible();
    await expect(page.getByRole("link", { name: "See mobile releases" })).toHaveAttribute("href", "#releases");
    await expect(page.getByLabel("Email address")).toHaveCount(0);

    await expect(page.locator('a[href^="/warline"]')).toHaveCount(0);
    await expect(page.locator('a[href^="/unlock"]')).toHaveCount(0);
    await expect(page.locator('footer a[href="https://shipshit.games"]').first()).toBeVisible();
  });
});
