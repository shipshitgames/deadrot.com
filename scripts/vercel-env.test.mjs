import { expect, test } from "bun:test";

import { commitRelease, releaseVariables } from "./lib/sentry-release.mjs";
import { dropSensitivePlaceholders, setVariables } from "./lib/vercel-env.mjs";

test("drops only variables that hold the Vercel placeholder", () => {
  const { source, dropped } = dropSensitivePlaceholders(
    ["# pulled", 'A="[SENSITIVE]"', "B=[SENSITIVE]", 'C="real"', 'D="see [SENSITIVE] docs"', "E=", ""].join("\n"),
  );
  expect(dropped).toEqual(["A", "B"]);
  expect(source).toBe(["# pulled", 'C="real"', 'D="see [SENSITIVE] docs"', "E=", ""].join("\n"));
});

test("the release name from the commit replaces the one stored in Vercel", () => {
  const release = commitRelease(import.meta.dir);
  expect(release).toMatch(/^deadrot@[0-9a-f]{12}$/);

  const pulled = [
    'SENTRY_RELEASE="deadrot@000000000000"',
    "NEXT_PUBLIC_DEADROT_RELEASE=deadrot@000000000000",
    'NEXT_PUBLIC_SENTRY_DSN="https://example.test/1"',
    "",
  ].join("\n");
  const source = setVariables(pulled, releaseVariables(release));

  expect(source).not.toContain("deadrot@000000000000");
  expect(source).toContain('NEXT_PUBLIC_SENTRY_DSN="https://example.test/1"\n');
  for (const name of ["SENTRY_RELEASE", "NEXT_PUBLIC_DEADROT_RELEASE", "VITE_DEADROT_RELEASE"]) {
    expect(source.split("\n").filter((line) => line.startsWith(`${name}=`))).toEqual([`${name}="${release}"`]);
  }
});
