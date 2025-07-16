# the minimum version of CMake.
cmake_minimum_required(VERSION 3.5.0)
project(myNpmLib)

set(NATIVERENDER_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR})
message("NATIVERENDER_ROOT_PATH: ${NATIVERENDER_ROOT_PATH}")

message("${NATIVERENDER_ROOT_PATH}/../../../../../lib/src/clogger_logan.c")

set(CLOGGER
${NATIVERENDER_ROOT_PATH}/../../../../../lib/src/clogger_message_queue.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/src/clogger.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/src/clogger_list.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/src/clogger_lock.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/src/clogger_logan.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/src/clogger_savefile.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/src/clogger_utils.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/src/clogger_ref.c
)

set(CLOGAN
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/Clogan/aes_util.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/Clogan/base_util.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/Clogan/cJSON.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/Clogan/clogan_core.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/Clogan/console_util.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/Clogan/construct_data.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/Clogan/directory_util.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/Clogan/json_util.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/Clogan/mmap_util.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/Clogan/zlib_util.c
)

set(MBEDTLS
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/aes.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/aesni.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/arc4.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/asn1parse.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/asn1write.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/base64.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/bignum.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/blowfish.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/camellia.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ccm.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/certs.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/cipher.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/cipher_wrap.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/cmac.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ctr_drbg.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/debug.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/des.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/dhm.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ecdh.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ecdsa.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ecjpake.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ecp.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ecp_curves.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/entropy.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/entropy_poll.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/error.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/gcm.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/havege.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/hmac_drbg.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/md.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/md2.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/md4.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/md5.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/md_wrap.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/memory_buffer_alloc.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/net_sockets.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/oid.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/padlock.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/pem.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/pk.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/pk_wrap.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/pkcs11.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/pkcs12.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/pkcs5.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/pkparse.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/pkwrite.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/platform.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ripemd160.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/rsa.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/sha1.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/sha256.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/sha512.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ssl_cache.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ssl_ciphersuites.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ssl_cli.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ssl_cookie.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ssl_srv.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ssl_ticket.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/ssl_tls.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/threading.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/timing.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/version.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/version_features.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/x509.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/x509_create.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/x509_crl.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/x509_crt.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/x509_csr.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/x509write_crt.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/x509write_csr.c
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/library/xtea.c
)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_C_STANDARD 99)

set(CMAKE_C_FLAGS
"${CMAKE_C_FLAGS} -DDEBUG -Wno-implicit-function-declaration -Wno-pointer-sign -Wno-int-conversion -Wno-unused-command-line-argument"
)

set(CMAKE_CXX_FLAGS
"${CMAKE_CXX_FLAGS} -Wno-unused-command-line-argument"
)

if(DEFINED PACKAGE_FIND_FILE)
    include(${PACKAGE_FIND_FILE})
endif()

include_directories(${NATIVERENDER_ROOT_PATH}
${NATIVERENDER_ROOT_PATH}/include
${NATIVERENDER_ROOT_PATH}/../../../../../lib/include
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/Clogan
${NATIVERENDER_ROOT_PATH}/../../../../../lib/3rd/mbedtls/include
)

add_library(snlogger SHARED ${MBEDTLS} ${CLOGGER} ${CLOGAN} napi_init.cpp clogger_platform.c clogger_print.c )
target_link_libraries(snlogger PUBLIC libhilog_ndk.z.so libace_napi.z.so libz.so)