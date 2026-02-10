#!/bin/bash
set -e

DEVECO_DIR="/Applications/DevEco-Studio.app"
HARMONY_APP_DIR="/Users/ohoskt/git/sample/nativeCpp"
BUILD_MODE="debug"
ENTRY_MODULE="entry@default"
ENTRY_MODULE_DIR="entry"
BUNDLE_NAME="com.example.myapplication"
ABILITY_NAME="EntryAbility"

export NODE_HOME="$DEVECO_DIR/Contents/tools/node"
export DEVECO_SDK_HOME="$DEVECO_DIR/Contents/sdk"
export PATH="$NODE_HOME/bin:$PATH"

echo "=== Step 1: OHPM install ==="
"$DEVECO_DIR/Contents/tools/ohpm/bin/ohpm" install --all \
  --registry "https://ohpm.openharmony.cn/ohpm/" \
  --strict_ssl true

echo "=== Step 2: hvigor sync ==="
"$NODE_HOME/bin/node" "$DEVECO_DIR/Contents/tools/hvigor/bin/hvigorw.js" --sync \
  -p product=default \
  -p buildMode="$BUILD_MODE" \
  --analyze=false \
  --parallel \
  --incremental \
  --daemon

echo "=== Step 3: Build HAP ==="
"$NODE_HOME/bin/node" "$DEVECO_DIR/Contents/tools/hvigor/bin/hvigorw.js" --mode module \
  -p module="$ENTRY_MODULE" \
  -p product=default \
  -p buildMode="$BUILD_MODE" \
  -p requiredDeviceType=phone \
  assembleHap \
  --analyze=false \
  --parallel \
  --incremental \
  --daemon

echo "=== Step 4: Uninstall existing HAP ==="
"$DEVECO_DIR/Contents/sdk/default/openharmony/toolchains/hdc" uninstall "$BUNDLE_NAME" || true

echo "=== Step 5: Install HAP ==="
HAP_DIR="$HARMONY_APP_DIR/$ENTRY_MODULE_DIR/build/default/outputs/default"
HAP_FILE="$HAP_DIR/entry-default-unsigned.hap"

if [ ! -f "$HAP_FILE" ]; then
    echo "HAP not found at $HAP_FILE"
    exit 1
fi

"$DEVECO_DIR/Contents/sdk/default/openharmony/toolchains/hdc" install "$HAP_FILE"

echo "=== Step 6: Clear Logs ==="
"$DEVECO_DIR/Contents/sdk/default/openharmony/toolchains/hdc" shell hilog -r

echo "=== Step 7: Launch App ==="
"$DEVECO_DIR/Contents/sdk/default/openharmony/toolchains/hdc" shell aa start \
  -a "$ABILITY_NAME" \
  -b "$BUNDLE_NAME"

echo "=== Step 8: Read Logs ==="
# Allow some time for the app to start and logs to be generated
sleep 5
"$DEVECO_DIR/Contents/sdk/default/openharmony/toolchains/hdc" shell hilog -x -T CAPI_TEST
