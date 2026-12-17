#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
root=$PWD
engine="${UE:-/Users/Shared/Epic Games/UE_5.9}/Engine"
if [[ $# == 0 ]]; then set -- Redline Deadlane Starblight Rothulk Pactfall Brawl Warline; fi
for name in "$@"; do
 slug=$(echo "$name" | tr '[:upper:]' '[:lower:]')
 cd "$root/apps/games/$slug/Unreal"
 mkdir -p Intermediate Saved Content
 printf 'CODE_SIGNING_ALLOWED = NO\nCODE_SIGNING_REQUIRED = NO\n' > Intermediate/Unsigned.xcconfig
 XCODE_XCCONFIG_FILE="$PWD/Intermediate/Unsigned.xcconfig" "$engine/Build/BatchFiles/Mac/Build.sh" "$name" IOS Development -Project="$PWD/$name.uproject" -WaitMutex -NoHotReload > Saved/ios.log 2>&1 || { tail -50 Saved/ios.log; exit 1; }
 app="Binaries/IOS/$name.app"
 test -x "$app/$name"
 test "$(plutil -extract CFBundleIdentifier raw "$app/Info.plist")" = "com.deadrot.$slug"
 plutil -extract UIViewControllerIdentifiersToNibNames.LaunchScreen raw "$app/LaunchScreen.storyboardc/Info.plist" >/dev/null
 xcrun lipo -verify_arch arm64 "$app/$name"
 echo "$name iOS built"
done
