const pageTitle = (html) => html.match(/<title>([^<]*)<\/title>/)?.[1].trim();
const pageScript = (html) => html.match(/<script[^>]*\ssrc="([^"]+)"/)?.[1];

/** Returns why the page at `url` is not the game in `expected` (its index.html), or null. */
export async function findPageProblem({ url, expected, get }) {
  const page = await get(url);
  if (!page.ok) return `${url} answered ${page.status}`;
  const html = await page.text();

  const want = pageTitle(expected);
  const got = pageTitle(html);
  if (!want || got !== want) return `${url} is titled "${got}", expected "${want}"`;

  const src = pageScript(html);
  if (!src) return `${url} has no script`;
  const script = await get(new URL(src, page.url || url).href);
  if (!script.ok) return `${url} script answered ${script.status}`;
  if (!script.headers.get("content-type")?.includes("javascript")) return `${url} script is not JavaScript`;
  return null;
}
