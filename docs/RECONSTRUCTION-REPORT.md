# Debug reconstruction report

## Result

The ARM64 Debug `all` target built successfully with Ninja: 278/278 steps.
An incremental Ninja dry run reports no work. The game has not been started.
This is a reconstruction from Working Baseline, not proof of identity with the
source or binaries used during the successful playthrough.

## Source and dependencies

- Source: Working Baseline repository, HEAD `cee974e4404bd7e1d919a5ab2a59659ae7fe8c8f`.
  The successful playthrough was reported as build 10169 based on `e97301304`;
  exact source identity with that playthrough is not established.
- GameSpy submodule `eb1e41cafc89e31e55df40d499d38a06557e5c04` retains its
  uncommitted `gsThreadMacOSX.c` change. Its preserved patch is
  `evidence/gamespy-working-tree.patch`, SHA-256
  `d54f9265d76650594440b1285c5afaa7608bae1dc8b695b462e60572417d882c`.
- LuaJIT submodule `5a5cd82e435a7b08d61b4e0af887493d24d9eca1` was copied
  separately to `luajit/` and selected through `LUAJIT_DIR`. CMake invoked
  `make clean` in that separate copy, not the snapshot or source submodule.
  No files matching that clean target were present there beforehand.
- Apple Clang 21.0.0, CMake 4.5.1, Ninja 1.13.2 and macOS SDK 27.2 match the
  recorded version information. Historical SDK byte identity is unverified.
- Saved Homebrew library and CMake files: all 62 regular files match the
  installed copies by SHA-256. Full current packages of the recorded versions
  were also copied to `dependencies/`; historical header hashes were not saved,
  so their historical byte identity is unverified. The build and resulting
  binaries currently use `/opt/homebrew`, not the copied dependencies.
- Versions: SDL2-compat 2.32.74, SDL3 3.4.18, libogg 1.3.6, libvorbis 1.3.7,
  theora 1.2.0, jpeg-turbo 3.2.1, lzo 2.10.

## Build configuration

Debug, Ninja, ARM64, Unity, deployment target 14.0, `DEBUG`, `_DEBUG`,
`XRAY_EXCEPTIONS=1`, LuaJIT, and `-Og` were verified in the generated
compilation commands. For xrGame, xrEngine, xrRender_GL and xrLuaJIT the
observed macro, optimization, language and deployment flags match those in the
saved compilation database. LuaJIT additionally uses its historical `-O3`.
LuaJIT's internal host-tool build uses Release as specified by its existing
CMake scripts; this is not a Release build of the game.

Configuration reports build `1.6.02.10172` and commit `cee974e44`. The build ID
is date-derived, unlike the historically reported 10169. Build warnings include
the linker warning that the installed SDL2-compat library targets macOS 27.0
while the engine targets 14.0; SDL3 also targets 27.0. Thus the 14.0 engine
deployment flag does not establish that these dependencies run on macOS 14.

Logs and commands: `evidence/configure.log`, `evidence/build.log`, and
`build/compile_commands.json`.

## Binary comparisons

All 21 saved executable and dylib counterparts exist and are ARM64. None has
the same whole-file SHA-256 as its saved historical counterpart. Full hashes:
`evidence/binary-sha256-comparison.tsv`.

The `__TEXT,__text` section is identical for xrAPI and xrLuaJIT, and differs
for the other 19 binaries; full section hashes and sizes are in
`evidence/macho-text-comparison.tsv`. The section sizes of xr_3da, xrEngine,
xrGame and xrRender_GL are unchanged, but their contents differ. Changes in
paths, build metadata, addresses, debug information and source state may
contribute; these comparisons do not establish which differences affect
behavior. Mach-O UUIDs differ for those four binaries. Their direct linked
dependency name sets, and those of the other compared binaries, match the
saved counterparts.

The built engine libraries use rpaths inside this reconstruction and
`/opt/homebrew/lib`; no link or rpath points to the original source tree,
Runtime, Release, Working Baseline, or active appdata. Static inspection
cannot prove which libraries will actually be loaded at runtime.

## Runtime and profile

The saved Runtime loose files and the saved levels, localization, multiplayer,
patch and resource archive directories were copied under `runtime/`. The 27
game `.db*` archives are present. `runtime/gamedata/shaders/gl` is an internal
symlink to this reconstruction's 444 saved source GL shader files. No Runtime
or profile symlink points outside the reconstruction.

`runtime/fsgame.ltx` differs from the saved copy only in `$app_data_root$`,
which points to this reconstruction's `UserData/`. The copied profile contains
the saved `user.ltx`, caches and 140 saved-game files; old logs were not copied
and a fresh `UserData/logs/` was created. The saved profile selects
`renderer_r3`. Profile settings were captured after the successful playthrough
and are not proven identical to those used during it.

All 24,996 regular files in the Working Baseline SHA-256 manifest were
verified before copying. The copied source, Runtime, profile and archives
include 24,729 files verified against that manifest. After the build, all
10,008 manifested source files were rechecked in both the baseline and the
reconstruction with no discrepancies. The game has not been run, so archive
mount order, save loading, renderer behavior and the observed regressions have
not been tested.

The original game, existing Runtime, active appdata, existing Debug/Release
binaries and Working Baseline were not targeted for writes. One oversized
tool response was automatically offloaded by the tool infrastructure outside
the requested workspace:
`/var/folders/9p/q3lvwpb959b27176_bgjqxgh0000gn/T/1797249790678-copilot-tool-output-35289-581a21e9-f536-4c54-808c-a72fff8b684c.txt`.
It was not removed, in accordance with the no-deletion instruction.

## Manual test only

Do not use the historical `Launch_OpenXRay_COP.command`: its default paths
point to the existing Runtime and active profile. From Terminal, use:

```sh
cd /Users/myc/Documents/XRAY/OpenXRay-Debug-Reconstruction/runtime
env HOME=/Users/myc/Documents/XRAY/OpenXRay-Debug-Reconstruction/home \
  TMPDIR=/Users/myc/Documents/XRAY/OpenXRay-Debug-Reconstruction/tmp/ \
  /Users/myc/Documents/XRAY/OpenXRay-Debug-Reconstruction/bin/arm64/Debug/xr_3da \
  -fsltx fsgame.ltx \
  -overlaypath /Users/myc/Documents/XRAY/OpenXRay-Debug-Reconstruction/UserData \
  -unique_logs
```

Inspect the new log in `UserData/logs/` for the actual filesystem roots,
archive registration, renderer, and loaded shader paths before assessing a
copied save. This procedure has not itself been run or dynamically verified.
System components such as macOS crash reporting may write outside the
workspace; the engine's configured game and profile paths are isolated.
