# Worktree Conflict Resolution Report

**Date:** 2026-12-17  
**Scope:** the 15 divergent paths listed in the previous patches README. The review compared current file hashes, Git history, diffs against the common base, saved build metadata and artifact timestamps. No source tree was modified and no build was run.

## Executive summary

For the portable project patch set, the source worktree is the canonical baseline: it is the source directory named by the saved portable CMake configuration and contains the explicit portable runtime interface. I selected its version for 12 paths and the project LuaJIT CMake wrapper. For x_ray.cpp and x_ray.h I combined the portable startup/API from source with narrowly independent splash safety and member initialization changes from xray-16. The xray-16 Release-only argv helper was omitted because the portable argv parser already handles the -i option.

This selection does not prove the selected file hashes produced the prepared dist executable. Saved builds lack source-hash manifests, some source files were modified after the portable audit build, and the prepared executable did not match the inspected build executables. The per-file patch status and remaining alternatives are recorded below.

## Repositories, shared base, and history

- source: /Users/myc/Documents/XRAY/OpenXRay-Debug-Reconstruction/source, HEAD cee974e4404bd7e1d919a5ab2a59659ae7fe8c8f.
- xray-16: /Users/myc/Documents/XRAY/xray-16, HEAD 084e5da153b4bb5c0f5c0b6f0a6b741b00c5fe39.
- Both worktrees share upstream base e973013044fd9afcfa4eb214a811988d14b71a0d (origin/dev).
- Both contain their local “Save macOS gameplay and engine changes” commit (06671fa35 in source, 64d49b9df in xray-16). xray-16 additionally contains 084e5da15 “Prepare macOS Release build tooling”; source has later local detail-path configuration and xrUnpacker commits.
- Most chosen source variants are current source working-tree changes beyond its HEAD, not a committed resolution. xray-16’s Release-oriented differences are mostly part of 084e5da15. The hashes below identify the exact worktree alternatives; they are not Git blob hashes or compiler input hashes.

## Build and artifact evidence

| Saved configuration or artifact | What it establishes | Limitation |
|---|---|---|
| OpenXRay-Debug-Reconstruction/build-portable-audit/CMakeCache.txt | CMAKE_HOME_DIRECTORY is the source tree; Debug, ARM64, XRAY_MACOS_PORTABLE=ON, deployment target 27.0. The portable audit report records 1817/1817 build steps, successful staging, and seven separate component checks. | CTest discovery found zero tests. Several current source file mtimes are after the portable objects. No source hash manifest ties every selected current file to that build. |
| OpenXRay-Debug-Reconstruction/build/CMakeCache.txt | CMAKE_HOME_DIRECTORY is source; Debug, ARM64, portable mode OFF. Reconstruction report records 278/278 steps. Build output exists later on Dec 16. | Not the portable configuration. Report says this reconstructed game was not launched. No source hash manifest. |
| xray-16/build-perf-release/CMakeCache.txt | Release, ARM64, portable mode OFF, source directory xray-16. | This build predates the 084e5da15 commit timestamp and cannot verify its Release-tooling changes. |
| xray-16/build/CMakeCache.txt and .ninja_log | Debug, ARM64, portable mode OFF, source directory xray-16. Unity build/link outputs around 16:27–16:29 Dec 16 postdate 084e5da15 and show compilation of many current files. | Unity objects do not record per-input hashes. The glHW renderer unity object was older and does not verify its current variant. This is not a portable build. |
| Prepared dist/.../bin/xr_3da | SHA-256 e45eff046bf924a7dcfa83ffe5148a765eadc697013537ea8df37f18164cb82f. | Not identical to source Debug d456f657c6522cfcc56a83621b9b9f414f639fd3fca2f6a4a856b8f86dbd3909, xray-16 Debug 0f82e8fe766f678e1e14f7a06add3fb3e6042482f1281718d8e7dbe002fd9c3a, xray-16 Release 6b3c25dea62892ee9e22c7623f93977010e43c3ad3b9435384f0b97e73f51058, or portable audit 04d7db381678ccd0341cd1a3209815fb2964204600f411b2941a749dd278ed80. Binary identity does not resolve the source variant. |

Build presence proves that a worktree/configuration was compiled, not that its behavior passed gameplay checks or that the exact current file hash is in the prepared binary. No new build or test was run for this resolution.

## Per-file comparison and decision

The 14 patches in patches/worktree-resolution/ each retain the original source path and target the common upstream base. The editor launch file is excluded by request.

