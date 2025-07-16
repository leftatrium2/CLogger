//
// Created on 2025/7/4.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "clogger_print.h"
#include "clogger.h"
#include "clogger_ref.h"
#include "hilog/log.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#ifndef LOG_DOMAIN
#define LOG_DOMAIN 0x200
#endif

#ifndef CLOGGER_INTERNAL_TAG
#define CLOGGER_INTERNAL_TAG "CLOGGER"
#define LOG_TAG "CLOGGER"
#endif

void clogger_print_logv(const clogger_ref *ref) { OH_LOG_INFO(LOG_APP, "%s", ref->log); }

void clogger_print_logd(const clogger_ref *ref) { OH_LOG_DEBUG(LOG_APP, "%s", ref->log); }

void clogger_print_logi(const clogger_ref *ref) { OH_LOG_INFO(LOG_APP, "%s", ref->log); }

void clogger_print_logw(const clogger_ref *ref) { OH_LOG_WARN(LOG_APP, "%s", ref->log); }

void clogger_print_loge(const clogger_ref *ref) { OH_LOG_ERROR(LOG_APP, "%s", ref->log); }

void clogger_internal_e(const char *fmt, ...) {
#ifdef DEBUG
    va_list ap;
    va_start(ap, fmt);
    char buff[CLOGGER_SIZE];
    memset(&buff, 0, CLOGGER_SIZE);
    vsnprintf(buff, CLOGGER_SIZE - 1, fmt, ap);
    OH_LOG_ERROR(LOG_APP, "%s", buff);
    va_end(ap);
#endif
}

void clogger_print_init() {}
