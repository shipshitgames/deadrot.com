# Model Routing

last_verified: 2026-12-23

Decided by Vincent on 2026-12-23 for game work. Replaces the 2026-12-18 rule
that gave Astra every Unreal change:

- **Claude Opus builds game mechanics and gameplay**: simulation, balance,
  controls, enemy behaviour, their tests, and the Unreal code that hosts them.
  It also plans, briefs Astra and checks the results.
- **GPT-6.3 Astra makes everything visual**: art direction, models, rigs,
  animation, materials, shaders, effects, HUD design and captures, in Unreal
  and Blender.

In T3 Code, hand visual work over with `delegate_task` (Codex, `gpt-6.3-astra`,
medium effort or higher; high for rigging, animation and multi-file work). If
Astra is unavailable, say so and stop; do not switch models.

This overrides the general Claude routing in `CLAUDE.md` for game work only.

## Scourge Survivors enemies

Ripper, Hound and Crown each get their own new body, skeleton and animation
clips, made by Astra in Blender. They stop sharing the single Scourge host mesh
bent by a shader.
