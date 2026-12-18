# Model Routing

last_verified: 2026-12-18

Decided by Vincent on 2026-12-18 for Unreal and Blender work:

- **Claude Opus 5.5 orchestrates the thread.** It plans, writes the briefs,
  checks the results and reports back.
- **GPT-6.3 Astra makes every Unreal Engine update.** This covers C++,
  shaders, materials, the in-game HUD, imports, builds and captures. Small fixes
  are included. The Unreal games live in their own repositories, not here.
- **Astra also makes everything built in Blender**: models, rigs and animation
  clips.

In T3 Code, hand this work over with `delegate_task` (Codex, `gpt-6.3-astra`,
medium effort or higher; high for rigging, animation and multi-file work). If
Astra is unavailable, say so and stop; do not switch models.

This overrides the general Claude routing in `CLAUDE.md` for Unreal and Blender
work only.

## Scourge Survivors enemies

Ripper, Hound and Crown each get their own new body, skeleton and animation
clips, made by Astra in Blender. They stop sharing the single Scourge host mesh
bent by a shader.
