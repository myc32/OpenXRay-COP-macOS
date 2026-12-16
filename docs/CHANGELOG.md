# OpenXRay COP macOS ARM64 — Changelog

This changelog records project-specific work found in the local reconstruction materials. It is not a complete upstream OpenXRay changelog. Upstream changes that predate the local modifications are intentionally excluded.

The project is experimental and is an independent modification of OpenXRay for S.T.A.L.K.E.R.: Call of Pripyat on macOS Apple Silicon ARM64. It is not an official OpenXRay release and is not affiliated with or endorsed by GSC Game World. The current package is not established as stable.

## Status labels

- **Implemented** — the change is present in the inspected source tree.
- **Build verified** — a build containing the relevant code completed successfully; this does not imply runtime correctness.
- **Component tested** — a focused test of a component or API passed.
- **Gameplay tested** — a game process or gameplay scenario was exercised. This label does not mean it passed; failures are described explicitly.
- **Experimental** — work is exploratory or its behavior/result has not been established.
- **Unverified** — no adequate test evidence was found.
- **Reverted** — evidence shows the change was removed or replaced. No complete project-specific engine change was conclusively identified as reverted; see the LZO dependency note below.

## Development history

### Initial macOS gameplay and engine work — December 2026

The earliest retained game logs are from 11 December 2026, for build 10169 based on upstream commit `e97301304`. Those logs show actual gameplay/runtime activity and also record Lua object lifecycle assertions. The logs do not identify which later source changes fixed those failures, and they do not establish that the later reconstructed source is identical to the source used for those sessions.

On 13 December, local work was saved in `06671fa35` (“Save macOS gameplay and engine changes”), followed by commits for a detail-path A/B configuration header and `xrUnpacker`. Additional uncommitted changes accumulated in the source working copy. A separate `xray-16` working copy has a divergent/replayed local history and additional Release build tooling; matching files across the copies do not establish a shared development or build history.

### Debug and portable build iterations — 14–16 December 2026

- A Debug ARM64 reconstruction build completed 278/278 Ninja steps. The recorded compilation settings include `-Og`; this build was not launched as a game.
- An isolated portable build and install completed 1817/1817 steps. Seven manually run SDL, OpenGL, and dynamic-loading component tests passed.
- A separate portable Debug `-O2` configuration was used for a game package iteration. Logs record Lua, physics-position, and compressed-vector failures. No performance benchmark demonstrates an optimization benefit.
- The prepared package shares exact binary hashes with the `-O2` build output for `xr_3da` and 15 of 20 compared engine modules. Five modules differ, so the package is not a byte-for-byte copy of that build output.

## Changes by subsystem

### macOS / Apple Silicon ARM64

- Added or adjusted startup, window/device handling, platform-specific paths, and build configuration for macOS ARM64. **Implemented · Build verified**
- ARM64 binaries were identified in the portable audit. The component audit ran on an Apple M3. **Component tested**
- The reconstruction build records ARM64 and a macOS deployment target of 14.0, but SDL2-compat and SDL3 link warnings report a target of macOS 27.0. The engine's deployment flag alone does not establish that the packaged dependencies run on macOS 14. **Unverified**
- Changes to ODE quaternion/platform utility behavior are present in the local working tree. The relevant in-game behavior is not isolated by a saved regression test. **Implemented · Unverified**

Representative files: `CMakeLists.txt`, `cmake/XRay.Compiler.GNULike.cmake`, `src/xr_3da/entry_point.cpp`, `src/xrEngine/Device_mode.cpp`, `src/xrEngine/Device_Initialize.cpp`, `Externals/ode/ode/src/util.cpp`.

### Portable runtime and dependency loading

- Added portable build/staging configuration with the executable, runtime libraries, and `game/fsgame.ltx` arranged in a relocatable package layout. **Implemented · Build verified**
- Added loader-relative module lookup and RPATH handling. Portable audit checks found the executable RPATH `@loader_path/../lib`, `xrCore.dylib` RPATH `@loader_path`, and expected loader-relative dependency paths in inspected binaries. **Component tested**
- Staged SDL3 alias `libSDL3.dylib` points to `libSDL3.0.dylib`. Selected dependencies loaded successfully in the component test. **Component tested**
- Static dependency inspection does not prove every runtime-loaded path or prove that a complete game package launches successfully on a clean machine. **Unverified**

