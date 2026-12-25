#include <jni.h>
#include <android/looper.h>
#include <string.h>
#include <stddef.h>
#include <unistd.h>
#include "clogger_const.h"
#include "clogger_platform.h"
#include "clogger_android_string.h"
#include "clogger_jni.h"
#include "clogger_print.h"
#include "clogger_utils.h"

int is_main_thread(void)
{
    return getpid() == gettid();
}

static jclass g_stat_cls;
static jmethodID g_stat_construct_id;
static jmethodID g_get_block_size_id;
static jmethodID g_get_available_block_id;

int is_can_write_sdcard(const char *path)
{
    if (path == NULL)
    {
        clogger_internal_e("is_sdcard_can_write,the path is NULL");
        return 0;
    }
    JNIEnv *env = snlogger_attach_env();
    /*
    StatFs stat = new StatFs(this.mPath);
            long blockSize = (long)stat.getBlockSize();
            long availableBlocks = (long)stat.getAvailableBlocks();
            long total = availableBlocks * blockSize;
            if (total > this.mMinSDCard) {
                item = true;
            }
    */
    int len = strlen(path);
    if (len == 0)
    {
        clogger_internal_e("the path is empty!");
        return 0;
    }
    jstring str_path = clogger_string_to_jstring(env, path);
    if (g_stat_cls == NULL)
    {
        jclass local_stat_cls = (*env)->FindClass(env, "android/os/StatFs");
        if (local_stat_cls == NULL)
        {
            (*env)->DeleteLocalRef(env, str_path);
            return 0;
        }
        g_stat_cls = (jclass)(*env)->NewGlobalRef(env, local_stat_cls);
        (*env)->DeleteLocalRef(env, local_stat_cls);
    }
    if (g_stat_construct_id == NULL)
    {
        g_stat_construct_id = (*env)->GetMethodID(env, g_stat_cls, "<init>", "(Ljava/lang/String;)V");
    }
    jobject stat_obj = (*env)->NewObject(env, g_stat_cls, g_stat_construct_id, str_path);
    if (g_get_block_size_id == NULL)
    {
        g_get_block_size_id = (*env)->GetMethodID(env, g_stat_cls, "getBlockSize", "()I");
    }
    jlong block_size = (jlong)(*env)->CallIntMethod(env, stat_obj, g_get_block_size_id);
    if (g_get_available_block_id == NULL)
    {
        g_get_available_block_id = (*env)->GetMethodID(env, g_stat_cls, "getAvailableBlocks", "()I");
    }
    jlong available_block_size = (jlong)(*env)->CallIntMethod(env, stat_obj, g_get_available_block_id);
    long long total_size = available_block_size * block_size;
    clogger_internal_e("is_sdcard_can_write,total_size:%lld,MIN_SDCARD:%d", total_size, MIN_SDCARD);
    // release
    (*env)->DeleteLocalRef(env, stat_obj);
    (*env)->DeleteLocalRef(env, str_path);
    return (total_size > MIN_SDCARD);
}