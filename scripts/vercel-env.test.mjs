import { expect, test } from "bun:test";

import { dropSensitivePlaceholders } from "./lib/vercel-env.mjs";

test("drops only variables that hold the Vercel placeholder", () => {
  const { source, dropped } = dropSensitivePlaceholders(
    ["# pulled", 'A="[SENSITIVE]"', "B=[SENSITIVE]", 'C="real"', 'D="see [SENSITIVE] docs"', "E=", ""].join("\n"),
  );
  expect(dropped).toEqual(["A", "B"]);
  expect(source).toBe(["# pulled", 'C="real"', 'D="see [SENSITIVE] docs"', "E=", ""].join("\n"));
});
