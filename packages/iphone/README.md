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

## Shipping builds

Run `bash packages/iphone/testflight.sh check` to check all eight Unreal project identifiers and versions offline. Set `APPLE_TEAM_ID` and configure Xcode signing for that team. Prepare the Scourge editor assets first when targeting Scourge Survivors. Use the game directory names as arguments.

```sh
bash packages/iphone/testflight.sh archive brawl scourge-survivors
bash packages/iphone/testflight.sh export brawl
bash packages/iphone/testflight.sh upload brawl
```

Archive builds Shipping into each project's Saved/Archives directory. Move an existing archive before rebuilding. Export produces a local IPA. Upload exports again, resolves the exact bundle ID using authenticated asc, uploads and waits for processing without assigning tester groups. Create the app record first and use a new build number for each upload. The script preserves the archive's version and build number.

## Game identity and menu checks

Open the game folder as its own T3 project. Set its favicon to `Unreal/Build/IOS/Resources/Assets.xcassets/AppIcon.appiconset/Icon1024.png`. The PNG beside each Unreal project is the project browser thumbnail. The seven field games also stage their iOS launch graphic as a packaged resource for the in-game menu. Brawl uses the Trucebreaker arena because the original web menu shares Pactfall artwork.

For each field game, check the following in landscape.

1. Launch with a fresh save. Check the game name, goal, action button and input hint. Tapping the background should leave the menu open.
2. Start a round and tap the pause bars. Verify the round stops and Resume preserves the current state.
3. Return to the main menu and start again. Verify a fresh round begins.
4. Finish a round. Check the score, retry and return actions, then relaunch and verify the best score persists.
