# OpenXRay COP macOS Engine Patches

Focused unified patches for project-specific OpenXRay worktree changes from OpenXRay-Debug-Reconstruction/source and xray-16. Both copies share upstream base e973013044fd9afcfa4eb214a811988d14b71a0d (origin/dev). These are patches, not a complete engine checkout; source paths are preserved. Review and apply only to a matching base.

This is an independent modified OpenXRay engine for S.T.A.L.K.E.R.: Call of Pripyat on macOS Apple Silicon, not an official OpenXRay or GSC Game World release.

## Patch index and status

### ai-detail-paths.patch

AI navigation, detail paths, patrol/movement and space restriction changes including A/B configuration. Status: implementation/experiments; no new A/B or gameplay run was performed here.

Included paths: 20. Full paths and hunks are in the patch.

### build-system-utilities.patch

Build/test wiring, spatial/explosion test sources, xrCompress/xrUnpacker utilities, script-engine changes and macOS release launcher/probes. Status: source/build integration diffs; targets were not rebuilt here.

Included paths: 27. Full paths and hunks are in the patch.

### diagnostics-audio.patch

Diagnostics/process-monitor utilities and audio/UI support changes. Status: source found; no tests were run for publication.

Included paths: 8. Full paths and hunks are in the patch.

### gameplay-save-network.patch

Call of Pripyat gameplay, UI, save/filesystem and network serialization/compression changes from non-conflicting files. Status: worktree changes; compatibility and multiplayer/save regression coverage remain unverified here.

Included paths: 46. Full paths and hunks are in the patch.

### macos-portable-runtime.patch

Portable macOS runtime/dependency layout, CMake setup, filesystem/startup integration and command-line handling. Status: present in worktrees; build/runtime verification is not repeated here.

Included paths: 42. Full paths and hunks are in the patch.

### opengl-rendering.patch

OpenGL/rendering, presentation, screenshot, texture/shader-resource, rain/render paths and shader-release helper changes. Status: implementation diffs; no clean rebuild or broad graphics compatibility test was run for publication.

Included paths: 18. Full paths and hunks are in the patch.

### physics-collision.patch

Physics/collision and character/interpolation changes. Status: implementation diffs; no new physics gameplay regression test was run here.

Included paths: 9. Full paths and hunks are in the patch.

## Divergent files withheld from patches

These files differ between the current worktrees. Neither version is included. SHA-256 identifies each current file.

