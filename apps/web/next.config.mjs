/** @type {import('next').NextConfig} */
// Path-based game hosting: deadrot.com/<slug>/ serves each game under one origin.
// trailingSlash:true normalizes /<slug> -> /<slug>/ consistently (no redirect loop) so the
// games' relative Vite base ("./") resolves assets under the subpath.
//
// slug -> prod deploy URL and slug -> local Vite dev port both come from the single
// source of truth in @deadrot/catalog (which also drives the e2e harness, the
// Warline lobby, and the hub content layer). Add/retire a game there, not here.
import { gameDeploys as GAME_DEPLOYS, gameDevPorts as GAME_DEV_PORTS } from "@deadrot/catalog";
import { withSentryConfig } from "@sentry/nextjs";

import { reportSentryUploadFailure } from "../../scripts/lib/sentry-upload-report.mjs";

// In `next dev` we send /<slug>/ to the local Vite dev servers so the hub reflects
// your working tree instead of the stale prod deploy. We REDIRECT (302) rather than
// rewrite/proxy: Vite's dev server emits absolute asset paths (/@vite/client,
// /src/main.tsx) that only resolve at the game's own origin — a subpath proxy of a
// dev server 404s. Bouncing the browser to localhost:<port> lands it where those
// paths work, and matches how Warline already navigates the dev fleet by port.
// Prod stays a same-origin rewrite-proxy to the built (relative-base) deploys.
// Set DEADROT_PROXY_PROD=1 to force the prod deploys in dev (hub-only iteration with
// the game servers down).
const useLocalGames = process.env.NODE_ENV !== "production" && process.env.DEADROT_PROXY_PROD !== "1";

const configuredAssetOrigin = process.env.NEXT_PUBLIC_DEADROT_ASSET_ORIGIN?.trim();
const assetRemotePatterns = [];
if (configuredAssetOrigin?.startsWith("http://") || configuredAssetOrigin?.startsWith("https://")) {
  const assetOrigin = new URL(configuredAssetOrigin);
  assetRemotePatterns.push({
    protocol: assetOrigin.protocol.slice(0, -1),
    hostname: assetOrigin.hostname,
    port: assetOrigin.port,
    pathname: `${assetOrigin.pathname.replace(/\/+$/, "") || ""}/**`,
  });
}

const nextConfig = {
  reactStrictMode: true,
  trailingSlash: true,
  // The lore data layer (@shipshitgames/assets/lore) ships as workspace TS source.
  transpilePackages: ["@shipshitgames/assets"],
  images: {
    // The game art is prepared in a few widths, so no image service runs. The
    // widths below are the ones on disk (lib/games/art.ts).
    loader: "custom",
    loaderFile: "./lib/games/image-loader.ts",
    deviceSizes: [640, 1032, 1280, 1664],
    imageSizes: [320, 480],
    remotePatterns: assetRemotePatterns,
  },
  async rewrites() {
    if (useLocalGames) return [];
    return Object.entries(GAME_DEPLOYS).flatMap(([slug, url]) => [
      { source: `/${slug}`, destination: `${url}/` },
      { source: `/${slug}/`, destination: `${url}/` },
      { source: `/${slug}/:path*`, destination: `${url}/:path*` },
    ]);
  },
  async redirects() {
    // The store is gone; old purchase links land on the home page.
    const retired = [
      { source: "/unlock/:path*", destination: "/", permanent: true },
      // Browsers keep the #factions and #bestiary part. Temporary while /lore/ is new.
      { source: "/universe", destination: "/lore/", permanent: false },
    ];
    if (!useLocalGames) return retired;
    const localGames = Object.keys(GAME_DEPLOYS).flatMap((slug) => {
      const url = `http://localhost:${GAME_DEV_PORTS[slug]}`;
      return [
        { source: `/${slug}`, destination: `${url}/`, permanent: false },
        { source: `/${slug}/`, destination: `${url}/`, permanent: false },
        { source: `/${slug}/:path*`, destination: `${url}/:path*`, permanent: false },
      ];
    });
    return [...retired, ...localGames];
  },
};

export default withSentryConfig(nextConfig, {
  authToken: process.env.SENTRY_AUTH_TOKEN,
  org: process.env.SENTRY_ORG ?? "shipshitgames",
  project: process.env.SENTRY_PROJECT ?? "deadrot-web",
  silent: !process.env.CI,
  telemetry: false,
  widenClientFileUpload: true,
  // A failed upload doesn't stop the build, so show it in the run summary.
  errorHandler: (error) => reportSentryUploadFailure("web", error.message),
});
