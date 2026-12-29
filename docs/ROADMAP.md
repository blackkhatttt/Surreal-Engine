# Surreal Engine — Roadmap

This roadmap describes the intended architecture. Items are not implemented until marked complete.

## Product boundaries

- **Surreal Engine** — runtime, renderer, physics, audio, scene and asset systems.
- **Flatmap** — the IDE and visual programming environment. It also supports ordinary handwritten C++, C#, Java, and Lua.
- **Flatmap Graph** — the node graph system; it is part of Flatmap, not a separate product or language.

## Planned architecture

```text
Flatmap IDE
  ├── Native Code Editor
  ├── Visual Graph Editor
  ├── Scene Viewport
  ├── Hierarchy / Inspector
  └── Asset Browser
          |
          v
Flatmap Graph Compiler
  ├── Graph Parser
  ├── Type Checker
  ├── Intermediate Representation
  └── Code Generators (C++, C#, Java, Lua)
          |
          v
Surreal Engine
  ├── Core
  ├── Platform
  ├── Graphics
  ├── Scene / ECS
  ├── Assets (.suasset)
  ├── Physics
  ├── Audio
  └── Runtime
```

## Milestones

### 0. Core foundation — in progress
- [x] CMake + C++20 project
- [x] PC and Android platform detection
- [x] Minimal engine lifecycle
- [x] Desktop sandbox
- [x] Logging and diagnostics foundation
- [x] Android sandbox shell and JNI bridge
- [x] Interactive event dispatcher diagnostic check
- [ ] Automated unit-test foundation

### 1. Platform and application layer
- [ ] Window and input abstraction for desktop
- [x] Android application shell using the NDK
- Application lifecycle and event dispatch
- File-system and asset-path abstraction

### 2. Graphics
- Renderer interface independent of graphics API
- Vulkan backend as the primary modern backend
- Device capability detection and validation
- Swapchain, command submission, resources and shaders
- Android and desktop surface integration

Vulkan is the planned primary renderer. The implementation will be capability-driven; a fallback backend can be evaluated later if device coverage requires it.

### 3. World and assets
- Entity/component scene model
- Scene files (.suscene)
- Asset database and import pipeline
- Character, camera, light, mesh and material asset types
- Native asset format (.suasset), versioned and validated

### 4. Flatmap integration
- Node graph model and typed pins
- Execution and data connections
- Object references to scene and asset instances
- Asset Graph and Scene Graph
- Graph validation and debugging
- Generated source stored as build artifacts, not hand-edited source

### 5. Flatmap language targets
- C++ first-class native target
- C# target
- Java target
- Lua target
- Shared type system and documented compatibility limits

### 6. Production tools
- Integrated 3D viewport, hierarchy, inspector and content browser
- Build profiles for PC and Android
- Packaging, diagnostics and profiling
