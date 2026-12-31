import { appendFileSync } from "node:fs";

// Sentry must never block a release, so a failed source-map upload leaves the run green.
// This puts the failure where people look: an annotation and a line in the run summary.
export function reportSentryUploadFailure(app, reason, env = process.env) {
  const detail = shortReason(reason);
  console.warn(`::warning title=Sentry upload failed: ${app}::${detail}. The deploy continued.`);
  if (env.GITHUB_STEP_SUMMARY) {
    appendFileSync(
      env.GITHUB_STEP_SUMMARY,
      `- ⚠️ **Sentry source maps for ${app} were not uploaded:** ${detail}. The deploy continued.\n`,
    );
  }
}

// sentry-cli wraps the cause in a long command dump; keep the line that names it.
function shortReason(reason) {
  const lines = String(reason)
    .split("\n")
    .map((line) => line.trim())
    .filter(Boolean);
  const cause = lines.find((line) => /http status|unauthorized/i.test(line)) ?? lines[0] ?? "unknown error";
  return cause.slice(0, 200).replace(/\.$/, "");
}
