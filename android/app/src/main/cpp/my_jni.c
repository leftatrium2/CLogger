#include <stdio.h>
#include <jni.h>
#include <android/log.h>
#include <unistd.h>
#include <dlfcn.h>
#include "clogger.h"
#include "my_jni_util.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define TAG "MyJNI"

    static void *_fp;
    static void (*func)(const char *src_type, int level, const char *src_tag, const char *fmt, ...);

    static void call_log(const char *src_type, int level, const char *src_tag, const char *msg)
    {
        if (!_fp || !func)
        {
            if (!_fp)
            {
                _fp = dlopen("libclogger.so", RTLD_NOW);
                if (!_fp)
                {
                    __android_log_print(ANDROID_LOG_ERROR, TAG, "dlopen error, error no:%s", dlerror());
                    return;
                }
            }
            dlerror();
            func = dlsym(_fp, "clogger_log");
            const char *err_msg = dlerror();
            if (err_msg != NULL || func == NULL)
            {
                __android_log_print(ANDROID_LOG_ERROR, TAG, "dlsym error, msg:%s", err_msg ? err_msg : "symbol is null");
                func = NULL;
                return;
            }
        }
        func(src_type, level, src_tag, "%s", msg);
    }

    static void clogger_debug(const char *tag, const char *msg)
    {
        call_log(CLOGGER_TYPE, CLOGGER_LEVEL_DEBUG, tag, msg);
    }

    static void clogger_info(const char *tag, const char *msg)
    {
        call_log(CLOGGER_TYPE, CLOGGER_LEVEL_INFO, tag, msg);
    }

    static void clogger_verbose(const char *tag, const char *msg)
    {
        call_log(CLOGGER_TYPE, CLOGGER_LEVEL_VERBOSE, tag, msg);
    }

    static void clogger_warning(const char *tag, const char *msg)
    {
        call_log(CLOGGER_TYPE, CLOGGER_LEVEL_WARNING, tag, msg);
    }

    static void clogger_error(const char *tag, const char *msg)
    {
        call_log(CLOGGER_TYPE, CLOGGER_LEVEL_ERROR, tag, msg);
    }

    static void clogger_wtf(const char *tag, const char *msg)
    {
        call_log(CLOGGER_TYPE, CLOGGER_LEVEL_WTF, tag, msg);
    }

    JNIEXPORT void JNICALL Java_com_ellaclub_clogger_MyJNI_testPrint(JNIEnv *env, jobject thiz)
    {
        clogger_debug(TAG, "hello debug log!");
        clogger_info(TAG, "hello info log!");
        clogger_verbose(TAG, "hello verbose log!");
        clogger_warning(TAG, "hello warning log!");
        clogger_error(TAG, "hello error log!");
        clogger_wtf(TAG, "hello wtf log!");
    }

#ifdef __cplusplus
}
#endif