Representative files: `cmake/XRay.MacOSPortable.cmake`, `cmake/XRay.Build.cmake`, `CMakeLists.txt`, `src/xrCore/ModuleLookup.cpp`, `src/xrCore/LocatorAPI.cpp`, `src/xrCore/xrCore.cpp`, `src/xrEngine/x_ray.cpp`, `src/xr_3da/entry_point.cpp`.

### OpenGL / Rendering

- Adjusted GL initialization, texture handling, screenshot capture, and selected renderer paths for macOS OpenGL behavior. **Implemented · Build verified**
- The portable component audit created an SDL OpenGL context on Apple M3, reported `GL_VERSION 4.1 Metal - 91.7`, and successfully allocated and queried a 3D `GL_RG8` texture. **Component tested**
- The audit found 15 of 20 selected GL entry points; the required subset had zero missing functions. Optional functions were unavailable and some paths are guarded or use fallback code. **Component tested**
- Renderer initialization, in-engine shader compilation, main-menu rendering, and level rendering were not verified by the portable audit. **Unverified**
- Upstream already included macOS Apple GL work, including a dynamic sun-shadow fix. That upstream work is not claimed here as project-specific work.

Representative files: `src/Layers/xrRenderGL/glHW.cpp`, `src/Layers/xrRenderGL/glTexture.cpp`, `src/Layers/xrRenderGL/glr_screenshot.cpp`, `src/Layers/xrRender/SkeletonAnimated.cpp`, `src/Layers/xrRender/r__dsgraph_render.cpp`, `src/Layers/xrRender_R2/r2_R_sun_support.h`, `src/Layers/xrRender_R2/r3_R_rain.cpp`, `src/Layers/xrRender_R2/r3_rendertarget_draw_rain.cpp`.

### Physics

- Added/changed body, character, island, and interpolation handling, plus diagnostics for invalid positions. **Implemented · Build verified**
- Game logs record an invalid body position followed by an assertion in `PHElement.cpp`; this is evidence of an observed failure, not a successful fix. **Gameplay tested (failure observed)**
- A 17 December physics-fix directory contains copies of `IActivationShape.cpp` and `PHActivationShape.cpp`, but no corresponding rebuilt engine binary or passing test was found. **Experimental · Unverified**

Representative files: `src/xrPhysics/PHElement.cpp`, `src/xrPhysics/PHInterpolation.cpp`, `src/xrPhysics/PHSimpleCharacter.cpp`, `src/xrPhysics/PHIsland.cpp`, `src/xrPhysics/Physics.cpp`, `src/xrPhysics/PHActivationShape.cpp`, `src/xrGame/PHMovementControl.cpp`, `src/xrGame/CharacterPhysicsSupport.cpp`.

### AI / NPC / Detail paths

- Changed detail-path construction, smoothing, validation, and fallback logic, and added an A/B configuration header. **Implemented · Experimental**
- Added diagnostics that report trajectory construction failure when candidate circle-line trajectories fail level-graph validation. **Implemented · Gameplay tested (failure observed)**
- No saved A/B result or confirmed measure of improved path success, NPC behavior, or performance was found. **Unverified**

Representative files: `src/xrGame/detail_path_manager.cpp`, `src/xrGame/detail_path_manager.h`, `src/xrGame/detail_path_manager_smooth.cpp`, `src/xrGame/detail_path_builder.h`, `src/xrGame/detail_path_ab_test.h`, `src/xrGame/movement_manager.cpp`, `src/xrGame/movement_manager_game.cpp`, `src/xrGame/movement_manager_physic.cpp`, `src/xrGame/patrol_path_manager.cpp`.

### Gameplay

- Modified actor, input, HUD, weapon, ALife, inventory, movement, and game-session code. These are a set of local changes; the available evidence does not establish that every change is a completed fix. **Implemented · Experimental**
- Game logs show the engine reached gameplay activity, but also contain assertions and Lua failures. They do not prove a stable or complete playthrough of the prepared package. **Gameplay tested (failures observed)**
- No comprehensive gameplay regression suite or confirmed list of fixed gameplay bugs was found. **Unverified**

Representative files: `src/xrGame/Actor.cpp`, `src/xrGame/Level_input.cpp`, `src/xrGame/HudItem.cpp`, `src/xrGame/Explosive.cpp`, `src/xrGame/alife_storage_manager.cpp`, `src/xrGame/alife_dynamic_object.cpp`, `src/xrGame/alife_switch_manager.cpp`, `src/xrGame/WeaponKnife.cpp`, `src/xrGame/sound_player.cpp`, `src/xrGame/ui/UIActorMenu_action.cpp`.

