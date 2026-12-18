import { expect, test } from "bun:test";
import chapter from "../../chapter";

type Action = Parameters<typeof chapter.resolve>[1];
function run(...steps: Action[]) {
  const { state } = chapter.start();
  return steps.map((step) => chapter.resolve(state, step)).at(-1)!;
}
test("a promise survives a clean escape", () => {
  const ending = run("answer", "promise", "quiet", "inspect", "drain", "test", "open");
  expect(ending.state.ending).toBe("Clear signal");
  expect(ending.lines.join(" ")).toContain("eli");
  expect(chapter.choices(ending.state)).toEqual({});
  expect(() => chapter.resolve(ending.state, "open")).toThrow();
});
test("an interrupted escape changes the identity check", () => {
  const check = run("locate", "promise", "run", "inspect", "drain", "test");
  expect(check.lines.join(" ")).toContain("open the gate");
  expect(chapter.resolve(check.state, "isolate").state.ending).toBe("Contained");
  expect(run("answer", "quiet", "power", "stairs", "open").state.ending).toBe("Breach");
});
test("diversion and pass avoid exposure", () => {
  const ending = run("answer", "quiet", "camera", "alarm", "badge", "stairs", "isolate");
  expect(ending.state.ending).toBe("Left behind");
  expect(ending.state.evidence).toContain("CAM 04");
});
test("blocked exits, hidden information and negation", () => {
  const { state } = run("answer", "quiet", "drain", "stairs");
  expect(state.phase).toBe("garage");
  expect(chapter.view(state)).not.toHaveProperty("wound");
  expect(chapter.interpret("don't take the badge", state)).toBeUndefined();
  expect(chapter.interpret("try the horn", state)).toBe("alarm");
});
