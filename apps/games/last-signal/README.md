# Last Signal • First Contact

A private mobile playtest. Mara and the garage story are provisional. Build with Bun from the Deadrot root, then use the studio narrative runner from a checkout containing the narrative subpath.

```sh
bun run --cwd apps/games/last-signal build
bun run --cwd apps/games/last-signal test:unit
bun "$STUDIO/packages/engine/src/narrative/serve.ts" "$PWD/apps/games/last-signal" "$SAVE_PATH"
```

Set STUDIO to the studio checkout and SAVE_PATH to a writable SQLite file outside the repository. Open the printed address. Vite alone cannot serve the private chapter. Messages and evidence persist in the runner, with the save ID in browser storage. Restart from Evidence.

Tap replies or type a request. The game recognizes a limited set of actions. The runner can optionally classify paraphrases and render a reconstruction from Evidence at the gate. The default surveillance illustration works offline from providers. The reconstruction is decorative and never affects the ending. See the narrative runner README for provider configuration and privacy limits.
