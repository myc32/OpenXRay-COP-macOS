# LZO1X Final Implementation Audit

**Audit scope:** read-only inspection of the project reconstruction, the `source` and `xray-16` working trees, saved CMake/build/test artifacts, and the prepared ARM64 package.

**No build or test was run for this audit.** Existing binaries were inspected with static tools only. No source, configuration, binary, or other project file was changed as part of the audit; this report is the only file created.

## Executive conclusion

The `source` working tree contains a substantive in-tree LZO1X encoder and decoder, `lzo_compressor.cpp` calls them, and its current CMake files do not require or link `liblzo2` for `xrCore`. The prepared package at `dist/OpenXRay-GitHub-Prepared/OpenXRay-macOS-ARM64` contains 28 inspected Mach-O files, all ARM64; static dependency inspection found no `liblzo2`/`lzo2` load command. Its `xrCore.dylib` SHA-256 matches the `xrCore.dylib` in the saved `build-debug-o2/output` directory.

However, the saved evidence does **not** establish that this exact source state and binary were the artifacts used for the previously reported final LZO1X PASS suite. All available CMake caches with an LZO test option have `XRAY_BUILD_LZO_TESTS=OFF`; the O2 cache also has `XRAY_USE_ASAN=OFF`, and its saved CTest log lists only `spatial_ray` and `explosion_recovery`. No LZO test executable, LZO-specific `LastTest.log`, sanitizer report, `xrCore` smoke log, or final test-build manifest was found in the reconstruction directory. The user-reported PASS results are recorded as reported results, not independently verified by retained raw evidence.

The two source trees are not equivalent: `source` has the internal codec files as untracked files, while `/Users/myc/Documents/XRAY/xray-16` lacks the encoder, decoder, and codec tests and retains the upstream-style `lzo_compressor.cpp` calls into `lzo/lzo1x.h`.

**Decision:** the implementation and prepared package's lack of an external LZO load dependency are directly confirmed. The exact source-to-final-test-build correspondence and the reported test passes cannot be independently confirmed from saved artifacts. Do not describe the final LZO test suite as independently audited until its build configuration and raw test records are preserved. Publishing the code also requires resolving the missing file-level authorship/provenance information described below.

## 1. Encoder and decoder implementation

The following files exist in `/Users/myc/Documents/XRAY/OpenXRay-Debug-Reconstruction/source/src/xrCore/Compression/`:

- `lzo1x_encoder.h` and `lzo1x_encoder.cpp`
- `lzo1x_decoder.h` and `lzo1x_decoder.cpp`
- `lzo_compressor.h` and `lzo_compressor.cpp`

The encoder is an implementation, not a stub. `StalkerDB::Lzo1xEncoder::encode` builds LZO1X literal and match sequences, has a fast and high-compression mode, accepts a history dictionary, caps dictionary distance, enforces an output capacity, and reports failure through an error string. Its source is approximately 200 lines.

The decoder is also substantive. `StalkerDB::Lzo1xDecoder::decode` handles the LZO1X M1–M4 match/literal forms, an optional dictionary and exact-output-size mode, checks truncated input and invalid look-behind distances, validates the end marker/trailing bytes, and reports errors. Its source is approximately 300 lines.

The implementations are in namespace `StalkerDB`; their public interfaces use standard integer, string, and vector types. No external LZO header is included by either implementation file.

## 2. Integration into the engine

In `source/src/xrCore/Compression/lzo_compressor.cpp`:

- `lzo_compress_dict` constructs `StalkerDB::Lzo1xEncoder` and calls `encode`.
- `lzo_decompress_dict` constructs `StalkerDB::Lzo1xDecoder` and calls `decode`.
- `workMem` is unused by the internal implementation; `lzo_initialize()` returns the internal success code and `lzo_get_workmem_size()` returns zero.
- Failed operations return `LZO_CODEC_ERROR`, log a diagnostic, and set output size to zero.

