import chapter from "../chapter";
import { play, project, start } from "./Generated/engine";

// JavaScriptCore lacks the browser structuredClone API. Chapter saves are JSON values.
globalThis.structuredClone ??= (value) => JSON.parse(JSON.stringify(value));
Object.assign(globalThis, {
  async turn(saved: string, text: string, finish: (result: string) => void) {
    try {
      const previous = saved ? JSON.parse(saved) : start(chapter);
      const session = text ? await play(chapter, previous, text) : previous;
      finish(JSON.stringify({ save: JSON.stringify(session), ...project(chapter, session) }));
    } catch {
      finish("");
    }
  },
});
