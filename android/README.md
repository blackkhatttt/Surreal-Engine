# Surreal Engine Android Sandbox

Android application shell for Surreal Engine. It loads the native C++ runtime through JNI and displays startup diagnostics.

## Current scope

- Android app targeting arm64-v8a, Android API 26 or newer.
- Native C++20 runtime linked into libSurrealAndroid.so.
- Basic diagnostic screen.
- Vulkan renderer and 3D viewport are not implemented yet.

## Build requirements

JDK 17, Android SDK, Android NDK 27.2.12479018, CMake 3.22.1 and Gradle 8.9.

From the repository root:

    cd android
    gradle :app:assembleDebug

APK output:

    android/app/build/outputs/apk/debug/app-debug.apk

GitHub Actions will build and publish the APK as a workflow artifact.