`source/src/xrCore/CMakeLists.txt` adds both codec implementation files to `xrCore`. Its `target_link_libraries(xrCore ...)` no longer contains `LZO::LZO`. The working-tree diff also shows removal of `#include "lzo/lzo1x.h"` and the old calls to `lzo1x_999_compress_dict`, `lzo1x_decompress_dict_safe`, `lzo_init`, and `LZO1X_999_MEM_COMPRESS`.

## 3. CMake and external dependency status

### Current `source` configuration

- `cmake/FindLZO.cmake` is deleted in the `source` working tree.
- The current CMake files contain no required `find_package(LZO)` or `LZO::LZO` link for `xrCore`.
- The codec source files are explicitly listed in `src/xrCore/CMakeLists.txt`.
- The top-level `XRAY_BUILD_LZO_TESTS` option defaults to `OFF`. When enabled, CMake adds `lzo1x_codec_test` and registers it with CTest.
- The standalone test includes `<lzo/lzo1x.h>` only inside `#ifdef LZO_TEST_ORACLE`. This is an optional reference-implementation mode, not a required engine dependency. The current CMake block does not itself define `LZO_TEST_ORACLE` or link an oracle library.
- The old LZO headers and static/import libraries remain under `source/sdk/include/lzo/` and `source/sdk/libraries/`. Their presence is legacy SDK content; it does not by itself mean the current portable engine target links them.

### Saved configurations are from different build generations

The retained caches show why search results for LZO cannot be treated as one configuration:

| Artifact | Saved configuration/evidence | What it establishes |
|---|---|---|
| `build/CMakeCache.txt` | `LZO_INCLUDE_DIR=/opt/homebrew/include`, `LZO_LIBRARY=/opt/homebrew/lib/liblzo2.dylib`, `XRAY_BUILD_LZO_TESTS=OFF`; `XRAY_MACOS_PORTABLE=OFF` | An older configured build retained an external LZO library and did not enable the codec test. |
| `build-portable-audit/stage/` | Contains `lib/liblzo2.2.dylib`; its CTest log is empty | This is an earlier portable stage, not evidence for the final internal-codec test configuration. |
| `dist/OpenXRay Call of Pripyat — macOS ARM64 Portable/` and candidate packages | Contain `liblzo2.2.dylib` | These are intermediate packages with the external library. |
| `tmp/ray-hit-fix-20261216/build-debug-o2/CMakeCache.txt` | ARM64, portable ON, `XRAY_BUILD_LZO_TESTS=OFF`, `XRAY_USE_ASAN=OFF` | This saved O2 build did not enable the LZO test target or ASan. Its CTest log contains two other tests, not LZO. |
| Prepared package `dist/OpenXRay-GitHub-Prepared/OpenXRay-macOS-ARM64/` | No `liblzo2*.dylib` present | Static package scan found no external LZO load dependency in the packaged Mach-O files. |

The CMake cache variables left over in an older build directory are not proof that current CMake still requires LZO. Conversely, the absence of a dependency in one package does not identify the configuration used for a separate claimed test run.

## 4. ARM64 binary inspection

The prepared package inspected was:

`/Users/myc/Documents/XRAY/OpenXRay-Debug-Reconstruction/dist/OpenXRay-GitHub-Prepared/OpenXRay-macOS-ARM64`

Static inspection results:

- 28 files were identified as Mach-O binaries.
- All 28 reported architecture `arm64`.
- `otool -L` was checked across the package's Mach-O files. No load command referenced `liblzo2` or `lzo2`.
- `nm -u` checks on `bin/xr_3da` and `lib/xrCore.dylib` found no unresolved external LZO symbols.
- `xrGame.dylib` has undefined engine-interface symbols named `lzo_initialize`, `lzo_compress_dict`, `lzo_decompress_dict`, and `lzo_get_workmem_size`; the corresponding symbols are exported by this package's `xrCore.dylib`. They are inter-module engine calls, not references to the third-party `liblzo2` library.
- `xrCore.dylib` exports the internal `StalkerDB::Lzo1xEncoder::encode` and `StalkerDB::Lzo1xDecoder::decode` symbols.
- The package contains no file matching `*lzo*`.
- The package's `lib/xrCore.dylib` SHA-256 is `b28bdd308307c179de9df3a8f91a677ab17823909edd83922be108a5f8469b3c`.
- `tmp/ray-hit-fix-20261216/build-debug-o2/output/xrCore.dylib` has the same SHA-256.

