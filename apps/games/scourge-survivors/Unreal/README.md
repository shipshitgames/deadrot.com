# Scourge Survivors for iPhone

Ashgate is a short, offline first-person arena prototype. Play the Pyre Ranger, survive two timed waves, then defeat the Breach Boss. The first boss arrives after 30 seconds of active play. A full multi-room run, production models, audio, account sync, purchases and Warline integration are outside this prototype.

Drag with the left thumb to move and the right thumb to aim horizontally and vertically. Auto casting is on by default for touch. In manual mode, hold CAST to attack. Tap the sun to cast Nova. At each level, choose damage, attack speed or a heal that also restores Nova. The upper right button pauses the run. Returning from the background requires a tap to resume. The best elimination count is local.

The long west ramp and short east ramp lead to the gallery. Follow the paired chevrons up, or run between the marked ends of the front rail to drop back into the furnace loop. The opening under the gallery stays clear. Nova spreads horizontally from your current height, including across the open drop.

Holding high ground draws a west rush, then a rush from both sides. Lit gateposts and chevrons mark each entrance. The HUD names each gate and points toward it relative to your view. A down arrow means behind you. Rush Hounds glow orange. Reduced motion keeps the warning lights steady.

### Pyre glove and comfort settings

Click or tap the rows on the title or pause screen to cycle casting mode, look speed, brightness and motion. On desktop, keys 1–4 also cycle the four settings in order. During the upgrade draft, 1–3 choose an augment. Unreal saves the choices on the device. Reduced motion removes walking bob and upgrade spirals, softens the damage tint and reduces glove movement.

The glove curls and reopens when you choose an augment. Ember Core adds an orange mark, Overdrive a blue one and Field Patch a gold one. The crest on the back of the hand grows with the first three upgrades. A new run clears the marks and keeps your settings.

## Play on Mac

With the editor build below installed, double-click **Play Scourge.command** in Finder or run `Tools/unreal.sh play`. This opens the game in a standalone Unreal window. It uses the same fixed-step simulation as iPhone. The first launch can take extra time to compile materials.

| Action | Control |
| --- | --- |
| Start, resume or retry | Return or click the button |
| Move and strafe | W A S D |
| Look around | Move the mouse on both axes |
| Cast | Left click or hold. Select Auto in Settings for automatic casting. |
| Cast Nova | Space or right click |
| Choose an upgrade | 1, 2, 3 or click a card |
| Pause and release the cursor | Escape |
| Quit | Command-Q |

## Unreal Engine 5.9

Install the iOS target module, Xcode and Metal tools. Fetch the Scourge Host master under `packages/assets/models/scourge-host` with Git LFS. Run the following from the directory containing Scourge.uproject. Set UE if you installed the engine outside the Epic launcher default.

```sh
export DEVELOPER_DIR=/Applications/Xcode.app/Contents/Developer
Tools/check.sh
Tools/unreal.sh editor
Tools/unreal.sh smoke
Tools/unreal.sh desktop
Tools/unreal.sh ios
Tools/unreal.sh cook
Tools/unreal.sh stage
```

The editor step builds ScourgeEditor, imports the existing Host mesh and texture, generates lower-detail meshes and builds the two materials from `Shaders/`. Repeat it after code or shader changes. It skips the material pass, and the editor launch that pass needs, until a shader or `Tools/material.py` changes. Delete `Content/Host` after replacing the Host model. The foundry and gauntlet use procedural geometry, projected reflections and painted lighting. All three enemy types share the same sculpt with different proportions and shader-driven poses. They still need a skeletal rig and authored animation.

`Scourge.uproject` turns off the engine's default plugins and lists the few the game uses, because loading them took most of the launch. Add a plugin there before relying on it. The first Host import enables Interchange from the command line.

