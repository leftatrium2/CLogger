cmake_minimum_required(VERSION 3.22.1)

project("clogger")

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

set(MBEDTLS_SRCS
        ${LIB_DIR}/3rd/mbedtls/library/aes.c
        ${LIB_DIR}/3rd/mbedtls/library/aesni.c
        ${LIB_DIR}/3rd/mbedtls/library/arc4.c
        ${LIB_DIR}/3rd/mbedtls/library/asn1parse.c
        ${LIB_DIR}/3rd/mbedtls/library/asn1write.c
        ${LIB_DIR}/3rd/mbedtls/library/base64.c
        ${LIB_DIR}/3rd/mbedtls/library/bignum.c
        ${LIB_DIR}/3rd/mbedtls/library/blowfish.c
        ${LIB_DIR}/3rd/mbedtls/library/camellia.c
        ${LIB_DIR}/3rd/mbedtls/library/ccm.c
        ${LIB_DIR}/3rd/mbedtls/library/certs.c
        ${LIB_DIR}/3rd/mbedtls/library/cipher.c
        ${LIB_DIR}/3rd/mbedtls/library/cipher_wrap.c
        ${LIB_DIR}/3rd/mbedtls/library/cmac.c
        ${LIB_DIR}/3rd/mbedtls/library/ctr_drbg.c
        ${LIB_DIR}/3rd/mbedtls/library/debug.c
        ${LIB_DIR}/3rd/mbedtls/library/des.c
        ${LIB_DIR}/3rd/mbedtls/library/dhm.c
        ${LIB_DIR}/3rd/mbedtls/library/ecdh.c
        ${LIB_DIR}/3rd/mbedtls/library/ecdsa.c
        ${LIB_DIR}/3rd/mbedtls/library/ecjpake.c
        ${LIB_DIR}/3rd/mbedtls/library/ecp.c
        ${LIB_DIR}/3rd/mbedtls/library/ecp_curves.c
        ${LIB_DIR}/3rd/mbedtls/library/entropy.c
        ${LIB_DIR}/3rd/mbedtls/library/entropy_poll.c
        ${LIB_DIR}/3rd/mbedtls/library/error.c
        ${LIB_DIR}/3rd/mbedtls/library/gcm.c
        ${LIB_DIR}/3rd/mbedtls/library/havege.c
        ${LIB_DIR}/3rd/mbedtls/library/hmac_drbg.c
        ${LIB_DIR}/3rd/mbedtls/library/md.c
        ${LIB_DIR}/3rd/mbedtls/library/md2.c
        ${LIB_DIR}/3rd/mbedtls/library/md4.c
        ${LIB_DIR}/3rd/mbedtls/library/md5.c
        ${LIB_DIR}/3rd/mbedtls/library/md_wrap.c
        ${LIB_DIR}/3rd/mbedtls/library/memory_buffer_alloc.c
        ${LIB_DIR}/3rd/mbedtls/library/net_sockets.c
        ${LIB_DIR}/3rd/mbedtls/library/oid.c
        ${LIB_DIR}/3rd/mbedtls/library/padlock.c
        ${LIB_DIR}/3rd/mbedtls/library/pem.c
        ${LIB_DIR}/3rd/mbedtls/library/pk.c
        ${LIB_DIR}/3rd/mbedtls/library/pk_wrap.c
        ${LIB_DIR}/3rd/mbedtls/library/pkcs11.c
        ${LIB_DIR}/3rd/mbedtls/library/pkcs12.c
        ${LIB_DIR}/3rd/mbedtls/library/pkcs5.c
        ${LIB_DIR}/3rd/mbedtls/library/pkparse.c
        ${LIB_DIR}/3rd/mbedtls/library/pkwrite.c
        ${LIB_DIR}/3rd/mbedtls/library/platform.c
        ${LIB_DIR}/3rd/mbedtls/library/ripemd160.c
        ${LIB_DIR}/3rd/mbedtls/library/rsa.c
        ${LIB_DIR}/3rd/mbedtls/library/sha1.c
        ${LIB_DIR}/3rd/mbedtls/library/sha256.c
        ${LIB_DIR}/3rd/mbedtls/library/sha512.c
        ${LIB_DIR}/3rd/mbedtls/library/ssl_cache.c
        ${LIB_DIR}/3rd/mbedtls/library/ssl_ciphersuites.c
        ${LIB_DIR}/3rd/mbedtls/library/ssl_cli.c
        ${LIB_DIR}/3rd/mbedtls/library/ssl_cookie.c
        ${LIB_DIR}/3rd/mbedtls/library/ssl_srv.c
        ${LIB_DIR}/3rd/mbedtls/library/ssl_ticket.c
        ${LIB_DIR}/3rd/mbedtls/library/ssl_tls.c
        ${LIB_DIR}/3rd/mbedtls/library/threading.c
        ${LIB_DIR}/3rd/mbedtls/library/timing.c
        ${LIB_DIR}/3rd/mbedtls/library/version.c
        ${LIB_DIR}/3rd/mbedtls/library/version_features.c
        ${LIB_DIR}/3rd/mbedtls/library/x509.c
        ${LIB_DIR}/3rd/mbedtls/library/x509_create.c
        ${LIB_DIR}/3rd/mbedtls/library/x509_crl.c
        ${LIB_DIR}/3rd/mbedtls/library/x509_crt.c
        ${LIB_DIR}/3rd/mbedtls/library/x509_csr.c
        ${LIB_DIR}/3rd/mbedtls/library/x509write_crt.c
        ${LIB_DIR}/3rd/mbedtls/library/x509write_csr.c
        ${LIB_DIR}/3rd/mbedtls/library/xtea.c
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
)

target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE
        $<$<COMPILE_LANGUAGE:C>:-Wno-error=implicit-function-declaration>
)

target_link_libraries(${CMAKE_PROJECT_NAME}
        android
        log
        z
)
