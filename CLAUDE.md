# Claude Instructions

Read `AGENTS.md` first. This file exists so Claude Code uses the same project
rules as Codex, Cursor, and other agents.

Durable project memory lives in `.agents/memory/`. Keep repo-boundary facts
there, especially `.agents/memory/repo-boundary.md`.

Update this file only when Claude-specific bootstrapping changes.

## Claude model routing

- Game work: Claude Opus builds mechanics and gameplay, GPT-6.3 Astra makes
  everything visual. See `.agents/memory/model-routing.md`.
- All other model routing follows the agent's global configuration.
