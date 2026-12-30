#include <jni.h>
#include <clogger.h>

#ifdef __cplusplus
extern "C"
{
#endif

#define TAG "MyJNI"

JNIEXPORT void JNICALL Java_com_ellaclub_clogger_MyJNI_testPrint(JNIEnv *env, jobject thiz) {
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
