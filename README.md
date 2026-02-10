# Agent Task: Test OHOS Native Bundle APIs

## Role

Act as an expert OHOS Native (C/C++) developer. Implement and verify the listed system APIs in an existing project.

## Context

- Project path: ~/git/sample/nativeCpp
- Capi testing guide ~/git/doc/linhandev.github.io/_posts/KMP/agent-instructions/ohos-integration/calling-ohos-native-api.md
- Using hdc: ~/git/doc/linhandev.github.io/_posts/KMP/agent-instructions/ohos-integration/hdc-commands.md
- More general knowledge: ~/git/doc/linhandev.github.io/_posts/KMP/agent-instructions/index.md for general ohos knowledge
- Target: API 22 device or simulator. Prefer phone, use other type of device only when some api isn't supported on phone.

## Objective

Write C/C++ test code that calls each API below. Code must live in Init function of entry/src/main/cpp/napi_init.cpp. Implement minimal behavior that exercises the API. Requirement: every call succeeds (expected return codes, no permission-denied). Do not focus on side effects beyond return value is normal. All API calls must succeed; do not continue until current API call succeeds. Focus on the task, dont't do anything not related to the goal.

## Workflow

### Step 1: Group the APIs

- Read the APIs and group by minimal dependency. Same group only if APIs must be used together.
- Classify per group: testee (APIs under test) vs support (APIs used only to make testees work). Union of all groups testees must cover every API listed below.
- Update task list: one task per group, testee(s) for that group clearly listed.

### Step 2: Execute per group

For each group do:

1. Start from commit adb27246ebea39a2a7c4e6ae5da789710304dd13.
2. Call testee and support APIs. Ensure every call returns normal/successful result (no permission denied or equivalent). Don't need to add any logic for if api call failed.
3. Build & run demo project with build_and_run.sh, optionally provide device id as parameter to this script
4. Comment in code the relevant successful log output as-is (e.g. HiLog lines that confirm success).
5. If an API cannot be made to work after reasonable number of attempts, log that behavior in root README.md, continue.
6. Create branch named [header-file-name-without-.h]-[group-id], push to remote.
7. Reset repo back to commit adb272, each group shouldn't carry the previous one's commit.
8. Continue with next group.

### Step 3: Persist knowledge

If you find new kowledge regarding capi testing or generally about ohos development, persist it to respective folders. Specific stuff about tested api doesn't count, only general information that you may need testing other capis. Keep content in line with existsing ones.

## APIs to test

OH_HiCollie_Init_StuckDetection
OH_HiCollie_Init_StuckDetectionWithTimeout
OH_HiCollie_Init_JankDetection
OH_HiCollie_Report
OH_HiCollie_SetTimer
OH_HiCollie_CancelTimer