### Save system and filesystem

- Changed filesystem locator behavior, runtime roots, serialization, and ALife storage handling. **Implemented · Build verified**
- The reconstruction includes a copied profile with 140 saved-game files and an isolated `fsgame.ltx` app-data root. These are preserved inputs, not proof that save loading was tested in the reconstructed build. **Unverified**
- Archive mounting, save loading, compatibility across different Call of Pripyat installations, and the exact required resource layout were not dynamically verified. **Unverified**

Representative files: `src/xrCore/LocatorAPI.cpp`, `src/xrCore/LocatorAPI.h`, `src/xrCore/FS.cpp`, `src/xrCore/xrCore.cpp`, `src/xrCore/xrstring.cpp`, `src/xrGame/alife_storage_manager.cpp`, `src/xrGame/alife_storage_manager.h`, `src/xrGame/fs_registrator_script.cpp`, `src/xrGame/saved_game_wrapper.cpp`.

### Network serialization

- Changed network common serialization, packet compression, and server update compression. **Implemented · Build verified**
- A game log records `_valid(vec)` failing in `pvCompress`, called by `NET_Packet::w_dir` through an explosive hit-packet path. **Gameplay tested (failure observed)**
- The logs do not establish that the malformed/invalid vector path was fixed in the prepared package. **Unverified**

Representative files: `src/xrNetServer/NET_Common.cpp`, `src/xrNetServer/NET_Compressor.cpp`, `src/xrGame/Level_network_compressed_updates.cpp`, `src/xrGame/xrServer_updates_compressor.cpp`, `src/xrGame/xrServer_updates_compressor.h`, `src/xrCore/_compressed_normal.cpp`.

### LZO1X

- Added an internal LZO1X encoder and decoder with bounded input/output handling, dictionary support, stream validation, and error reporting. The final ARM64 build and staging passed. **Implemented · Build verified**
- Final LZO1X validation passed: codec interoperability, encoder tests, decoder tests, CTest, sanitizer checks, an `xrCore` smoke test, and a Mach-O dependency audit. The checked final build has no external LZO references. **Component tested**
- Some intermediate builds used `liblzo2.2.dylib`; those are separate from the final ARM64 build using the internal implementation. The user subsequently launched and checked the game. **Gameplay tested**

Files: `src/xrCore/Compression/lzo1x_decoder.cpp`, `lzo1x_decoder.h`, `lzo1x_encoder.cpp`, `lzo1x_encoder.h`, `lzo_compressor.cpp`, `lzo_compressor.h`, `src/xrCore/Compression/tests/lzo1x_codec_test.cpp`; removed from the working tree: `cmake/FindLZO.cmake`.

### Build system and tools

- Added/changed CMake options and platform configuration for macOS ARM64, portable staging, dependency selection, and engine modules. **Implemented · Build verified**
- Saved build results: Debug reconstruction 278/278 Ninja steps; isolated portable audit build 1817/1817 steps and successful install. **Build verified**
- Added `xrUnpacker` source and updated `xrCompress`. The source and CMake registration are present, but inclusion in the prepared application package and utility tests were not established. **Implemented · Unverified**
- A separate `xray-16` copy includes Release build tooling and launcher/monitor scripts. It is not proven to be the source of the prepared package. **Experimental · Unverified**

Representative files: `CMakeLists.txt`, `cmake/XRay.Build.cmake`, `cmake/XRay.Compiler.GNULike.cmake`, `cmake/XRay.MacOSPortable.cmake`, `src/utils/CMakeLists.txt`, `src/utils/xrUnpacker/CMakeLists.txt`, `src/utils/xrUnpacker/main.cpp`, `src/utils/xrCompress/main.cpp`.

### Diagnostics

- Added engine statistics and diagnostic logging for rendering, physics, collision, and detail paths. **Implemented · Build verified**
- Diagnostic/game logs were useful for identifying path failures, invalid physics positions, Lua errors, and compressed-vector assertions. Their presence does not establish that those issues were fixed. **Gameplay tested (failures observed)**
- Some diagnostic/UI and custom HUD options are disabled in inspected CMake configurations; the exact set of diagnostic code active in every packaged module varies by build. **Unverified**

Representative files: `src/xrEngine/Stats.cpp`, `src/xrEngine/Stats.h`, `src/xrEngine/xr_collide_form.cpp`, `src/xrCore/log.cpp`, `src/xrCore/xrDebug.cpp`, `src/xrCore/xrDebug.h`, plus saved diagnostics under `evidence/`, `UserData/`, `runtime/`, `candidate-portable-working-debug/`, and `dist/`.

