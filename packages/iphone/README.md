# Dead Rot iPhone games

Each game has an independent Unreal 5.9 project in its own game directory. The seven field prototypes use a 1000 × 500 landscape playfield. Field.h defines the drawing and touch interfaces. Phone.h adapts them to Unreal, advances the simulation at 60 Hz and saves the best score inside the app. Each game owns its rules and drawing code in its own Game.h.

| Project | Bundle ID | Prototype goal |
| --- | --- | --- |
| Redline | com.deadrot.redline | Jump over barriers and roll under gates for distance. |
| Deadlane | com.deadrot.deadlane | Hold five waves with eight upgradable tower sites. |
| Starblight | com.deadrot.starblight | Dodge orbital fire and destroy the carrier. |
| Rothulk | com.deadrot.rothulk | Cross the decks, stomp parasites and reach the core. |
| Pactfall | com.deadrot.pactfall | Time a burst behind your troops to destroy the opposing keep. |
| Brawl | com.deadrot.brawl | Guard and counterattack in a timed duel. |
| Warline | com.deadrot.warline | Invest in mills, raise armies and secure six districts in fifteen turns. |

[Scourge Survivors](../../apps/games/scourge-survivors/Unreal/README.md) has its own rendering, input, tests and packaging tools. Its bundle ID is com.deadrot.scourgesurvivors.

## Verification

Run the following from the repository root on a Mac with Xcode and the Unreal iOS target installed. Set UE to the engine installation root if using a custom location.

```sh
bash packages/iphone/check.sh
bash packages/iphone/build.sh Redline Deadlane
bash packages/iphone/build.sh
```

The first command exercises the seven simulations with synthetic input. The second builds the two named unsigned iOS development executables. The last builds all seven in sequence. See Saved/ios.log inside each project for compiler output. To preview a game, open its project in the Unreal editor and play the Entry map with mouse input in landscape.

These builds use simple Canvas graphics, local opponents and local scores. Warline runs a standalone tactical scenario. No client submits operations to the persistent front. The development build check does not cook content, sign apps or upload to TestFlight. Device acceptance still requires a packaged build, launch, touch play through a round, suspend and resume, score persistence after restart, frame pacing and thermal checks.
