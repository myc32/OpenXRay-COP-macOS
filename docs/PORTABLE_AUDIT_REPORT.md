# OpenXRay macOS ARM64 Portable Audit Report

**Date:** 2026-12-16  
**Platform:** MacBook Air M3 / Apple Silicon ARM64  
**Build:** isolated portable audit build  
**Status:** Portable build and component-level checks passed; full game runtime remains unverified.

## 1. Scope

This report records the portable build, staging, dependency, SDL compatibility, and OpenGL checks performed for the OpenXRay Call of Pripyat macOS Apple Silicon work.

It does not claim that the complete game has successfully launched or that a playable game session has been validated.

## 2. Build and staging

- Isolated build directory: `build-portable-audit`
- Staging prefix: `build-portable-audit/stage`
- Build command: `cmake --build "$BUILD" -j4`
- Install command: `cmake --install "$BUILD" --prefix "$STAGE"`
- Build completed: 1817/1817 steps.
- Install completed successfully.
- Main executable: `stage/bin/xr_3da`
- Runtime libraries: `stage/lib`
- Filesystem configuration present in staging: `stage/game/fsgame.ltx`

## 3. Architecture and dynamic dependencies

Validated artifacts included `xr_3da`, engine dylibs, SDL libraries, and supporting dependencies.

- Checked binaries and dylibs were identified as Mach-O ARM64.
- Engine library dependencies used `@rpath` / `@loader_path` paths where expected.
- Executable RPATH: `@loader_path/../lib`
- `xrCore.dylib` RPATH: `@loader_path`
- Dependency scan found no unexpected external dependency paths outside the accepted loader-relative paths and macOS system locations.
- SDL3 staging alias: `stage/lib/libSDL3.dylib` -> `libSDL3.0.dylib`.

These checks do not prove every possible runtime-loaded library path.

## 4. Manual regression tests

Seven manually compiled test executables were run from the staged library directory with `DYLD_LIBRARY_PATH` pointing to `stage/lib`.

| Test | Result | What it checks |
|---|---|---|
| `dlopen_test` | PASS | Loads selected dependencies and engine libraries |
| `sdl_load_test` | PASS | SDL2 compatibility library loads |
| `sdl_api_test` | PASS | SDL2 compatibility API initialization and shutdown |
| `sdl_video_test` | PASS | SDL video initialization, hidden OpenGL window and context creation |
| `gl_capabilities_test` | PASS | OpenGL version, renderer and texture-storage capabilities |
| `gl_texture_storage_test` | PASS | Actual 3D texture storage allocation and parameter verification |
| `gl_api_audit` | PASS | Availability of selected OpenGL entry points |

**Result: 7/7 manual tests passed.**

CTest discovery reported `Total Tests: 0` and `No tests were found`. Therefore, the result above is from the seven manually executed test programs, not from a CTest suite.

## 5. SDL and OpenGL observations

### SDL

- SDL2 compatibility version reported: `2.32.74`
- `SDL_Init(0)` succeeded.
- `SDL_Quit()` succeeded.
- SDL video initialized successfully.
- A hidden 640x480 OpenGL window and context were created.
- The SDL video test reported OpenGL context version 2.1.

### OpenGL on Apple M3

Reported context:
- `GL_VERSION`: `4.1 Metal - 91.7`
- `GL_RENDERER`: `Apple M3`

Texture storage:
- `GL_ARB_texture_storage`: YES
- `GL_EXT_texture_storage`: NO
- `glTexStorage3D`: AVAILABLE
- `glTexStorage3DEXT`: NULL

A real `GL_TEXTURE_3D` allocation using dimensions 16x16x4 and internal format `GL_RG8` succeeded. Width, height, depth and internal format were queried and verified.

### Selected API availability

The audit found 15 of 20 queried entry points available. The audit's required subset had zero missing functions.

Unavailable optional entry points included:
- `glBindVertexBuffer`
- `glVertexAttribBinding`
- `glVertexAttribFormat`
- `glBindSamplers`
- `glDebugMessageCallback`

Source inspection found:
- Vertex-attrib-binding calls guarded by `GLAD_GL_ARB_vertex_attrib_binding`.
- The non-extension path uses `glBindBuffer(GL_ARRAY_BUFFER, ...)` and `SetGLVertexPointer(...)`.
- `glBindSamplers` appeared as a TODO comment; the actual sampler path loops over individual bindings.
- `glDebugMessageCallback` is guarded by a pointer check and compiled only under `DEBUG`.

This is a targeted compatibility review, not proof that every renderer code path is safe.

## 6. What is not yet verified

The following remain untested:

- Full `xr_3da` launch.
- Renderer initialization inside the actual engine.
- Game resource discovery at runtime.
- Shader loading and compilation in the engine.
- Main menu rendering.
- Sound initialization in the game.
- Level loading and gameplay.
- Long-session stability, performance, sleep/resume, and input edge cases.

## 7. Recommended next test sequence

1. Run a read-only preflight of the game installation, `fsgame.ltx`, staged executable, staged libraries, shaders, and required resource directories.
2. Launch the staged `xr_3da` with the game installation as working directory and an explicit absolute `-fsltx` path, capturing stdout/stderr and the engine log.
3. If renderer initialization succeeds, inspect the main menu.
4. Start a new game and validate level loading, rendering, audio, input, and stability.
5. Record every failure with the exact command, log, and reproduction steps before changing source code.

Do not overwrite or modify the original game installation during these tests. Prefer a separate test copy or verified symlink-based resource layout.

## 8. Conclusion

The isolated portable ARM64 build and the seven manual component-level regression tests passed on the Apple M3.

**Current conclusion:** portable packaging, selected dynamic dependencies, SDL2 compatibility, and selected OpenGL functionality are validated. Full game runtime compatibility is not yet established and requires the staged engine launch and subsequent in-game tests.