| Source path | Decision | source SHA-256 | xray-16 SHA-256 | Rationale and status |
|---|---|---|---|---|
| .vscode/launch.json | Excluded | ebae942e43ede7b2b8aa3ada27e206f267236530afaa097badf97e574cd40f2c | 8bdfa2e4a757388942a3349d6cac9fafe3ae6a34fb13f99137c0ad0dc023f5ec | Editor-local debugger target/cwd, not a runtime or engine change. |
| Externals/LuaJIT-proj/CMakeLists.txt | Select source | 1fc66069e2ba1c209b6e978c41ca60da5f73df36b5cfcd4c2bbb0d38c858affe | 9f487e5560f7cd31082ca5087464bf484c6939f226972ad169ef027d923f3e64 | Project CMake wrapper only: remove machine-specific SDK, avoid make clean in portable mode, use configured LuaJIT source copy. |
| src/Layers/xrRenderGL/glHW.cpp | Select source | a092697d5178fe30ecfe81cb58b0882bc62b4650a1ee01a24f74ad1dff7f46da | 26880ff3a1fe45b6180cca87d273fb135d6ff22e8c1e4bef2678cfda018997fd | Keeps Apple drawable-size blit/viewport handling and bounded display diagnostics; xray-16 removes them. |
| src/xrCore/LocatorAPI.cpp | Select source | 22c760350f65b8b1a75650f4739a999b4b14da9c42afc82b0f8580721fd583fe | 8684b01d871c023e72d5ed7a0f9685deee2602e2451262568a34262fea4bbd87 | Portable absolute app-data aliases, validation, safer glob scanning, path bounds and archive decode checks. xray-16 uses a distinct Release isolated-profile layout; not safely combined without defining profile precedence. |
| src/xrCore/xrDebug.cpp | Select source | 8338cc398c0ce2a45aef121db400fbb01d7621fcde4b600db370f8ba3ea81081 | defe682a0b0a2da8eca4f01749da41cbfe711a93f9f66a56c73fdace8f897703 | Adds project Recoverable assertion logger; xray-16 removes it. No retained focused pass record for this exact version. |
| src/xrEngine/Device_mode.cpp | Select source | 7a9b11997337e0290513220d39128c68c35d0a4a16b4d0f3d4ac51ab08ba703d | 57ee23678a565402657f4828188ed010c5d4ab290786590b0f7be06b1423bab8 | Retains Apple fullscreen display-mode selection and high-DPI sizing; xray-16 returns to generic sizing. |
| src/xrEngine/Stats.cpp | Select source | 91bc95d9334fec96934725590ade5b9784c21a089495745d5c2f6c11fc31d4b7 | 6685db6d83a13a569d8cd7a99f5871134987dbc04bc326194077485f99262539 | Honors XRAY_DISABLE_DIAGNOSTIC_UI compile option; alternate checks only the command-line flag. |
| src/xrEngine/editor_base.cpp | Select source | 33f83fc8ae616a3f20debb57576e734c742ad30776be2db4e3d59304b3167438 | 47c519086e8ad9122d9f10a757eae77ee80d0380579f305ec4080d9aa6031f41 | Honors diagnostic UI disable and focus-aware editor switching. |
| src/xrEngine/x_ray.cpp | Merge source portable path + xray splash safety | 08d1967d7bfcaef1bb4484c4aca85c3f6795fbfcb386be34784769959a1b44c0 | b28280bb20fa25248f24441e7725a1b5ccd8561ea6f7a00dd22e1f59c41dc8b1 | Portable argument parser/filesystem startup from source plus xray-16 splash window/surface failure cleanup. Release-only global argv helper omitted as redundant to portable argv parsing. Not rebuilt after merge. |
| src/xrEngine/x_ray.h | Merge source API + xray state initialization | a449bd61ae4a0bdb9bb34da47bf9885b74b1f3a5308bb5be265c9ffe2f4a18d9 | 59acb31dc9122a7c3d5a46c963fd2fd5d63adf6b69977f3cc316b9122f590578 | Keeps portable constructor and initializes atomic exit flag/splash surface. Release-only helper declaration omitted. Not rebuilt after merge. |
| src/xrGame/CMakeLists.txt | Select source | 924864a7cff85b5679ef5beaa6902217d8fcae1a8007b1476b4b7f55e6fa0c25 | b53a2136bc5ffab1722ad58352702756c9ceba2486b3fba6a3965c197d8b6428 | Retains explosion-test target, diagnostic/HUD compile switches, Apple iconv linkage; alternate removes them. |
| src/xrGame/Level_input.cpp | Select source | f4c524a62676de59a59ce796d709fd57d5d1abcdbe769511cb04c9291ed69198 | 2b8d59cf280b29c72653eba6996b69f77db6580a0a53993bf9ee8dda21757ade | Retains diagnostic UI compile guards and project input/save behavior; xray-16 strips developer controls for its release-oriented update. |
| src/xrGame/alife_storage_manager.cpp | Select source | 1894fe9d2f05521ac865008d45650d5e387e1052420e7c665bb09fb16c3cd467 | 9b1d172dbe38947d39c6b4ea017e52b8444f64cc6f5f9906e8779b5a3afda8f2 | Retains CP1251/UTF-8 save-name normalization plus compression/decompression validation and rollback; alternate removes several guards. |
| src/xrGame/console_commands.cpp | Select source; omit xray-16 experiment | cbfc8ac823026fbe91185dc26d93ea827f0524e02d31a9fc8a2d9c62786dbf99 | 82e61218e90a5fae4ee806522318864d9202fff5f9d86ada0e860fb922ccfc4e | Keeps source save command/screenshot behavior. Alternate adds debug exoskeleton HUD controls, with no evidence of validation. |
| src/xrGame/player_hud.cpp | Select source; omit xray-16 experiment | 63a9bef317c5a8ed1df3f4803c441f48f1352d942c8f0ccb4e3c2bb17c6c5422 | 7db82f3786e06cacbbea47d3bb108225d3c76e8fd6bee23d08b4776b6988546a | Keeps configurable project HUD path and anchor reset. Alternate adds debug exoskeleton experiment not confirmed by saved tests. |