| Source path | source SHA-256 | xray-16 SHA-256 | Observed difference |
|---|---|---|---|
| .vscode/launch.json | ebae942e43ede7b2b8aa3ada27e206f267236530afaa097badf97e574cd40f2c | 8bdfa2e4a757388942a3349d6cac9fafe3ae6a34fb13f99137c0ad0dc023f5ec | Debug target and working-directory setup differs; editor-local file excluded. |
| Externals/LuaJIT-proj/CMakeLists.txt | 1fc66069e2ba1c209b6e978c41ca60da5f73df36b5cfcd4c2bbb0d38c858affe | 9f487e5560f7cd31082ca5087464bf484c6939f226972ad169ef027d923f3e64 | Portable-mode cleanup guard differs from older cleanup logic; third-party integration. |
| src/Layers/xrRenderGL/glHW.cpp | a092697d5178fe30ecfe81cb58b0882bc62b4650a1ee01a24f74ad1dff7f46da | 26880ff3a1fe45b6180cca87d273fb135d6ff22e8c1e4bef2678cfda018997fd | source contains additional presentation geometry diagnostics. |
| src/xrCore/LocatorAPI.cpp | 22c760350f65b8b1a75650f4739a999b4b14da9c42afc82b0f8580721fd583fe | 8684b01d871c023e72d5ed7a0f9685deee2602e2451262568a34262fea4bbd87 | Portable/app-data alias resolution and validation differ. |
| src/xrCore/xrDebug.cpp | 8338cc398c0ce2a45aef121db400fbb01d7621fcde4b600db370f8ba3ea81081 | defe682a0b0a2da8eca4f01749da41cbfe711a93f9f66a56c73fdace8f897703 | source adds recoverable assertion implementation. |
| src/xrEngine/Device_mode.cpp | 7a9b11997337e0290513220d39128c68c35d0a4a16b4d0f3d4ac51ab08ba703d | 57ee23678a565402657f4828188ed010c5d4ab290786590b0f7be06b1423bab8 | source includes Apple fullscreen presentation-mode selection. |
| src/xrEngine/Stats.cpp | 91bc95d9334fec96934725590ade5b9784c21a089495745d5c2f6c11fc31d4b7 | 6685db6d83a13a569d8cd7a99f5871134987dbc04bc326194077485f99262539 | Conditional debug red-text behavior differs. |
| src/xrEngine/editor_base.cpp | 33f83fc8ae616a3f20debb57576e734c742ad30776be2db4e3d59304b3167438 | 47c519086e8ad9122d9f10a757eae77ee80d0380579f305ec4080d9aa6031f41 | Diagnostic UI/focus/double-click behavior differs. |
| src/xrEngine/x_ray.cpp | 08d1967d7bfcaef1bb4484c4aca85c3f6795fbfcb386be34784769959a1b44c0 | b28280bb20fa25248f24441e7725a1b5ccd8561ea6f7a00dd22e1f59c41dc8b1 | Portable startup/filesystem handling differs from release input-capture environment changes. |
| src/xrEngine/x_ray.h | a449bd61ae4a0bdb9bb34da47bf9885b74b1f3a5308bb5be265c9ffe2f4a18d9 | 59acb31dc9122a7c3d5a46c963fd2fd5d63adf6b69977f3cc316b9122f590578 | Associated startup declarations differ. |
| src/xrGame/CMakeLists.txt | 924864a7cff85b5679ef5beaa6902217d8fcae1a8007b1476b4b7f55e6fa0c25 | b53a2136bc5ffab1722ad58352702756c9ceba2486b3fba6a3965c197d8b6428 | Standalone test target/options differ. |
| src/xrGame/Level_input.cpp | f4c524a62676de59a59ce796d709fd57d5d1abcdbe769511cb04c9291ed69198 | 2b8d59cf280b29c72653eba6996b69f77db6580a0a53993bf9ee8dda21757ade | Input, diagnostics, and save-related behavior diverges substantially. |
| src/xrGame/alife_storage_manager.cpp | 1894fe9d2f05521ac865008d45650d5e387e1052420e7c665bb09fb16c3cd467 | 9b1d172dbe38947d39c6b4ea017e52b8444f64cc6f5f9906e8779b5a3afda8f2 | Save compression/error handling and rollback checks differ. |
| src/xrGame/console_commands.cpp | cbfc8ac823026fbe91185dc26d93ea827f0524e02d31a9fc8a2d9c62786dbf99 | 82e61218e90a5fae4ee806522318864d9202fff5f9d86ada0e860fb922ccfc4e | Save naming/screenshot handling differs; xray-16 also contains a debug exoskeleton HUD experiment. |
| src/xrGame/player_hud.cpp | 63a9bef317c5a8ed1df3f4803c441f48f1352d942c8f0ccb4e3c2bb17c6c5422 | 7db82f3786e06cacbbea47d3bb108225d3c76e8fd6bee23d08b4776b6988546a | HUD behavior differs; xray-16 contains the debug exoskeleton HUD experiment. |

The differing local log xrUnpacker_Abdul Musaev.log is excluded as a log. The local .gitignore edit is also omitted as workspace-specific configuration. The gameplay/save patch retains the working-tree autosave prefix Abdul_Musaev; review that project-specific string if it is not intended for public use. Resolve the listed source conflicts before claiming the patch set covers those files.

## Exclusions and review notes

- The LZO1X codec implementation and direct xrCore wrapper/CMake integration are omitted because they are already in the earlier repository commit; those files remain unchanged. Independent network/save caller error-handling and xrCompress utility changes are retained where they are part of the broader engine/utility diffs and rely on the published codec API.
- Excluded: unchanged upstream source, game resources and res/gamedata scripts/shaders, user settings/saves, logs/backups (including editor/debug snapshots), binaries, app bundles, build products, third-party trees, and personal launch config.
- OpenXRay-derived diffs remain subject to the project license and notices. Third-party dependency source was not copied.
- Status describes worktree contents, not stable gameplay or successful builds. No builds/tests were run for this publication.
- Review patch prerequisites against their base; some rely on portable or test options from another patch.
