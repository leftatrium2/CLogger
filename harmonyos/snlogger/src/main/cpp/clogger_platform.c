//
// Created on 2025/7/4.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "clogger_platform.h"

int is_main_thread(void) { return 0; }

int is_can_write_sdcard(const char *path) { return 0; }
