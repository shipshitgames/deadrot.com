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
        mkdir -p Content Intermediate
        host=Content/Host/scourge-host
        # Booting the editor costs far more than the materials, so skip unchanged ones.
        stamp="$(cat Shaders/*.ush Tools/material.py "$engine/Build/Build.version" | shasum -a 256)"
        if [[ "$stamp" == "$(cat Intermediate/material.sha256 2>/dev/null)" && -s Content/M_Ashgate.uasset &&
            -s Content/M_Host.uasset && -s $host/StaticMeshes/scourge-host.uasset ]]; then
            echo "Materials unchanged"
            exit
        fi
        rm -f Intermediate/material.sha256
        # Only the first import needs Interchange and its forty dependent plugins.
        plugins=()
        if [[ ! -s $host/StaticMeshes/scourge-host.uasset || -e $host/Materials/Material_001.uasset ]]; then
            plugins=(-EnablePlugins=Interchange,InterchangeEditor)
        fi
        "$editor" "$project" -unattended -nosplash -nop4 -NullRHI -run=pythonscript \
            -script="$PWD/Tools/material.py" ${plugins[@]+"${plugins[@]}"} -stdout
        test -s Content/M_Ashgate.uasset
        test -s Content/M_Host.uasset
        echo "$stamp" > Intermediate/material.sha256
        ;;
    play)
        if [[ ! -s Content/M_Ashgate.uasset || ! -s Content/M_Host.uasset || ! -s Binaries/Mac/libUnrealEditor-Scourge.dylib ]]; then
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
    *)
        echo "Usage: $0 editor|play|desktop|smoke|ios|cook|stage" >&2
        exit 1
        ;;
esac
