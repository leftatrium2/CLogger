cmake_minimum_required(VERSION 3.22.1)

project("app")

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(JNI_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../../../../lib)

add_library(${CMAKE_PROJECT_NAME} SHARED
    ${JNI_DIR}/my_jni.c
    ${JNI_DIR}/my_jni_util.c
)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    ${JNI_DIR}
    ${LIB_DIR}/include
)

target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE
    $<$<COMPILE_LANGUAGE:C>:-Wno-error=implicit-function-declaration>
)

target_link_options(${CMAKE_PROJECT_NAME} PRIVATE
    "-Wl,-z,max-page-size=16384"
)

target_link_libraries(${CMAKE_PROJECT_NAME}
    log
)
