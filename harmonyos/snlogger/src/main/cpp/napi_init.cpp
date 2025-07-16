#include "napi/native_api.h"
#include <string>
extern "C" {
#include "clogger_logan.h"
#include "clogger_print.h"
#include "clogger_savefile.h"
}

static napi_value nativeCLoggerLoganInit(napi_env env, napi_callback_info info) {
    size_t argc = 0;
    napi_value args[6] = {nullptr};
    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);
    clogger_internal_e("nativeCLoggerLoganInit start...\n");
    // dirPath
    size_t length = 0;
    napi_status status = napi_get_value_string_utf8(env, args[0], nullptr, 0, &length);
    if (status != napi_ok) {
        return nullptr;
    }
    char *cachePath = new char[length + 1];
    std::memset(cachePath, 0, length + 1);
    napi_get_value_string_utf8(env, args[0], cachePath, length + 1, &length);
    clogger_internal_e("nativeCLoggerLoganInit cache path: %s\n", cachePath);
    // dirPath
    length = 0;
    status = napi_get_value_string_utf8(env, args[1], nullptr, 0, &length);
    if (status != napi_ok) {
        return nullptr;
    }
    char *dirPath = new char[length + 1];
    std::memset(dirPath, 0, length + 1);
    napi_get_value_string_utf8(env, args[1], dirPath, length + 1, &length);
    clogger_internal_e("nativeCLoggerLoganInit file path: %s\n", dirPath);
    // maxFile
    int maxFile = 0;
    napi_get_value_int32(env, args[2], &maxFile);
    // maxDay
    int maxDay = 0;
    napi_get_value_int32(env, args[3], &maxDay);
    // isDebug
    bool isDebug = false;
    napi_get_value_bool(env, args[4], &isDebug);
    // loganUseFakeTime
    bool loganUseFakeTime = false;
    napi_get_value_bool(env, args[5], &loganUseFakeTime);
    // 调用
    clogger_logan_init(cachePath, dirPath, maxFile, maxDay, isDebug, loganUseFakeTime);
    // 释放
    delete[] dirPath;
    delete[] cachePath;
    return nullptr;
}

static napi_value nativeCLoggerSaveFileInit(napi_env env, napi_callback_info info) {
    size_t argc = 0;
    napi_value args[1] = {nullptr};
    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);
    clogger_internal_e("nativeCLoggerSaveFileInit start...\n");
    size_t length = 0;
    napi_status status = napi_get_value_string_utf8(env, args[0], nullptr, 0, &length);
    if (status != napi_ok) {
        return nullptr;
    }
    char *path = new char[length + 1];
    std::memset(path, 0, length + 1);
    napi_get_value_string_utf8(env, args[0], path, length + 1, &length);
    clogger_internal_e("nativeCLoggerSaveFileInit log path: %s\n", path);
    clogger_savefile_init(path);
    delete[] path;
    return nullptr;
}
static napi_value nativeCLoggerPrintInit(napi_env env, napi_callback_info info) {
    clogger_print_init();
    return nullptr;
}
static napi_value nativeCLoggerLoganDestroy(napi_env env, napi_callback_info info) { return nullptr; }
static napi_value nativeCLoggerFileDestroy(napi_env env, napi_callback_info info) { return nullptr; }
static napi_value nativeSaveFileEnable(napi_env env, napi_callback_info info) { return nullptr; }
static napi_value nativeLoganEnable(napi_env env, napi_callback_info info) { return nullptr; }

static napi_value nativeSavefileLogV(napi_env env, napi_callback_info info) { return nullptr; }
static napi_value nativeSavefileLogD(napi_env env, napi_callback_info info) { return nullptr; }
static napi_value nativeSavefileLogI(napi_env env, napi_callback_info info) { return nullptr; }
static napi_value nativeSavefileLogW(napi_env env, napi_callback_info info) { return nullptr; }
static napi_value nativeSavefileLogE(napi_env env, napi_callback_info info) { return nullptr; }
static napi_value nativeLoganLogV(napi_env env, napi_callback_info info) { return nullptr; }
static napi_value nativeLoganLogD(napi_env env, napi_callback_info info) { return nullptr; }
static napi_value nativeLoganLogI(napi_env env, napi_callback_info info) { return nullptr; }
static napi_value nativeLoganLogW(napi_env env, napi_callback_info info) { return nullptr; }
static napi_value nativeLoganLogE(napi_env env, napi_callback_info info) { return nullptr; }

EXTERN_C_START
static napi_value Init(napi_env env, napi_value exports) {
    napi_property_descriptor desc[] = {
        {"nativeCLoggerLoganInit", nullptr, nativeCLoggerLoganInit, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"nativeCLoggerSaveFileInit", nullptr, nativeCLoggerSaveFileInit, nullptr, nullptr, nullptr, napi_default,
         nullptr},
        {"nativeCLoggerPrintInit", nullptr, nativeCLoggerPrintInit, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"nativeCLoggerLoganDestroy", nullptr, nativeCLoggerLoganDestroy, nullptr, nullptr, nullptr, napi_default,
         nullptr},
        {"nativeCLoggerFileDestroy", nullptr, nativeCLoggerFileDestroy, nullptr, nullptr, nullptr, napi_default,
         nullptr},
        {"nativeSaveFileEnable", nullptr, nativeSaveFileEnable, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"nativeLoganEnable", nullptr, nativeLoganEnable, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"nativeSavefileLogV", nullptr, nativeSavefileLogV, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"nativeSavefileLogD", nullptr, nativeSavefileLogD, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"nativeSavefileLogI", nullptr, nativeSavefileLogI, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"nativeSavefileLogW", nullptr, nativeSavefileLogW, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"nativeSavefileLogE", nullptr, nativeSavefileLogE, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"nativeLoganLogV", nullptr, nativeLoganLogV, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"nativeLoganLogD", nullptr, nativeLoganLogD, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"nativeLoganLogI", nullptr, nativeLoganLogI, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"nativeLoganLogW", nullptr, nativeLoganLogW, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"nativeLoganLogE", nullptr, nativeLoganLogE, nullptr, nullptr, nullptr, napi_default, nullptr}};
    napi_define_properties(env, exports, sizeof(desc) / sizeof(desc[0]), desc);
    return exports;
}
EXTERN_C_END

static napi_module demoModule = {
    .nm_version = 1,
    .nm_flags = 0,
    .nm_filename = nullptr,
    .nm_register_func = Init,
    .nm_modname = "snlogger",
    .nm_priv = ((void *)0),
    .reserved = {0},
};

extern "C" __attribute__((constructor)) void RegisterSnloggerModule(void) { napi_module_register(&demoModule); }
