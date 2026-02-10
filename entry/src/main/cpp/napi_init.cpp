#include "napi/native_api.h"

#ifndef LOG_TAG
#define LOG_TAG "CAPI_TEST"
#endif
#ifndef LOG_DOMAIN
#define LOG_DOMAIN 0x0201
#endif
#include "hilog/log.h"
#include "bundle/native_interface_bundle.h"
#include "bundle/ability_resource_info.h"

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
    // --- Group 1: OH_NativeBundle_GetSize (testee) ---
    int capiSize = OH_NativeBundle_GetSize();
    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG,
        "OH_NativeBundle_GetSize() = %{public}d", capiSize);
    // Success (confirmed by build_and_run.sh): OH_NativeBundle_GetSize() returns positive struct size.
    // Example success log (as-is): "02-10 21:22:50.637 11823 11823 I A00201/CAPI_TEST: OH_NativeBundle_GetSize() = 48"
    // View: hdc shell hilog -T CAPI_TEST -x
    if (capiSize <= 0) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, LOG_TAG,
            "OH_NativeBundle_GetSize failed: %{public}d", capiSize);
    }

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
