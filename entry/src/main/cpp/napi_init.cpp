#include "napi/native_api.h"
#include <hilog/log.h>
#include <hitrace/trace.h>
#include <vector>
#include <string>

#undef LOG_DOMAIN
#undef LOG_TAG
#define LOG_DOMAIN 0x3200
#define LOG_TAG "CAPI_TEST"

void TestGroup1() {
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "Starting Group 1 Tests");

    // OH_HiTrace_BeginChain
    HiTraceId id = OH_HiTrace_BeginChain("TestChain", HITRACE_FLAG_DEFAULT);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_BeginChain executed");

    // OH_HiTrace_IsIdValid
    bool isValid = OH_HiTrace_IsIdValid(&id);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_IsIdValid: %{public}d", isValid);
    // Log: OH_HiTrace_IsIdValid: 1

    // OH_HiTrace_GetId
    HiTraceId currentId = OH_HiTrace_GetId();
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_GetId executed");
    // Log: OH_HiTrace_GetId executed

    // OH_HiTrace_GetChainId
    uint64_t chainId = OH_HiTrace_GetChainId(&id);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_GetChainId: %{public}llu", (unsigned long long)chainId);
    // Log: OH_HiTrace_GetChainId: 761859381616345331

    // OH_HiTrace_SetChainId
    HiTraceId newId;
    OH_HiTrace_InitId(&newId);
    OH_HiTrace_SetChainId(&newId, chainId);
    uint64_t newChainId = OH_HiTrace_GetChainId(&newId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_SetChainId executed, verified: %{public}d", chainId == newChainId);
    // Log: OH_HiTrace_SetChainId executed, verified: 1

    // OH_HiTrace_IdToBytes & OH_HiTrace_IdFromBytes
    uint8_t bytes[128] = {0};
    int len = OH_HiTrace_IdToBytes(&id, bytes, sizeof(bytes));
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_IdToBytes len: %{public}d", len);
    // Log: OH_HiTrace_IdToBytes len: 16
    
    if (len > 0) {
        HiTraceId fromBytesId;
        OH_HiTrace_InitId(&fromBytesId);
        OH_HiTrace_IdFromBytes(&fromBytesId, bytes, len);
        uint64_t fromBytesChainId = OH_HiTrace_GetChainId(&fromBytesId);
        OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_IdFromBytes executed, match: %{public}d", chainId == fromBytesChainId);
        // Log: OH_HiTrace_IdFromBytes executed, match: 1
    }

    // OH_HiTrace_SetId
    OH_HiTrace_SetId(&newId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_SetId executed");
    // Log: OH_HiTrace_SetId executed

    // OH_HiTrace_ClearId
    OH_HiTrace_ClearId();
    HiTraceId clearedId = OH_HiTrace_GetId();
    bool isClearedValid = OH_HiTrace_IsIdValid(&clearedId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_ClearId executed, is valid: %{public}d", isClearedValid);
    // Log: OH_HiTrace_ClearId executed, is valid: 0

    // OH_HiTrace_EndChain
    OH_HiTrace_BeginChain("TestChain2", HITRACE_FLAG_DEFAULT);
    OH_HiTrace_EndChain();
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_EndChain executed");
    // Log: OH_HiTrace_EndChain executed
}

EXTERN_C_START
static napi_value Init(napi_env env, napi_value exports)
{
    TestGroup1();
    return exports;
}
EXTERN_C_END

static napi_module demoModule = {
    .nm_version = 1,
    .nm_flags = 0,
    .nm_filename = nullptr,
    .nm_register_func = Init,
    .nm_modname = "entry",
    .nm_priv = ((void*)0),
    .reserved = { 0 },
};

extern "C" __attribute__((constructor)) void RegisterEntryModule(void)
{
    napi_module_register(&demoModule);
}
