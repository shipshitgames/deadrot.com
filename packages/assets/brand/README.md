# Deadrot Brand Runtime Assets

These are the canonical package-backed Deadrot marks used by the web app and
asset CDN.

`../masters/ui/brand/favicon/` is the single source for favicon outputs. Vite
copies that directory into each standalone game build through `publicDir`,
while the web hub has its own icons in `apps/web/app`. App `public/` folders do
not own tracked favicon copies, and the PNG favicon masters do not weaken the
WebP runtime-art policy.

## 2026-06-24 - alpha fringe cleanup

- Issue: `deadrot.com#289`.
- Files: `wordmark.webp`, `title.webp`, `mark.webp`.
- Source: existing committed runtime brand art.
- Tooling: deterministic local cleanup with `dwebp`,
  `scripts/fix-brand-alpha-fringe.mjs`, and `cwebp` with `-alpha_q 100`.
- Notes: no new raster art was generated. Dark lossy-alpha matte pixels on
  transparent edges were rematted from nearby opaque subject colors, then the
  marks were re-encoded as high-quality alpha WebP.

## 2026-12-31 - new mark in the favicon set

- Files: `../masters/ui/brand/favicon/*`, and the Deadrot Stories app icon.
- Source: the approved Deadrot mark (512 x 512), the same one as
  `../showcase/deadrot/mark.webp` and the web hub's icons.
- Tooling: each flat color traced to vector shapes, then rendered at every size.
- Notes: no new raster art was generated. The opaque icons use the site's
  near-black, `#0d0d0f`. `mark.webp` and `wordmark.webp` here still show the old
  emblem; no app uses them.
