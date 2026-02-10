#include "napi/native_api.h"
#include <thread>
#include <chrono>

#define LOG_DOMAIN 0
#define LOG_TAG "CAPI_TEST"
#include "hilog/log.h"
#include "hicollie/hicollie.h"

// Group 4: SetTimer + CancelTimer. Use HICOLLIE_FLAG_NOOP; call from app thread (not appspawn/native process).
static void TimerCallback(void* arg) { (void)arg; }

static void RunHiCollieGroup4(void)
{
    int timerId = 0;
    HiCollie_SetTimerParam param = {
        .name = "CAPI_TEST_TIMER",
        .timeout = 10,
        .func = TimerCallback,
        .arg = nullptr,
        .flag = HICOLLIE_FLAG_NOOP
    };
    HiCollie_ErrorCode r = OH_HiCollie_SetTimer(param, &timerId);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG,
        "OH_HiCollie_SetTimer: %{public}d id=%{public}d", (int)r, timerId);
    // Success log: I A00000/CAPI_TEST: OH_HiCollie_SetTimer: 0 id=3
    if (r == HICOLLIE_SUCCESS) {
        OH_HiCollie_CancelTimer(timerId);
        OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "%{public}s", "OH_HiCollie_CancelTimer done");
        // Success: I A00000/CAPI_TEST: OH_HiCollie_CancelTimer done
    }
}

static napi_value Add(napi_env env, napi_callback_info info)
{
    size_t argc = 2;
    napi_value args[2] = {nullptr};
    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);
    napi_valuetype valuetype0;
    napi_typeof(env, args[0], &valuetype0);
    napi_valuetype valuetype1;
    napi_typeof(env, args[1], &valuetype1);
    double value0;
    napi_get_value_double(env, args[0], &value0);
    double value1;
    napi_get_value_double(env, args[1], &value1);
    napi_value sum;
    napi_create_double(env, value0 + value1, &sum);
    return sum;

}

EXTERN_C_START
static napi_value Init(napi_env env, napi_value exports)
{
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG, "%{public}s", "Init");
    std::thread(RunHiCollieGroup4).detach();
    napi_property_descriptor desc[] = {
        { "add", nullptr, Add, nullptr, nullptr, nullptr, napi_default, nullptr }
    };
    napi_define_properties(env, exports, sizeof(desc) / sizeof(desc[0]), desc);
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
