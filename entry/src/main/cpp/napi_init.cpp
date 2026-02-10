#include "napi/native_api.h"
#include <hilog/log.h>
#include <hitrace/trace.h>
#include <vector>
#include <string>

#undef LOG_DOMAIN
#undef LOG_TAG
#define LOG_DOMAIN 0x3200
#define LOG_TAG "CAPI_TEST"

static void MyTraceListener(bool traceStatus) {
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "Trace listener callback called, status: %{public}d", traceStatus);
}

void TestGroup3() {
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "Starting Group 3 Tests");

    HiTraceId chainId = OH_HiTrace_BeginChain("ChainForTrace", HITRACE_FLAG_DEFAULT);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "Chain started");

    // OH_HiTrace_GetId
    HiTraceId currentId = OH_HiTrace_GetId();
    bool isValid = OH_HiTrace_IsIdValid(&currentId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_GetId executed, valid: %{public}d", isValid);

    // OH_HiTrace_SetId
    // Create a new ID from bytes or just copy and modify slightly for testing
    // For safety, let's just set the same ID back, or clear and set
    OH_HiTrace_ClearId();
    HiTraceId clearedId = OH_HiTrace_GetId();
    bool isClearedValid = OH_HiTrace_IsIdValid(&clearedId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_ClearId executed, valid: %{public}d", isClearedValid);

    OH_HiTrace_SetId(&chainId);
    HiTraceId restoredId = OH_HiTrace_GetId();
    bool isRestoredValid = OH_HiTrace_IsIdValid(&restoredId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_SetId executed, valid: %{public}d", isRestoredValid);

    // OH_HiTrace_SetChainId
    uint64_t oldChainIdVal = OH_HiTrace_GetChainId(&restoredId);
    OH_HiTrace_SetChainId(&restoredId, oldChainIdVal + 1);
    uint64_t newChainIdVal = OH_HiTrace_GetChainId(&restoredId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_SetChainId executed, match: %{public}d", (oldChainIdVal + 1) == newChainIdVal);
    // Restore chain id to avoid confusion in logs if checked elsewhere
    OH_HiTrace_SetChainId(&restoredId, oldChainIdVal);
    OH_HiTrace_SetId(&restoredId); // Update TLS

    // OH_HiTrace_Tracepoint
    OH_HiTrace_Tracepoint(HITRACE_CM_THREAD, HITRACE_TP_CS, &restoredId, "MyTracePoint %{public}d", 123);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_Tracepoint executed");

    // OH_HiTrace_StartTrace / FinishTrace
    OH_HiTrace_StartTrace("MySyncTrace");
    OH_HiTrace_FinishTrace();
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_StartTrace/FinishTrace executed");

    // OH_HiTrace_StartAsyncTrace / FinishAsyncTrace
    OH_HiTrace_StartAsyncTrace("MyAsyncTrace", 1001);
    OH_HiTrace_FinishAsyncTrace("MyAsyncTrace", 1001);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_StartAsyncTrace/FinishAsyncTrace executed");

    // OH_HiTrace_CountTrace
    OH_HiTrace_CountTrace("MyCountTrace", 50);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_CountTrace executed");

    // OH_HiTrace_StartTraceEx / FinishTraceEx
    OH_HiTrace_StartTraceEx(HITRACE_LEVEL_INFO, "MySyncTraceEx", "key=value");
    OH_HiTrace_FinishTraceEx(HITRACE_LEVEL_INFO);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_StartTraceEx/FinishTraceEx executed");

    // OH_HiTrace_StartAsyncTraceEx / FinishAsyncTraceEx
    OH_HiTrace_StartAsyncTraceEx(HITRACE_LEVEL_INFO, "MyAsyncTraceEx", 2002, "MyCategory", "key=value");
    OH_HiTrace_FinishAsyncTraceEx(HITRACE_LEVEL_INFO, "MyAsyncTraceEx", 2002);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_StartAsyncTraceEx/FinishAsyncTraceEx executed");

    // OH_HiTrace_CountTraceEx
    OH_HiTrace_CountTraceEx(HITRACE_LEVEL_INFO, "MyCountTraceEx", 100);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_CountTraceEx executed");

    // OH_HiTrace_IsTraceEnabled
    bool isTraceEnabled = OH_HiTrace_IsTraceEnabled();
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_IsTraceEnabled: %{public}d", isTraceEnabled);

    // OH_HiTrace_RegisterTraceListener / UnregisterTraceListener
    int32_t retReg = OH_HiTrace_RegisterTraceListener(MyTraceListener);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_RegisterTraceListener result: %{public}d", retReg);
    
    if (retReg >= 0) {
        int32_t retUnreg = OH_HiTrace_UnregisterTraceListener(retReg);
        OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_UnregisterTraceListener result: %{public}d", retUnreg);
    }

    OH_HiTrace_EndChain();
}

EXTERN_C_START
static napi_value Init(napi_env env, napi_value exports)
{
    TestGroup3();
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
