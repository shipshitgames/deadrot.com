import { expect, test } from "bun:test";
import { readdirSync } from "node:fs";
import robots from "@/app/robots";
import sitemap from "@/app/sitemap";
import { SITE_URL } from "@/lib/social";

const urls = sitemap().map((entry) => entry.url);

/** Pages that are not for search results. */
const UNLISTED = ["/sign-in/", "/sign-up/"];

test("the sitemap lists every page of the site once, with its trailing slash", () => {
  const app = new URL("../../app/", import.meta.url);
  const routes = readdirSync(app, { recursive: true })
    .map(String)
    .filter((file) => file === "page.tsx" || file.endsWith("/page.tsx"))
    .map((file) => `/${file.slice(0, -"page.tsx".length)}`.replace(/\[\[.*$/, ""))
    .filter((route) => !UNLISTED.includes(route));

  for (const route of routes) {
    const [folder, slug] = route.split("[");
    const matches = urls.filter((url) =>
      slug ? url.startsWith(`${SITE_URL}${folder}`) : url === `${SITE_URL}${route}`,
    );
    expect(matches.length, route).toBeGreaterThan(0);
  }
  expect(new Set(urls).size).toBe(urls.length);
  expect(urls.every((url) => url.endsWith("/"))).toBe(true);
});

test("robots.txt allows the site and names the sitemap", () => {
  expect(robots()).toEqual({ rules: { userAgent: "*", allow: "/" }, sitemap: "https://deadrot.com/sitemap.xml" });
});
