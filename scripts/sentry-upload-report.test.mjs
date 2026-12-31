import { afterEach, beforeEach, expect, spyOn, test } from "bun:test";
import { mkdtempSync, readFileSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import path from "node:path";

import { reportSentryUploadFailure } from "./lib/sentry-upload-report.mjs";

let folder;
let warn;
beforeEach(() => {
  folder = mkdtempSync(path.join(tmpdir(), "sentry-report-"));
  warn = spyOn(console, "warn").mockImplementation(() => {});
});
afterEach(() => {
  warn.mockRestore();
  rmSync(folder, { recursive: true, force: true });
});

test("a failed upload shows as an annotation and in the run summary, one line per app", () => {
  const summary = path.join(folder, "summary.md");
  const env = { GITHUB_STEP_SUMMARY: summary };
  reportSentryUploadFailure("brawl", "the upload exited with status 30", env);
  reportSentryUploadFailure(
    "web",
    "Command failed: sentry-cli releases new\n  sentry reported an error: Invalid token (http status: 401)\n\nmore",
    env,
  );

  const lines = readFileSync(summary, "utf8").trim().split("\n");
  expect(lines).toHaveLength(2);
  expect(lines[0]).toContain("brawl");
  expect(lines[1]).toContain("Invalid token (http status: 401)");
  // GitHub only reads an annotation at the start of a single line.
  for (const [message] of warn.mock.calls) expect(message).toMatch(/^::warning title=[^\n]+$/);
});

test("outside GitHub Actions it only warns", () => {
  reportSentryUploadFailure("web", "", {});
  expect(warn).toHaveBeenCalledTimes(1);
});
