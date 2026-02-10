#!/bin/bash
DEVECO_DIR="/Applications/DevEco-Studio.app"
BUNDLE_NAME="com.example.myapplication"
ABILITY_NAME="EntryAbility"

"$DEVECO_DIR/Contents/sdk/default/openharmony/toolchains/hdc" shell aa force-stop "$BUNDLE_NAME"
"$DEVECO_DIR/Contents/sdk/default/openharmony/toolchains/hdc" shell hilog -r
"$DEVECO_DIR/Contents/sdk/default/openharmony/toolchains/hdc" shell aa start -a "$ABILITY_NAME" -b "$BUNDLE_NAME"
echo "=== Step 3: Read Logs ==="
sleep 2
"$DEVECO_DIR/Contents/sdk/default/openharmony/toolchains/hdc" shell hilog -x | grep -E "entry|testTag" | head -n 100
