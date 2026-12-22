# Claude Instructions

Read `AGENTS.md` first. This file exists so Claude Code uses the same project
rules as Codex, Cursor, and other agents.

Durable project memory lives in `.agents/memory/`. Keep repo-boundary facts
there, especially `.agents/memory/repo-boundary.md`.

Update this file only when Claude-specific bootstrapping changes.

## Claude model routing

- Unreal Engine and Blender work: Claude Opus orchestrates, GPT-6.3 Astra makes
  every change. See `.agents/memory/model-routing.md`.
- All other model routing follows the agent's global configuration.
