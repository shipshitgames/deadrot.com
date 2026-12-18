#!/usr/bin/env bash
set -euo pipefail
export DEVELOPER_DIR=/Applications/Xcode.app/Contents/Developer
cd "$(dirname "$0")/../.."
root=$PWD
engine="${UE:-/Users/Shared/Epic Games/UE_5.9}/Engine"
case ${1:-} in
  check|archive|export|upload) action=$1; shift ;;
  *) echo "Usage: $0 check|archive|export|upload [game ...]" >&2; exit 2 ;;
esac
if [[ $# == 0 ]]; then
  [[ $action == check ]] || { echo "Specify games explicitly" >&2; exit 2; }
  set -- scourge-survivors brawl deadlane pactfall redline rothulk starblight warline
fi
for slug in "$@"; do
  case $slug in
    scourge-survivors|brawl|deadlane|pactfall|redline|rothulk|starblight|warline) ;;
    *) echo "Unknown game: $slug" >&2; exit 2 ;;
  esac
  cd "$root/apps/games/$slug/Unreal"
  projects=("$PWD"/*.uproject)
  [[ ${#projects[@]} == 1 && -f ${projects[0]} ]]
  name=$(basename "${projects[0]}" .uproject)
  bundle=com.deadrot.${slug//-/}
  test "$(sed -n 's/^BundleIdentifier=//p' Config/DefaultEngine.ini | sort -u)" = "$bundle"
  grep -qx 'VersionInfo=0.1.0' Config/DefaultEngine.ini
  echo "$name $bundle"
  [[ $action != check ]] || continue
  : "${APPLE_TEAM_ID:?Set APPLE_TEAM_ID}"
  df -k / | awk 'NR==2 {exit ($4 < 60*1024*1024)}' || { echo "Less than 60 GiB free" >&2; exit 1; }
  archive="$PWD/Saved/Archives/$name.xcarchive"
  if [[ $action == archive ]]; then
    if [[ $name == Scourge ]]; then
      test -s Content/M_Ashgate.uasset && test -s Content/UI/LOGO.uasset || { echo "Run the Scourge editor step first" >&2; exit 1; }
    fi
    [[ ! -e $archive ]] || { echo "Move existing $archive before rebuilding" >&2; exit 1; }
    mkdir -p Intermediate Saved/Archives Content
    printf 'DEVELOPMENT_TEAM = %s\n' "$APPLE_TEAM_ID" > Intermediate/Signed.xcconfig
    # Unreal links camera APIs even though these games do not use camera input.
    echo 'INFOPLIST_KEY_NSCameraUsageDescription = Unreal Engine includes camera capture support. This game does not use your camera, and you can play without granting access.' >> Intermediate/Signed.xcconfig
    XCODE_XCCONFIG_FILE="$PWD/Intermediate/Signed.xcconfig" \
      "$engine/Build/BatchFiles/RunUAT.sh" BuildCookRun -project="${projects[0]}" \
      -nop4 -unattended -platform=IOS -clientconfig=Shipping -distribution -build -cook -map=/Engine/Maps/Entry \
      -stage -pak -iostore -package -archivedirectory="$archive" -nocompile -nocompileeditor
  fi
  app="$archive/Products/Applications/$name-IOS-Shipping.app"
  test "$(plutil -extract CFBundleIdentifier raw "$app/Info.plist")" = "$bundle"
  test "$(plutil -extract CFBundleShortVersionString raw "$app/Info.plist")" = 0.1.0
  plutil -extract NSCameraUsageDescription raw "$app/Info.plist" | grep -q '[^[:space:]]' || {
    echo "Missing camera purpose string. Rebuild $archive before uploading." >&2
    exit 1
  }
  codesign --verify --deep --strict "$app"
  codesign -dv "$app" 2>&1 | grep -Fx "TeamIdentifier=$APPLE_TEAM_ID"
  [[ $action != archive ]] || continue
  out=$(mktemp -d "$PWD/Saved/Archives/TestFlight.XXXXXX")
  options="$out/options.plist"
  plutil -create xml1 "$options"
  plutil -insert teamID -string "$APPLE_TEAM_ID" "$options"
  plutil -insert method -string app-store-connect "$options"
  plutil -insert manageAppVersionAndBuildNumber -bool NO "$options"
  xcodebuild -exportArchive -archivePath "$archive" -exportOptionsPlist "$options" \
    -exportPath "$out" -allowProvisioningUpdates
  ipas=("$out"/*.ipa)
  [[ ${#ipas[@]} == 1 && -s ${ipas[0]} ]]
  echo "${ipas[0]}"
  if [[ $action == upload ]]; then
    id=$(asc apps list --bundle-id "$bundle" --output json | python3 -c '
import json, sys
app, = [a for a in json.load(sys.stdin)["data"] if a["attributes"]["bundleId"] == sys.argv[1]]
print(app["id"])' "$bundle")
    asc publish testflight --app "$id" --ipa "${ipas[0]}" --upload-only --wait
  fi
done
