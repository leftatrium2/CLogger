# Keep JNI entry class and native methods registered dynamically in JNI_OnLoad
-keep class com.ellaclub.clogger.utils.CLoggerJNIHelper {
    native <methods>;
}
