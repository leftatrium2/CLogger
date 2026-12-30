cmake_minimum_required(VERSION 3.22.1)

project("clogger" LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(JNI_DIR ${CMAKE_CURRENT_SOURCE_DIR})
# 对应原 Android.mk 中的 ../../../lib（相对 src/main/cpp 为五级上级目录）
set(LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../../../../lib)
set(JNI_SRCS
        ${JNI_DIR}/clogger_jni.c
        ${JNI_DIR}/clogger_android_string.c
        ${JNI_DIR}/clogger_print.c
        ${JNI_DIR}/clogger_platform.c
)

set(CLOGGER_SRCS
        ${LIB_DIR}/src/clogger_message_queue.c
        ${LIB_DIR}/src/clogger.c
        ${LIB_DIR}/src/clogger_list.c
        ${LIB_DIR}/src/clogger_lock.c
        ${LIB_DIR}/src/clogger_logan.c
        ${LIB_DIR}/src/clogger_savefile.c
        ${LIB_DIR}/src/clogger_utils.c
        ${LIB_DIR}/src/clogger_ref.c
)

set(CLOGAN_SRCS
        ${LIB_DIR}/3rd/Clogan/aes_util.c
        ${LIB_DIR}/3rd/Clogan/base_util.c
        ${LIB_DIR}/3rd/Clogan/cJSON.c
        ${LIB_DIR}/3rd/Clogan/clogan_core.c
        ${LIB_DIR}/3rd/Clogan/console_util.c
        ${LIB_DIR}/3rd/Clogan/construct_data.c
        ${LIB_DIR}/3rd/Clogan/directory_util.c
        ${LIB_DIR}/3rd/Clogan/json_util.c
        ${LIB_DIR}/3rd/Clogan/mmap_util.c
        ${LIB_DIR}/3rd/Clogan/zlib_util.c
)

# Clogan 仅使用 mbedtls AES-CBC 接口，仅编译最小必需源文件以大幅缩减 .so 体积
set(MBEDTLS_SRCS
        ${LIB_DIR}/3rd/mbedtls/library/aes.c
        ${LIB_DIR}/3rd/mbedtls/library/aesni.c
        ${LIB_DIR}/3rd/mbedtls/library/padlock.c
)

add_library(${CMAKE_PROJECT_NAME} SHARED
        ${JNI_SRCS}
        ${CLOGGER_SRCS}
        ${CLOGAN_SRCS}
        ${MBEDTLS_SRCS}
)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
        ${JNI_DIR}
        ${LIB_DIR}/include
        ${LIB_DIR}/3rd/Clogan
        ${LIB_DIR}/3rd/mbedtls/include
)

# 如需开启 C 层内部调试日志，可临时补充 DEBUG 宏
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
        ANDROID
)

target_link_options(${CMAKE_PROJECT_NAME} PRIVATE
        "-Wl,-z,max-page-size=16384"
        "-Wl,--gc-sections"
)

target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE
        -fvisibility=hidden
        -ffunction-sections
        -fdata-sections
        $<$<COMPILE_LANGUAGE:C>:-Wno-error=implicit-function-declaration>
)

target_link_libraries(${CMAKE_PROJECT_NAME}
        android
        log
        z
)
