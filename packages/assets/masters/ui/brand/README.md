# Deadrot Browser Icons

`favicon/` is the single source for the browser games' tab icons. Vite copies
that directory into each standalone game build through `publicDir`, while the
web hub has its own icons in `apps/web/app`. App `public/` folders do not own
tracked favicon copies, and the PNG favicon masters do not weaken the WebP
runtime-art policy.

- Source: the approved Deadrot mark (512 x 512), the same one as
  `../../../showcase/deadrot/mark.webp` and the web hub's icons.
- Tooling: each flat color traced to vector shapes, then rendered at every size.
- Notes: no new raster art was generated. The opaque icons use the site's
  near-black, `#0d0d0f`.