This confirms the inspected package's static Mach-O dependency state. It does not prove the absence of all possible dynamically discovered dependencies outside load commands, nor does it identify the exact test harness/build configuration that produced a claimed LZO PASS suite.

## 5. Codec test source and retained test results

`source/src/xrCore/Compression/tests/lzo1x_codec_test.cpp` provides meaningful test cases:

- deterministic round trips for empty, small, boundary, and larger buffers, with and without a dictionary;
- repetitive and pseudo-random data and 400 generated data cases;
- dictionary distance boundaries and dictionary-required behavior;
- high-compression and fast encoder round trips;
- exact output-size, undersized output, capacity limit, truncation, invalid look-behind, trailing data, and a known literal stream;
- 10,000 generated malformed input buffers passed through the decoder;
- optional cross-implementation checks in `LZO_TEST_ORACLE` mode: the reference decoder checks internal encoder output, and the internal decoder checks reference encoder output.

The presence and content of these tests are confirmed. Their execution for the reported final suite is **not confirmed by saved artifacts found here**:

- No built `lzo1x_codec_test` executable was found in the reconstruction tree.
- No LZO-specific test output or CTest record was found.
- `XRAY_BUILD_LZO_TESTS` is `OFF` in the retained `build` and `build-debug-o2` caches.
- The `build-debug-o2/Testing/Temporary/LastTest.log` records `spatial_ray` and `explosion_recovery`, not `lzo1x_codec`.
- That same O2 cache records `XRAY_USE_ASAN=OFF`.
- `build-portable-audit/Testing/Temporary/LastTest.log` and `build/Testing/Temporary/LastTest.log` contain no test entries.

The user previously reported PASS for interoperability, encoder, decoder, CTest, sanitizers, `xrCore` smoke test, and Mach-O audit, and reported subsequently launching/checking the game. The current `CHANGELOG.md` records those supplied results. I did not find accompanying command output, test logs, sanitizer logs, smoke-test output, CMake cache, or build manifest for that final test run. Therefore those results are user-reported, not independently reproducible from the retained test evidence.

One nuance: CTest discovery reporting zero tests in `build-portable-audit` is a different configuration from a separate final LZO test configuration. It neither disproves nor confirms a CTest PASS for that final configuration. The saved evidence simply does not include its CTest run.

## 6. Source tree comparison

### `source`

The current `source` tree has these files marked untracked by Git:

- `src/xrCore/Compression/lzo1x_encoder.cpp/.h`
- `src/xrCore/Compression/lzo1x_decoder.cpp/.h`
- `src/xrCore/Compression/tests/lzo1x_codec_test.cpp`

The CMake and compressor modifications that wire the code are tracked-file modifications in the dirty working tree. The saved O2 `compile_commands.json` points to this `source` path for `lzo_compressor.cpp`, `lzo1x_decoder.cpp`, and `lzo1x_encoder.cpp`, and matching object files exist. This establishes that the O2 build was configured to compile these paths and retained object files, but the absence of a source hash manifest prevents a complete source-at-build-time proof.

### `/Users/myc/Documents/XRAY/xray-16`

This working copy does not contain the custom encoder, decoder, or codec test. Its `src/xrCore/Compression/lzo_compressor.cpp` includes `lzo/lzo1x.h` and calls the external LZO API. Its `lzo_compressor.cpp` SHA-256 is `6933927358d81bc3a42772e5558c313a57ea9ee3f51ce9fbb8a71977b87e4519`, different from `source` (`3b8f96c8d295da15560f8926c04ea0ef6ab2817e7346ebd25da1b1bd8715e4e4`).

Therefore `xray-16` is not the source tree for the in-tree codec as currently inspected. The two trees share an upstream ancestor but have different local content/history.

