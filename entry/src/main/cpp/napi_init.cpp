#include "napi/native_api.h"
#include <thread>
#include <chrono>

#define LOG_DOMAIN 0
#define LOG_TAG "CAPI_TEST"
#include "hilog/log.h"
#include "hicollie/hicollie.h"

// Group 3: Init_JankDetection. beginFunc/endFunc both set or both null; call from non-main thread.
static void JankBegin(const char* eventName) { (void)eventName; }
static void JankEnd(const char* eventName) { (void)eventName; }

static void RunHiCollieGroup3(void)
{
    OH_HiCollie_BeginFunc beginF = JankBegin;
    OH_HiCollie_EndFunc endF = JankEnd;
    HiCollie_DetectionParam param = { 0, 0 };
    HiCollie_ErrorCode r = OH_HiCollie_Init_JankDetection(&beginF, &endF, param);
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG,
        "OH_HiCollie_Init_JankDetection: %{public}d", (int)r);
    // Success log: I A00000/CAPI_TEST: OH_HiCollie_Init_JankDetection: 0
    if (r == HICOLLIE_SUCCESS) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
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
    std::thread(RunHiCollieGroup3).detach();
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
