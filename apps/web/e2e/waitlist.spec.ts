import { expect, test } from "@playwright/test";

// Smoke coverage for the Deadrot homepage and waitlist signup. Runs under both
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
    await expect(page.locator("#waitlist")).toBeVisible();

    await expect(page.locator('a[href^="/warline"]')).toHaveCount(0);
    await expect(page.locator('a[href^="/unlock"]')).toHaveCount(0);
    await expect(page.locator('footer a[href="https://shipshit.games"]').first()).toBeVisible();
  });
});

test.describe("waitlist signup", () => {
  test("a visitor can join the waitlist from the homepage", async ({ page }) => {
    await page.goto("/");

    const email = page.getByLabel("Email address");
    await email.scrollIntoViewIfNeeded();
    await email.fill("survivor@deadrot.com");

    await page.getByRole("button", { name: "Join the waitlist" }).click();

    // The form swaps itself for a polite live-region confirmation on success.
    const status = page.getByRole("status");
    await expect(status).toBeVisible();
    await expect(status).toContainText(/on the list/i);
  });

  test("an invalid email is rejected client-side (native validation blocks submit)", async ({ page }) => {
    await page.goto("/");

    const email = page.getByLabel("Email address");
    await email.scrollIntoViewIfNeeded();
    await email.fill("not-an-email");
    await page.getByRole("button", { name: "Join the waitlist" }).click();

    // type=email + required => the browser blocks the submit; no success banner.
    await expect(page.getByRole("status")).toHaveCount(0);
    const valid = await email.evaluate((el) => (el as HTMLInputElement).checkValidity());
    expect(valid).toBe(false);
  });
});
