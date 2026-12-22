# Surreal Engine

**Surreal Engine** is an experimental, modular game engine targeting **Windows/Linux PC and Android**. Its planned visual development environment is **Flatmap**, which combines a native code editor with a Blueprint-style graph editor.

> Early development: this repository currently contains the first C++ core foundation. Rendering, physics, the editor, and Flatmap graph compilation are planned components, not implemented features yet.

## Project vision

- A modular C++ engine with a shared runtime for PC and Android.
- A 2D/3D editor with viewport, hierarchy, inspector, and asset browser.
- **Flatmap**: visual programming graphs that can target C++, C#, Java, or Lua.
- Native handwritten code support alongside visual graphs.
- Native asset formats such as `.suasset` and scene files such as `.suscene`.

## Repository layout

```text
Surreal-Engine/
├── include/Surreal/Core/   Public core headers
├── src/core/               Core implementation
├── apps/sandbox/           Small desktop test application
├── docs/                   Architecture and roadmap
├── tests/                  Automated tests (planned)
└── CMakeLists.txt
```

## Build the current core

Requirements:
- CMake 3.20+
- A C++20 compiler (Clang, GCC, or MSVC)

Desktop:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
./build/SurrealSandbox
```

On Windows, run `build\Debug\SurrealSandbox.exe` for a multi-configuration generator, or `build\SurrealSandbox.exe` for a single-configuration generator.

Android (Android NDK + CMake):

```bash
cmake -S . -B build-android \
  -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a \
  -DANDROID_PLATFORM=android-26 \
  -DSURREAL_BUILD_SANDBOX=OFF
cmake --build build-android
```

The Android configuration currently builds the engine core as a library. An Android application shell and platform services will be added in a later milestone.

## Current status

**Milestone 0 — Core foundation**
- [x] CMake project and C++20 configuration
- [x] Platform identification for desktop and Android
- [x] Minimal engine lifecycle
- [x] Desktop sandbox executable
- [ ] Automated tests
- [ ] Logging and diagnostics
- [ ] Renderer abstraction and Vulkan backend

See [docs/ROADMAP.md](docs/ROADMAP.md) for the planned milestones.

## License

GPL-3.0. See [LICENSE](LICENSE).
