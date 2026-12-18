# Last Signal • First Contact

Native portrait iPhone playtest. Requires iOS 18+, Xcode, XcodeGen, Bun and a local studio checkout containing the merged narrative runtime. Set STUDIO to its absolute path. From this directory run

```sh
bash iOS/prepare.sh
open iOS/LastSignal.xcodeproj
```

Select the LastSignal scheme and an iPhone simulator. Run the app or run the UI test suite. Re-run prepare after editing chapter.ts, the bridge, or the project specification.

SwiftUI owns the interface. JavaScriptCore evaluates the bundled chapter and the pinned pure narrative runtime offline. No web view, server or credentials are required. The playtest accepts suggested replies and typed intents. It saves locally and independently of previous server sessions. The Evidence sheet includes restart. The player can inspect bundled rules. Provider classification, generated frames and purchases are absent in this build.

The JS bundle is generated locally from studio commit 2e07c3d until the engine publishes its narrative export. Test the chapter rules with bun run test:unit. Distribution requires a final app icon, Apple team signing and an App Store Connect record for com.deadrot.lastsignal.