### Subsystem review details

- **Portable dependency loading:** Externals/LuaJIT-proj/CMakeLists.txt is project-owned CMake integration glue, not LuaJIT library source. The source variant removes a machine-specific Xcode SDK path, avoids make clean in portable mode, and uses the configured LuaJIT source copy. This fits the portable configure layout; the external library implementation is not included.
- **Filesystem and profile paths:** source LocatorAPI.cpp validates absolute writable user-data aliases, escapes glob metacharacters, checks path lengths and stat failures, and verifies archive decompression size. xray-16 instead introduces -isolated_user_profile with a relative ../UserData root for a distinct Release packaging flow. These interfaces were not merged because precedence and interaction with explicit -overlaypath/fsgame aliases are not established. The portable source interface is selected; the alternative is retained by hash and description.
- **Startup:** the merged x_ray.cpp keeps source’s explicit portable argument handling for filesystem path, overlay, console config, startup/load commands and -i; it adds xray-16’s checks for splash window creation and surface drawing. The Release-only process-global argv helper is omitted because it duplicates the selected parser’s -i check. The merged h/cpp were not rebuilt.
- **Rendering/windowing:** source glHW.cpp preserves Apple drawable-size presentation and viewport reset plus bounded diagnostics. Device_mode.cpp preserves Apple display-mode selection and high-DPI scaling. xray-16 removes those branches. Source-based Debug compilation is evidence of compile use, not a renderer runtime pass.
- **Diagnostics/UI:** source xrDebug.cpp adds the Recoverable assertion logger; source Stats.cpp and editor_base.cpp honor the diagnostic UI option; source Level_input.cpp gates developer input. Their current exact behavior has no retained isolated regression result.
- **Saves/gameplay:** source alife_storage_manager.cpp contains CP1251/UTF-8 filename normalization and additional save compression/decompression validation and rollback. xray-16 drops several failure checks. The source console/HUD variant keeps the configurable project HUD path and save screenshot behavior. xray-16’s debug exoskeleton HUD commands/adjustments have no saved confirmation and are excluded, not silently merged.
- **Editor settings:** .vscode/launch.json remains excluded. Both hashes are recorded above for traceability.

## Published patch files

- patches/worktree-resolution/lua-jit-portable-build.patch
- patches/worktree-resolution/gl-presentation-and-diagnostics.patch
- patches/worktree-resolution/portable-filesystem-locator.patch
- patches/worktree-resolution/recoverable-assertion-logging.patch
- patches/worktree-resolution/macos-display-mode.patch
- patches/worktree-resolution/diagnostic-ui-stats.patch
- patches/worktree-resolution/diagnostic-editor-ui.patch
- patches/worktree-resolution/portable-startup-and-safe-splash.patch — merged, not rebuilt
- patches/worktree-resolution/portable-startup-state.patch — merged, not rebuilt
- patches/worktree-resolution/game-test-and-options-cmake.patch
- patches/worktree-resolution/game-input-diagnostics.patch
- patches/worktree-resolution/save-filesystem-and-compression-hardening.patch
- patches/worktree-resolution/save-console-commands.patch
- patches/worktree-resolution/configurable-weapon-hud.patch

These are patch files only; no full engine checkout, game resources, shaders, scripts, binaries, app bundles or build directories are included. The LuaJIT path is only the project’s CMake wrapper delta, not third-party implementation code.

## Verification limits

Patch syntax was checked without applying the patches or building. No build, CTest run, gameplay session, or binary was created. The portable and Debug build metadata identify the source roots and configurations, but no saved source hash manifest maps every conflicting current file to the prepared package. The version selection is therefore a documented portable-project choice based on the available build configuration and code purpose, not a cryptographic reconstruction of the prepared executable.
