# Scourge Survivors for iPhone

Ashgate is a short, offline first-person arena prototype. Play the Pyre Ranger, survive two timed waves, then defeat the Breach Boss. The first boss arrives after 30 seconds of active play. A full multi-room run, production models, audio, account sync, purchases and Warline integration are outside this prototype.

Drag with the left thumb to move and the right thumb to turn. The Ranger attacks targets near the reticle automatically. Tap the sun to cast Nova. At each level, choose damage, attack speed or a heal that also restores Nova. The upper right button pauses the run. Returning from the background requires a tap to resume. The best elimination count is local.

## Unreal Engine 5.9

Install the iOS target module, Xcode and Metal tools. Run the following from the directory containing Scourge.uproject. Set UE if you installed the engine outside the Epic launcher default.

```sh
export DEVELOPER_DIR=/Applications/Xcode.app/Contents/Developer
Tools/check.sh
Tools/unreal.sh editor
Tools/unreal.sh smoke
Tools/unreal.sh ios
Tools/unreal.sh cook
Tools/unreal.sh stage
```

The editor step builds ScourgeEditor and creates a two-sided unlit material from Tools/material.py. The project generates its geometry in C++ on the engine Entry map. Regenerate the material on fresh checkouts. The smoke step runs a standalone editor game, enters the arena, turns and requests a frame under Saved/Screenshots. A first graphical launch needs time to compile shaders.

The iOS step builds an **unsigned** ARM64 development target and verifies its bundle identifier. The cook step compiles iOS shaders and prepares assets for the Entry map. The stage step assembles development content under Saved/StagedBuilds. Run these steps sequentially so SDK validation can acquire the Unreal build lock. To deploy, select the appropriate Apple team and a registered identifier in the Xcode project settings, cook and package for iOS in Unreal, then install the signed development build on the test phone. The simulator preview has its own identifier and save data. Never commit signing assets or generated build output.

## Fast iPhone Simulator preview

The optional XcodeGen harness in IOSPreview uses UIKit and Metal to run the same Breach, Ashgate and FieldUI sources directly. It has a separate shader and input adapter. It tests gameplay and layout independently of Unreal packaging. An iPhone Simulator capture from this target cannot establish Unreal performance or appearance on a phone.

```sh
cd IOSPreview
xcodegen generate
xcodebuild -project ScourgePreview.xcodeproj -scheme ScourgePreview \
  -destination 'platform=iOS Simulator,name=iPhone 16' -parallel-testing-enabled NO test
```

Choose an installed simulator if the named device is unavailable. The UI test attaches landscape gameplay and upgrade captures. Tools/check.sh only needs a C++20 compiler and covers the fixed update, input ownership, drafts, pause, failure, restart, geometry and a boss clear.

Before a beta, profile simultaneous movement and turning, frame times, memory, heat, interruptions and persistence on physical iPhones. The procedural characters are temporary. Keep the existing source meshes, illustrations and lore as references for the art pass.