The smoke step runs a standalone editor game with the touch HUD, enters the arena, turns and checks a frame under Saved/Screenshots. The desktop step injects keyboard and mouse events through the player controller and verifies movement, both look axes, manual casting, Nova, pause, cursor state and upgrade selection. To inspect the animations, launch the standalone editor game with `-PyreCapture`. It grants XP twice to trigger the draft and writes 151 sequential frames to Saved/Screenshots, starting with the title. This scripted recording is independent of the player's saved settings and best score.

The iOS step builds an **unsigned** ARM64 development target and verifies its bundle identifier. The cook step compiles iOS shaders and prepares assets for the Entry map. The stage step assembles development content under Saved/StagedBuilds. Run these steps sequentially so SDK validation can acquire the Unreal build lock. To deploy, select the appropriate Apple team and a registered identifier in the Xcode project settings, cook and package for iOS in Unreal, then install the signed development build on the test phone. The simulator preview has its own identifier and save data. Never commit signing assets or generated build output.

## Capture the two levels

After the editor build, run these separately from the project directory. Each run holds the gallery at a fixed 60 Hz with manual casting, freezes the simulation at selected ticks and repositions the observer for each shot. Three shots also advance through the drop, a Nova and a manual cast. The Mac run uses full motion. The phone framing uses reduced motion and includes both touch buttons. Neither writes the player's settings or best score.

```sh
editor="/Users/Shared/Epic Games/UE_5.9/Engine/Binaries/Mac/UnrealEditor.app/Contents/MacOS/UnrealEditor"
"$editor" "$PWD/Scourge.uproject" -game -windowed -ResX=1600 -ResY=800 -unattended -nosound -AshgateCapture -NoScreenMessages
"$editor" "$PWD/Scourge.uproject" -game -windowed -ResX=1280 -ResY=590 -unattended -nosound -AshgateCapture -TouchHUD -NoScreenMessages
```

Look for `AshgateMac-*.png` and `AshgatePhone-*.png` under `Saved/Screenshots/MacEditor`. Both runs render in Unreal on Mac. Phone framing verifies HUD placement only.

## Measure performance

Run a Development build with `-ScourgeBench` to play a scripted run of about 35 seconds, record it with the CSV profiler under Saved/Profiling/CSV and quit. Use the same window size for every run.

```sh
"/Users/Shared/Epic Games/UE_5.9/Engine/Binaries/Mac/UnrealEditor.app/Contents/MacOS/UnrealEditor" \
  "$PWD/Scourge.uproject" -game -windowed -ResX=1600 -ResY=800 -unattended -nosound \
  -ScourgeBench -csvGpuStats -benchmark -fps=60
```

`-benchmark -fps=60` advances one fixed step per frame, so two builds draw the same frames. Leave it out to measure real-time pacing. The `Scourge` columns cover character geometry, mesh submission, the HUD and section rebuilds. `-BenchShots` saves a frame every four seconds and affects timing. The log reports startup time as `Bench start` and `Bench first frame`.

## Fast iPhone Simulator preview

The optional XcodeGen harness in IOSPreview uses UIKit and Metal to run the same Breach, Ashgate and FieldUI sources directly. It keeps the lightweight procedural enemies, a separate shader and its own input adapter. It tests gameplay and layout independently of Unreal packaging. An iPhone Simulator capture from this target cannot establish Unreal performance or appearance on a phone.

```sh
cd IOSPreview
xcodegen generate
xcodebuild -project ScourgePreview.xcodeproj -scheme ScourgePreview \
  -destination 'platform=iOS Simulator,name=iPhone 16' -parallel-testing-enabled NO test
```

Choose an installed simulator if the named device is unavailable. The UI test attaches landscape gameplay and upgrade captures. Tools/check.sh only needs a C++20 compiler and covers the fixed update, input ownership, drafts, pause, failure, restart, geometry and a boss clear.

Before a beta, profile simultaneous movement and turning, frame times, memory, heat, interruptions and persistence on physical iPhones. The Mac tests cannot establish the iPhone frame budget.
