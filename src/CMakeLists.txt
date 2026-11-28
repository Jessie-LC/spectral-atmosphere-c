cmake_MINIMUM_required(VERSION 3.30)
project(COPENGLWINDOW)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_compile_definitions(UNICODE _UNICODE _CRT_SECURE_NO_WARNINGS)

add_executable(CGLW)
target_compile_features(CGLW PUBLIC c_std_23)

include_directories(
    AFTER 
    "${CMAKE_SOURCE_DIR}/../external/opengl"
)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(CGLW PRIVATE -mavx2 -mfma -O3 -fno-fast-math)
    target_link_libraries(
        CGLW PUBLIC
        kernel32.lib
        gdi32.lib
        user32.lib
        opengl32.lib
    )
else()
    target_compile_options(CGLW PRIVATE -g -mavx2 -mfma)
    target_link_libraries(
        CGLW PUBLIC
        kernel32.lib
        user32.lib
        opengl32.lib
    )
endif()

target_sources(
    CGLW PRIVATE
    main.c
)

target_link_directories(
    CGLW PRIVATE
    "C:/Program Files (x86)/Windows Kits/10/Lib/10.0.26100.0/ucrt/x64"
    "C:/Program Files (x86)/Windows Kits/10/Lib/10.0.26100.0/um/x64"
)

target_include_directories(
    CGLW PRIVATE
    "/usr/share/libc/v1"
    "C:/Program Files (x86)/Windows Kits/10/Include/10.0.26100.0/ucrt"
    "C:/Program Files (x86)/Windows Kits/10/Include/10.0.26100.0/um"
    "../include"
)
