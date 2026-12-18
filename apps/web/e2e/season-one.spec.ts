import { expect, test } from "@playwright/test";

// E2E coverage for the historical game detail pages' Warline operation metadata.

test.describe("game detail operation metadata", () => {
  test("game detail page surfaces its Warline operation", async ({ page }) => {
    // next.config.mjs sets trailingSlash: true, so the canonical URL is /games/<slug>/.
    await page.goto("/games/scourge-survivors");

    const operation = page.getByTestId("warline-operation");
    await expect(operation).toBeVisible();
    await expect(operation).toContainText("Breach Purge");
  });
});
