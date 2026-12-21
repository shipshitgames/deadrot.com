import { expect, test } from "bun:test";

import { findPageProblem } from "./lib/live-game-page.mjs";

const url = "https://hub.test/brawl/";
const html = (title) => `<title>${title}</title><script type="module" src="./assets/index.js"></script>`;
const js = () => new Response("", { headers: { "content-type": "application/javascript" } });
const check = (page, script = js()) =>
  findPageProblem({
    url,
    expected: html("Brawl - DEADROT"),
    get: async (target) => (target === url ? page : target === `${url}assets/index.js` ? script : null),
  });

test("accepts our own page with a working script", async () => {
  expect(await check(new Response(html("Brawl - DEADROT")))).toBeNull();
});

test("rejects another site's page that answers 200", async () => {
  expect(await check(new Response(html("Someone else")))).toContain('titled "Someone else"');
});

test("rejects error pages and broken scripts", async () => {
  expect(await check(new Response("", { status: 500 }))).toContain("answered 500");
  expect(await check(new Response(html("Brawl - DEADROT")), new Response("", { status: 404 }))).toContain(
    "script answered 404",
  );
  const fallback = new Response("<html>", { headers: { "content-type": "text/html" } });
  expect(await check(new Response(html("Brawl - DEADROT")), fallback)).toContain("not JavaScript");
});
