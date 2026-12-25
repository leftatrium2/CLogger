cmake_minimum_required(VERSION 3.22.1)

project("app")

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(${CMAKE_PROJECT_NAME} SHARED
    my_jni.c
)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../../../lib/include
)

target_link_options(${CMAKE_PROJECT_NAME} PRIVATE
    "-Wl,-z,max-page-size=16384"
)

target_link_libraries(${CMAKE_PROJECT_NAME}
    log
)