## 7. License and attribution observations

- The project `source/License.txt` states that modifications and new code created by the OpenXRay team and contributors are released under the MIT License and names “OpenXRay and contributors.”
- The four new encoder/decoder source/header files and the codec test contain no copyright, author, SPDX, license, “based on,” or attribution notice.
- These files are untracked in `source`; the local Git history does not identify their authorship or provenance.
- The old SDK file `source/sdk/include/lzo/lzo1x.h` carries Markus F. X. J. Oberhumer's copyright and a GPL v2-or-later notice. That file belongs to the retained upstream LZO SDK material. The internal codec files do not include that header; the optional oracle block in the test does.
- The existence of a project-level MIT notice does not by itself establish who authored these untracked files or whether their implementation was independently written or adapted. The audit cannot resolve that provenance question from file contents and Git metadata alone.

Before publishing the internal codec source, preserve or add clear provenance for each new file: confirm authorship/originality and the intended license, or identify and retain the applicable upstream notices/terms if any implementation was adapted. If enabling `LZO_TEST_ORACLE`, separately account for the reference LZO dependency used by that test build; it is not needed by the engine implementation or the inspected prepared package.

## 8. Findings matrix

| Audit question | Finding | Evidence level |
|---|---|---|
| Encoder and decoder exist and are implemented | Yes; both implement codec logic, bounds/error paths, and dictionary handling | Direct source inspection |
| Engine wrapper calls internal codec | Yes | Direct source diff and source inspection |
| Current source CMake requires external `liblzo2` | No required LZO find/link remains for `xrCore` | Direct current CMake inspection |
| Optional interoperability test requires external oracle | Only when `LZO_TEST_ORACLE` is defined; retained CMake does not configure that mode | Direct test/CMake inspection |
| Prepared package links external LZO | No LZO load command found across 28 ARM64 Mach-O files | Direct static binary inspection |
| Codec tests exist | Yes; broad deterministic, dictionary, malformed-input and optional oracle cases | Direct test-source inspection |
| Final reported tests ran against current code | Not established by retained logs/configuration | Missing raw test/build evidence; available caches have LZO tests off |
| `source` and `xray-16` contain the same LZO implementation | No | Direct file presence/content/hash comparison |
| Added-code attribution/provenance is adequate | Not established | No per-file attribution and files are untracked |

## 9. Gaps needed to establish final-build correspondence

To turn the reported PASS results into independently verifiable evidence, retain for the final LZO validation build:

1. The exact build directory and its `CMakeCache.txt`, including `XRAY_BUILD_LZO_TESTS`, oracle mode, sanitizer options, architecture, and source path.
2. The exact source revision plus hashes for all five new codec/test files and relevant CMake/compressor files at build time.
3. `compile_commands.json` or equivalent build records showing the codec and test target compiled from those hashes.
4. The `lzo1x_codec_test` CTest output and command, including whether `LZO_TEST_ORACLE` was enabled and how the oracle library was linked.
5. Sanitizer command/output and `xrCore` smoke-test command/output.
6. The Mach-O audit report and hashes for the exact tested binaries, so the audit can be tied to the tested build rather than only to the current prepared package.
7. A provenance/license statement for the new codec/test files.

## Final determination

**Current code vs. reported final test implementation:** **not fully proven**. The source tree contains the internal implementation and an O2 build object trail points to it; the prepared package has no external LZO dependency and its `xrCore.dylib` matches the O2 output. But no retained evidence ties the reported LZO interoperability/CTest/sanitizer/smoke suite to that exact build, and the available O2 cache explicitly has LZO tests and ASan disabled.

**Can this part be published now?** Technically, the inspected prepared ARM64 package does not require or load external `liblzo2`, and the in-tree implementation is present. However, I cannot certify the claimed final test suite from the retained records or clear the new source files' provenance from the available attribution. Publish it as a tested, final, independently audited implementation only after preserving the missing build/test evidence and confirming code authorship/license. The older packages that contain `liblzo2.2.dylib` must remain distinguished from the prepared package and must not be described as the internal-codec build.