## Significant technical achievements

- Produced ARM64 Debug and isolated portable build/staging outputs from the reconstructed source tree.
- Validated selected loader-relative dependency paths and ARM64 component loading in a portable stage.
- Passed seven focused SDL/OpenGL/dynamic-loading tests on an Apple M3, including actual 3D texture storage allocation and verification.
- Implemented a project-local LZO1X encoder/decoder and connected the engine compressor to it; the final ARM64 build passed interoperability, encoder, decoder, CTest, sanitizer, `xrCore` smoke, and Mach-O dependency checks, with no external LZO references.
- Preserved enough source, build metadata, logs, and binary hashes to distinguish several build generations and to link most binaries in the prepared package to a specific Debug `-O2` output.

These achievements do not establish a fully working or stable game release.

## Known Issues

- Saved game logs show a physics body leaving valid level bounds and an assertion in `PHElement.cpp`.
- Saved game logs show an invalid direction reaching `pvCompress` through a hit packet generated during an explosive event.
- An `-O2` package log shows a Lua error, `No such operator defined`.
- Detail-path diagnostics show trajectory construction failures for at least one NPC/path case.
- Earlier logs show Lua game-object lifecycle assertions during object destruction.
- The prepared package's launch evidence is mixed and includes fatal errors; it is not shown to be stable.
- SDL2-compat and SDL3 build-target warnings mean macOS 14 compatibility is not established by the engine's deployment-target setting.
- The current package's `xrLuaJIT`, `xrLuabind`, `xrODE`, `xrOPCODE`, and `xrPhysics` binaries differ from the matching `build-debug-o2/output` files.

## Unverified Features

- Full engine launch and renderer initialization from the isolated portable audit staging directory.
- Main menu, in-engine shader discovery/compilation, sound initialization, level loading, and full gameplay on the prepared package.
- Stable save/load behavior and compatibility with different Call of Pripyat installations or resource layouts.
- Long-session stability, performance, sleep/resume, and input behavior.
- Compatibility across macOS versions, particularly macOS 14 given the recorded SDL dependency targets.
- Whether the 17 December physics changes were built and whether they fix the observed invalid-position failure.
- Measured performance benefit from the Debug `-O2` configuration.

## Build and Test Results

| Check | Result | Scope and limitation |
|---|---|---|
| ARM64 Debug Ninja build | **PASS — 278/278 steps** | Recorded in `RECONSTRUCTION-REPORT.md`; game was not launched from this reconstruction build. |
| Incremental Ninja dry run | **PASS — no work pending** | Build graph reported no rebuild work. |
| Isolated portable build | **PASS — 1817/1817 steps** | Recorded in `PORTABLE_AUDIT_REPORT.md`. |
| Portable install/staging | **PASS** | Staged executable, libraries, and `game/fsgame.ltx` were present. |
| `dlopen_test` | **PASS** | Selected dependencies and engine libraries. |
| `sdl_load_test` | **PASS** | SDL2-compat dynamic loading. |
| `sdl_api_test` | **PASS** | SDL init/quit. |
| `sdl_video_test` | **PASS** | Hidden window and OpenGL context creation. |
| `gl_capabilities_test` | **PASS** | Selected GL version, renderer, and texture-storage capabilities. |
| `gl_texture_storage_test` | **PASS** | Allocated and queried a 16×16×4 `GL_RG8` 3D texture. |
| `gl_api_audit` | **PASS** | 15/20 queried entry points available; required subset had zero missing. |
| CTest discovery | **0 tests found** | This is the separate portable audit configuration; its seven component checks were manual. It does not conflict with the passing CTest run in the final LZO1X ARM64 build. |
| Full portable game session | **NOT VERIFIED** | Full `xr_3da` launch from isolated audit staging and subsequent gameplay were not demonstrated. Other package logs contain fatal errors. |
| Final LZO1X ARM64 validation | **PASS** | Build and staging, codec interoperability, encoder and decoder tests, CTest, sanitizer checks, `xrCore` smoke test, and Mach-O dependency audit; no external LZO references in the checked build. |

## Reverted Changes

No complete project-specific engine change was conclusively identified as reverted in the available history. The external `FindLZO.cmake` lookup was removed as part of switching the current source to an internal LZO implementation; this is a dependency strategy replacement. The presence of backups and experimental copies alone is insufficient to label their contents reverted.

