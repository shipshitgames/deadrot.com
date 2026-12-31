# Lore

`content/` is the canon of Deadrot: an Obsidian vault and the source of truth for
every game and for the story on <https://deadrot.com/lore/>. The tests in `tests/`
keep it consistent (`bun run test:unit`).

There is no lore site any more. `vercel.json` sends every address of
`lore.deadrot.com` to its page on deadrot.com, or to `/lore/` when it has none.
Vercel needs a page to deploy, so `index.html` is there, but the redirects come
first and nobody sees it. Publish changes with the Release workflow, `site: web+lore`.
