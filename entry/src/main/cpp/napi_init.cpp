#include "napi/native_api.h"
#include <hilog/log.h>
#include <hitrace/trace.h>
#include <vector>
#include <string>

#undef LOG_DOMAIN
#undef LOG_TAG
#define LOG_DOMAIN 0x3200
#define LOG_TAG "CAPI_TEST"

void TestGroup2() {
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "Starting Group 2 Tests");

    HiTraceId chainId = OH_HiTrace_BeginChain("ChainForSpan", HITRACE_FLAG_DEFAULT);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "Chain started");

    // OH_HiTrace_CreateSpan
    HiTraceId spanId = OH_HiTrace_CreateSpan();
    bool isSpanValid = OH_HiTrace_IsIdValid(&spanId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_CreateSpan executed, valid: %{public}d", isSpanValid);
    // Log: OH_HiTrace_CreateSpan executed, valid: 1

    // OH_HiTrace_GetSpanId
    uint64_t spanIdVal = OH_HiTrace_GetSpanId(&spanId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_GetSpanId: %{public}llu", (unsigned long long)spanIdVal);
    // Log: OH_HiTrace_GetSpanId: <some value>

    // OH_HiTrace_SetSpanId
    HiTraceId newId = chainId; // Start with a valid ID
    OH_HiTrace_SetSpanId(&newId, spanIdVal);
    uint64_t newSpanIdVal = OH_HiTrace_GetSpanId(&newId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_SetSpanId executed, match: %{public}d", spanIdVal == newSpanIdVal);
    // Log: OH_HiTrace_SetSpanId executed, match: 1

    // OH_HiTrace_GetParentSpanId
    uint64_t parentSpanId = OH_HiTrace_GetParentSpanId(&spanId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_GetParentSpanId: %{public}llu", (unsigned long long)parentSpanId);
    // Log: OH_HiTrace_GetParentSpanId: <some value>

    // OH_HiTrace_SetParentSpanId
    OH_HiTrace_SetParentSpanId(&newId, 12345);
    uint64_t newParentSpanId = OH_HiTrace_GetParentSpanId(&newId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_SetParentSpanId executed, match: %{public}d", 12345 == newParentSpanId);
    // Log: OH_HiTrace_SetParentSpanId executed, match: 1

    // OH_HiTrace_GetFlags
    int flags = OH_HiTrace_GetFlags(&chainId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_GetFlags: %{public}d", flags);
    // Log: OH_HiTrace_GetFlags: 0

    // OH_HiTrace_IsFlagEnabled
    bool isEnabled = OH_HiTrace_IsFlagEnabled(&chainId, HITRACE_FLAG_INCLUDE_ASYNC);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_IsFlagEnabled (ASYNC): %{public}d", isEnabled);
    // Log: OH_HiTrace_IsFlagEnabled (ASYNC): 0

    // OH_HiTrace_EnableFlag
    OH_HiTrace_EnableFlag(&chainId, HITRACE_FLAG_INCLUDE_ASYNC);
    bool isEnabledAfter = OH_HiTrace_IsFlagEnabled(&chainId, HITRACE_FLAG_INCLUDE_ASYNC);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_EnableFlag executed, enabled: %{public}d", isEnabledAfter);
    // Log: OH_HiTrace_EnableFlag executed, enabled: 1

    // OH_HiTrace_SetFlags
    HiTraceId flagId = chainId;
    OH_HiTrace_SetFlags(&flagId, HITRACE_FLAG_NO_BE_INFO);
    int newFlags = OH_HiTrace_GetFlags(&flagId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "OH_HiTrace_SetFlags executed, flags: %{public}d", newFlags);
    // Log: OH_HiTrace_SetFlags executed, flags: 8 (1<<3)

    OH_HiTrace_EndChain();
}

EXTERN_C_START
static napi_value Init(napi_env env, napi_value exports)
{
    TestGroup2();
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
