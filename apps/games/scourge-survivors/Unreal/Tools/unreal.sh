#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."
engine="${UE:-/Users/Shared/Epic Games/UE_5.9}/Engine"
project="$PWD/Scourge.uproject"
editor="$engine/Binaries/Mac/UnrealEditor.app/Contents/MacOS/UnrealEditor"
build="$engine/Build/BatchFiles/Mac/Build.sh"
if [[ ! -x "$editor" || ! -x "$build" ]]; then
    echo "Set UE to the Unreal Engine 5.9 installation directory." >&2
    exit 1
fi

case "${1:-editor}" in
    editor)
        "$build" ScourgeEditor Mac Development -Project="$project" -WaitMutex -NoHotReload
        mkdir -p Content/Movies Intermediate
        movie=../../../../packages/assets/games/scourge-survivors/ui/menu/ashgate.mp4
        cp "$movie" Content/Movies/ashgate.mp4
        host=Content/Host/scourge-host
        cannon=Content/Pyre/pyre-cannon/StaticMeshes/pyre-cannon.uasset
        model=../../../../packages/assets/models/pyre-cannon/pyre-cannon.glb
        test -s "$model"
        art=../../../../packages/assets/masters/ui/scourge-survivors-v01
        # Booting the editor costs far more than the materials, so skip unchanged ones.
        stamp="$(cat Shaders/*.ush Tools/material.py "$model" "$movie" "$art"/*.png "$engine/Build/Build.version" | shasum -a 256)"
        if [[ "$stamp" == "$(cat Intermediate/material.sha256 2>/dev/null)" && -s Content/M_Ashgate.uasset &&
            -s Content/M_Host.uasset && -s $host/StaticMeshes/scourge-host.uasset &&
            -s "$cannon" && -s Content/M_Pyre.uasset && -s Content/UI/LOGO.uasset &&
            -s Content/UI/ASHGATE.uasset && -s Content/Audio/MUSIC_COMBAT.uasset ]]; then
            echo "Materials unchanged"
            exit
        fi
        rm -f Intermediate/material.sha256
        "$editor" "$project" -unattended -nosplash -nop4 -NullRHI -run=pythonscript \
            -script="$PWD/Tools/material.py" -EnablePlugins=Interchange,InterchangeEditor -stdout
        test -s "$cannon"
        test -s Content/M_Ashgate.uasset
        test -s Content/M_Host.uasset
        test -s Content/UI/LOGO.uasset
        test -s Content/Audio/MUSIC_COMBAT.uasset
        echo "$stamp" > Intermediate/material.sha256
        ;;
    play)
        if [[ ! -s Content/M_Pyre.uasset || ! -s Content/M_Ashgate.uasset || ! -s Content/M_Host.uasset || ! -s Content/UI/LOGO.uasset || ! -s Binaries/Mac/libUnrealEditor-Scourge.dylib ]]; then
            Tools/unreal.sh editor
        fi
        exec "$editor" "$project" -game '-ini:Engine:[DevOptions.Shaders]:bAllowAsynchronousShaderCompiling=False' \
            -windowed -ResX=1600 -ResY=800 -nosplash -nop4 -NoScreenMessages
        ;;
    desktop)
        "$editor" "$project" -game '-ini:Engine:[DevOptions.Shaders]:bAllowAsynchronousShaderCompiling=False' \
            -windowed -ResX=1280 -ResY=590 -unattended -nosound -nosplash -nop4 -DesktopSmoke -stdout \
            | tee Saved/DesktopSmoke.log
        grep -q 'Desktop smoke passed' Saved/DesktopSmoke.log
        ;;
    smoke)
        test -s Content/M_Ashgate.uasset || { echo "Run the editor step first." >&2; exit 1; }
        # Wait for the first material shaders before the timed capture.
        mkdir -p Saved
        touch Saved/SmokeStarted
        "$editor" "$project" -game '-ini:Engine:[DevOptions.Shaders]:bAllowAsynchronousShaderCompiling=False' -windowed -ResX=1280 -ResY=590 -unattended -nosound \
            -nosplash -nop4 -AshgateSmoke -FullStdOutLogOutput -stdout | tee Saved/AshgateSmoke.log
        grep -Eq 'Ashgate smoke complete, shots=[1-9][0-9]* kills=[1-9]' Saved/AshgateSmoke.log
        frame=Saved/Screenshots/MacEditor/Ashgate.png
        [[ "$frame" -nt Saved/SmokeStarted ]]
        xcrun swift Tools/CheckFrame.swift "$frame"
        ;;
    ios)
        mkdir -p Intermediate
        printf 'CODE_SIGNING_ALLOWED = NO\nCODE_SIGNING_REQUIRED = NO\n' > Intermediate/Unsigned.xcconfig
        XCODE_XCCONFIG_FILE="$PWD/Intermediate/Unsigned.xcconfig" \
            "$build" Scourge IOS Development -Project="$project" -WaitMutex -NoHotReload
        app=Binaries/IOS/Scourge.app
        test -x "$app/Scourge"
        test "$(plutil -extract CFBundleIdentifier raw "$app/Info.plist")" = com.deadrot.scourgesurvivors
        xcrun vtool -show-build "$app/Scourge"
        ;;
    cook)
        test -s Content/M_Ashgate.uasset || { echo "Run the editor step first." >&2; exit 1; }
        "$editor" "$project" -run=Cook -TargetPlatform=IOS -Map=/Engine/Maps/Entry \
            -unattended -nop4 -NoSound -stdout
        ;;
    stage)
        test -x Binaries/IOS/Scourge.app/Scourge || { echo "Run the ios step first." >&2; exit 1; }
        uebp_CodeSignWhenStaging=0 XCODE_XCCONFIG_FILE="$PWD/Intermediate/Unsigned.xcconfig" \
            "$engine/Build/BatchFiles/RunUAT.sh" BuildCookRun -project="$project" \
            -nop4 -unattended -platform=IOS -clientconfig=Development -skipbuild -skipcook \
            -stage -pak -iostore -nocompile -nocompileeditor
        ;;
    archive)
        : "${APPLE_TEAM_ID:?Set APPLE_TEAM_ID to the Apple developer team}"
        test -s Content/M_Ashgate.uasset && test -s Content/UI/LOGO.uasset || { echo "Run the editor step first." >&2; exit 1; }
        mkdir -p Intermediate
        printf 'DEVELOPMENT_TEAM = %s\n' "$APPLE_TEAM_ID" > Intermediate/Signed.xcconfig
        archive="$PWD/Saved/Archives/Scourge.xcarchive"
        rm -rf "$archive"
        XCODE_XCCONFIG_FILE="$PWD/Intermediate/Signed.xcconfig" \
            "$engine/Build/BatchFiles/RunUAT.sh" BuildCookRun -project="$project" \
            -nop4 -unattended -platform=IOS -clientconfig=Shipping -distribution -build -cook -map=/Engine/Maps/Entry \
            -stage -pak -iostore -package -archivedirectory="$archive" -nocompile -nocompileeditor
        app="$archive/Products/Applications/Scourge-IOS-Shipping.app"
        test "$(plutil -extract CFBundleIdentifier raw "$app/Info.plist")" = com.deadrot.scourgesurvivors
        test "$(plutil -extract CFBundleShortVersionString raw "$app/Info.plist")" = 0.1.0
        codesign --verify --deep --strict "$app"
        ;;
    testflight)
        : "${APPLE_TEAM_ID:?Set APPLE_TEAM_ID to the Apple developer team}"
        archive=Saved/Archives/Scourge.xcarchive
        test -d "$archive" || { echo "Run the archive step first." >&2; exit 1; }
        options=Intermediate/TestFlight.plist
        cp "$engine/Build/Xcode/ExportOptions_UploadTestFlight.plist" "$options"
        plutil -replace teamID -string "$APPLE_TEAM_ID" "$options"
        xcodebuild -exportArchive -archivePath "$archive" -exportOptionsPlist "$options" \
            -exportPath Saved/Archives/TestFlight -allowProvisioningUpdates
        ;;
    *)
        echo "Usage: $0 editor|play|desktop|smoke|ios|cook|stage|archive|testflight" >&2
        exit 1
        ;;
esac
