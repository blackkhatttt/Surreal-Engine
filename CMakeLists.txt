cmake_minimum_required(VERSION 3.20)

project(SurrealEngine
    VERSION 0.2.0
    DESCRIPTION "A modular C++ game engine for PC and Android"
    LANGUAGES CXX
)

option(SURREAL_BUILD_SANDBOX "Build the desktop sandbox application" ON)

if(ANDROID)
    set(SURREAL_BUILD_SANDBOX OFF CACHE BOOL "Desktop sandbox is unavailable on Android" FORCE)
endif()

add_library(SurrealCore STATIC
    src/core/Engine.cpp
    src/core/Logger.cpp
    src/core/ModuleManager.cpp
)

add_library(Surreal::Core ALIAS SurrealCore)

target_include_directories(SurrealCore
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(SurrealCore PUBLIC cxx_std_20)

if(MSVC)
    target_compile_options(SurrealCore PRIVATE /W4 /permissive-)
else()
    target_compile_options(SurrealCore PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(ANDROID)
    add_library(SurrealAndroid SHARED
        apps/android/jni/SurrealAndroid.cpp
    )
    target_link_libraries(SurrealAndroid PRIVATE Surreal::Core)
    target_compile_features(SurrealAndroid PRIVATE cxx_std_20)
endif()

if(SURREAL_BUILD_SANDBOX)
    add_executable(SurrealSandbox
        apps/sandbox/main.cpp
    )
    target_link_libraries(SurrealSandbox PRIVATE Surreal::Core)
endif()
