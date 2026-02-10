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
    // --- Group 2: OH_NativeBundle_GetAbilityResourceInfo + getters (testees) ---
    OH_NativeBundle_AbilityResourceInfo* abilityResourceInfo = nullptr;
    size_t count = 0;
    const char* fileType = "application/pdf";
    BundleManager_ErrorCode ret = OH_NativeBundle_GetAbilityResourceInfo(
        const_cast<char*>(fileType), &abilityResourceInfo, &count);

    OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG,
        "OH_NativeBundle_GetAbilityResourceInfo(%{public}s) ret=%{public}d count=%{public}zu",
        fileType, ret, count);

    if (ret == BUNDLE_MANAGER_ERROR_CODE_PERMISSION_DENIED) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, LOG_TAG,
            "GetAbilityResourceInfo permission denied (201). Need ohos.permission.GET_ABILITY_INFO.");
        // Observed log (as-is): "OH_NativeBundle_GetAbilityResourceInfo(application/pdf) ret=201 count=0"
        // and "GetAbilityResourceInfo permission denied (201)...". Requesting the permission in
        // module.json5 does not grant it to a normal app; system/signed app may be required.
        // Do not continue; user intervention required for full test of getters.
    } else if (ret != BUNDLE_MANAGER_ERROR_CODE_NO_ERROR) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, LOG_TAG,
            "OH_NativeBundle_GetAbilityResourceInfo failed: %{public}d", ret);
    } else if (count > 0 && abilityResourceInfo != nullptr) {
        int structSize = OH_NativeBundle_GetSize();
        for (size_t i = 0; i < count; i++) {
            OH_NativeBundle_AbilityResourceInfo* item = reinterpret_cast<OH_NativeBundle_AbilityResourceInfo*>(
                reinterpret_cast<char*>(abilityResourceInfo) + i * static_cast<size_t>(structSize));

            char* bundleName = nullptr;
            ret = OH_NativeBundle_GetBundleName(item, &bundleName);
            OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG,
                "OH_NativeBundle_GetBundleName ret=%{public}d bundleName=%{public}s", ret, bundleName ? bundleName : "(null)");
            if (ret != BUNDLE_MANAGER_ERROR_CODE_NO_ERROR) {
                OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, LOG_TAG, "GetBundleName failed");
            }

            char* moduleName = nullptr;
            ret = OH_NativeBundle_GetModuleName(item, &moduleName);
            OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG,
                "OH_NativeBundle_GetModuleName ret=%{public}d moduleName=%{public}s", ret, moduleName ? moduleName : "(null)");
            if (ret != BUNDLE_MANAGER_ERROR_CODE_NO_ERROR) {
                OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, LOG_TAG, "GetModuleName failed");
            }

            char* abilityName = nullptr;
            ret = OH_NativeBundle_GetAbilityName(item, &abilityName);
            OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG,
                "OH_NativeBundle_GetAbilityName ret=%{public}d abilityName=%{public}s", ret, abilityName ? abilityName : "(null)");
            if (ret != BUNDLE_MANAGER_ERROR_CODE_NO_ERROR) {
                OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, LOG_TAG, "GetAbilityName failed");
            }

            char* label = nullptr;
            ret = OH_NativeBundle_GetLabel(item, &label);
            OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG,
                "OH_NativeBundle_GetLabel ret=%{public}d label=%{public}s", ret, label ? label : "(null)");
            if (ret != BUNDLE_MANAGER_ERROR_CODE_NO_ERROR) {
                OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, LOG_TAG, "GetLabel failed");
            }

            int appIndex = -1;
            ret = OH_NativeBundle_GetAppIndex(item, &appIndex);
            OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG,
                "OH_NativeBundle_GetAppIndex ret=%{public}d appIndex=%{public}d", ret, appIndex);
            if (ret != BUNDLE_MANAGER_ERROR_CODE_NO_ERROR) {
                OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, LOG_TAG, "GetAppIndex failed");
            }

            bool isDefault = false;
            ret = OH_NativeBundle_CheckDefaultApp(item, &isDefault);
            OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG,
                "OH_NativeBundle_CheckDefaultApp ret=%{public}d isDefault=%{public}d", ret, static_cast<int>(isDefault));
            if (ret != BUNDLE_MANAGER_ERROR_CODE_NO_ERROR) {
                OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, LOG_TAG, "CheckDefaultApp failed");
            }

            ArkUI_DrawableDescriptor* drawableIcon = nullptr;
            ret = OH_NativeBundle_GetDrawableDescriptor(item, &drawableIcon);
            OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, LOG_TAG,
                "OH_NativeBundle_GetDrawableDescriptor ret=%{public}d drawableIcon=%{public}p", ret, static_cast<void*>(drawableIcon));
            if (ret != BUNDLE_MANAGER_ERROR_CODE_NO_ERROR) {
                OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, LOG_TAG, "GetDrawableDescriptor failed");
            }
        }
        OH_AbilityResourceInfo_Destroy(abilityResourceInfo, count);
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
