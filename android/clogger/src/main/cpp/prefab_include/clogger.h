#ifndef _CLOGGER_PREFAB_H_
#define _CLOGGER_PREFAB_H_

#ifdef __cplusplus
extern "C" {
#endif

// Log level constants (kept in sync with lib/include/clogger_const.h)
#ifndef CLOGGER_LEVEL_DEBUG
#define CLOGGER_LEVEL_DEBUG   1
#endif
#ifndef CLOGGER_LEVEL_INFO
#define CLOGGER_LEVEL_INFO    2
#endif
#ifndef CLOGGER_LEVEL_VERBOSE
#define CLOGGER_LEVEL_VERBOSE 3
#endif
#ifndef CLOGGER_LEVEL_WARNING
#define CLOGGER_LEVEL_WARNING 4
#endif
#ifndef CLOGGER_LEVEL_ERROR
#define CLOGGER_LEVEL_ERROR   5
#endif
#ifndef CLOGGER_LEVEL_WTF
#define CLOGGER_LEVEL_WTF     6
#endif

// Default log type (kept in sync with lib/include/clogger_const.h)
#ifndef CLOGGER_TYPE
#define CLOGGER_TYPE "CLOGGER"
#endif

#ifndef CLOGGER_API
#if defined(__GNUC__) || defined(__clang__)
#define CLOGGER_API __attribute__((visibility("default")))
#else
#define CLOGGER_API
#endif
#endif

/**
 * Write a formatted log entry from native C/C++ code.
 *
 * Note: CLogger.init(...) must be called on the Java/Kotlin side before logging
 * so that log output callbacks (print / savefile / logan) are registered.
 *
 * @param src_type Log category/type (e.g. CLOGGER_TYPE)
 * @param level    Log level (CLOGGER_LEVEL_*)
 * @param src_tag  Log tag
 * @param fmt      printf-style format string
 */
CLOGGER_API void clogger_log(const char *src_type, int level, const char *src_tag, const char *fmt, ...);
CLOGGER_API void clogger_debug(const char *tag, const char *msg);
CLOGGER_API void clogger_info(const char *tag, const char *msg);
CLOGGER_API void clogger_verbose(const char *tag, const char *msg);
CLOGGER_API void clogger_warning(const char *tag, const char *msg);
CLOGGER_API void clogger_error(const char *tag, const char *msg);
CLOGGER_API void clogger_wtf(const char *tag, const char *msg);

#ifdef __cplusplus
}
#endif

#endif // _CLOGGER_PREFAB_H_
