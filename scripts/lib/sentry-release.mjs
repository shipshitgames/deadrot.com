import { execFileSync } from "node:child_process";

// One release name for the uploaded source maps and for the errors each app reports.
export function commitRelease(cwd) {
  const sha = execFileSync("git", ["rev-parse", "--short=12", "HEAD"], {
    cwd,
    encoding: "utf8",
    stdio: ["ignore", "pipe", "ignore"],
  }).trim();
  return `deadrot@${sha}`;
}

// Every variable the website, the games and the Sentry tools read the name from.
export function releaseVariables(release) {
  return { SENTRY_RELEASE: release, NEXT_PUBLIC_DEADROT_RELEASE: release, VITE_DEADROT_RELEASE: release };
}
