# LZO1X Authorship and License Audit

**Scope:** local Git history, both source trees, codec implementation and CMake wiring, project license text, and local code context. This is a read-only source/license audit; no builds, tests, commits, or uploads were performed.

## Executive summary

Per the project owner's clarification, the LZO1X encoder and decoder are original code developed by the OpenXRay COP macOS ARM64 project. The inspected source supports describing these files as project-authored. I found no concrete evidence in the available trees that the encoder or decoder was copied from a third-party implementation or contains an unattributed third-party code fragment.

The files are not present in either repository's committed Git history. They are untracked working-tree files in `source`; `xray-16` does not contain them. Git therefore provides no commit date or author metadata for their addition. Filesystem metadata records dates in December 2026, but those timestamps are not a substitute for Git history or an author record.

The local OpenXRay `License.txt` explicitly licenses modifications and new code created by the OpenXRay team and contributors under the MIT License. MIT permits use, modification, publication, and distribution provided the copyright and permission notice are retained. The local project license is therefore compatible with publishing project-authored LZO1X changes under MIT, provided the project retains the required notice and accurately attributes the new code. This finding concerns the OpenXRay code only; it does not grant rights to S.T.A.L.K.E.R. game assets or alter GSC's separate terms.

## 1. Git history and file addition

### `source`

Repository: `/Users/myc/Documents/XRAY/OpenXRay-Debug-Reconstruction/source`

- Current HEAD: `cee974e4404bd7e1d919a5ab2a59659ae7fe8c8f`, commit date 13 December 2026.
- Latest local commits are `06671fa35`, `ca9f24403`, and `cee974e44`; none adds an LZO1X encoder/decoder or codec test.
- `git log --all -- <codec path>` returns no commit for these files.
- `git status` reports the following as untracked (`??`):
  - `src/xrCore/Compression/lzo1x_encoder.cpp`
  - `src/xrCore/Compression/lzo1x_encoder.h`
  - `src/xrCore/Compression/lzo1x_decoder.cpp`
  - `src/xrCore/Compression/lzo1x_decoder.h`
  - `src/xrCore/Compression/tests/lzo1x_codec_test.cpp`
- Integration edits in `CMakeLists.txt`, `src/xrCore/CMakeLists.txt`, `src/xrCore/Compression/lzo_compressor.cpp/.h`, and deletion of `cmake/FindLZO.cmake` are uncommitted tracked-file changes.

The filesystem reports birth/modified times as follows:

| File | Birth time | Modified time |
|---|---:|---:|
| `lzo1x_encoder.cpp/.h` | 2026-12-16 03:34 | 2026-12-16 03:40 |
| `lzo1x_decoder.cpp/.h` | 2026-12-10 21:43 | 2026-12-16 03:33 |
| `tests/lzo1x_codec_test.cpp` | 2026-12-16 03:35 | 2026-12-16 03:48 |

The differing decoder birth and modified times may reflect an earlier file instance followed by later edits; filesystem timestamps alone cannot establish when its current implementation was authored or added. The first retained build evidence that compiles all three `.cpp` paths is the `tmp/ray-hit-fix-20261216/build-debug-o2` compilation database and object files dated 16 December 2026. These facts establish presence by that build, not a Git addition date.

### `xray-16`

Repository: `/Users/myc/Documents/XRAY/xray-16`

- HEAD is `084e5da153b4bb5c0f5c0b6f0a6b741b00c5fe39` (16 December 2026).
- The encoder, decoder, and codec test paths are absent.
- Its `src/xrCore/Compression/lzo_compressor.cpp` still includes `lzo/lzo1x.h` and calls the external LZO API (`lzo1x_999_compress_dict`, `lzo1x_decompress_dict_safe`, `lzo_init`).

The custom codec belongs to the `source` working copy, not to this second tree's committed or working content. The difference between copies is material; their shared upstream ancestry does not make their LZO implementations equivalent.

## 2. Implementation and engine integration

The `source` tree contains substantive implementations:

- `src/xrCore/Compression/lzo1x_encoder.cpp` (200 lines) implements encoding with literal/match emission, fast and high-compression search modes, dictionary history, bounded output, and error reporting.
- `src/xrCore/Compression/lzo1x_decoder.cpp` (304 lines) parses LZO1X M1–M4 forms, supports dictionary history and exact output-size validation, checks truncation, invalid look-behind, invalid lengths and trailing data, and reports decode errors.
- The public interfaces are in `lzo1x_encoder.h` and `lzo1x_decoder.h`, using project-local `StalkerDB` classes and standard C++ containers/types.

The engine integration is direct:

- `lzo_compressor.cpp` includes `lzo1x_encoder.h` and `lzo1x_decoder.h`.
- `lzo_compress_dict` creates `StalkerDB::Lzo1xEncoder` and calls `encode`.
- `lzo_decompress_dict` creates `StalkerDB::Lzo1xDecoder` and calls `decode`.
- `src/xrCore/CMakeLists.txt` includes both implementations in the `xrCore` target.
- `lzo_compressor.cpp` no longer includes `lzo/lzo1x.h` or calls the external encoder/decoder APIs.

This confirms the implementation is present and wired into the inspected `source` tree. The prepared package inspected in the preceding audit also contains the internal encoder/decoder symbols in `xrCore.dylib`, and that binary's hash matches the saved O2 build output. This is evidence that the package includes the internal implementation; it does not create a Git commit history for the untracked files.

## 3. Review for third-party implementation fragments

The review was restricted to concrete local evidence; it did not attempt to infer authorship from algorithm names or search for speculative outside matches.

Observed facts:

- Neither encoder nor decoder includes an LZO vendor header or calls the external LZO library.
- The files use project-local C++ classes and implementation code; local searches for distinctive identifiers and error strings found no matching implementation fragments in the retained vendored LZO sources.
- `xray-16` contains the prior external-library wrapper, not these encoder/decoder files.
- The test file includes `<lzo/lzo1x.h>` only under `LZO_TEST_ORACLE`. In that optional mode, the reference implementation is used as a test oracle to compare encoders/decoders. This is test integration, not evidence that the engine codec source was copied from that library.

I found no concrete technical evidence of copied third-party implementation code in the custom encoder or decoder. This conclusion is consistent with the project owner's authorship clarification. As with any source review, local inspection cannot prove a universal negative about every source ever published; there is no positive evidence here that warrants attributing these files to another author.

## 4. OpenXRay license and distribution terms

Both local repositories contain `License.txt`. Its relevant grant says that modifications to the original code and new code created by the OpenXRay team and contributors are released under the MIT License. It includes the OpenXRay/contributors copyright notice, permission grant, and warranty/liability disclaimer. The upstream `dev` copy can be reviewed at [OpenXRay/xray-16 `License.txt`](https://github.com/OpenXRay/xray-16/blob/dev/License.txt).

Under the license text present in this project, MIT permits use, copying, modification, merging, publication, distribution, sublicensing, and sale. Conditions relevant to publishing the codec are:

1. Include the applicable copyright notice and the full MIT permission notice in copies or substantial portions of the software.
2. Preserve the disclaimer and limitation-of-liability text.
3. Do not replace or remove OpenXRay's existing notice for upstream OpenXRay code.

The codec is project-authored according to the owner's statement. The project can license that contribution under MIT, consistent with the repository's stated terms. The local `License.txt` currently names “OpenXRay and contributors” for 2014–2025; it does not specifically identify these newly authored 2026 files. For clear attribution, retain `License.txt` unchanged and add an explicit copyright/license notice to the new files or an accompanying project notice. A conventional header would be:

```cpp
// Copyright (c) 2026 <project copyright holder(s)>
// SPDX-License-Identifier: MIT
```

Replace the placeholder only with the actual rights holder name(s). MIT does not require SPDX headers specifically; they make the intended license and attribution of these files unambiguous. Do not add Markus Oberhumer or another third-party author as the codec author absent evidence of code reuse.

The source tree retains legacy LZO SDK headers and libraries. For example, `source/sdk/include/lzo/lzo1x.h` itself identifies Markus F. X. J. Oberhumer and includes GPL v2-or-later terms. This notice applies to that retained third-party SDK header/library material, not automatically to the independent project-authored encoder/decoder. The optional `LZO_TEST_ORACLE` build does reference that third-party API and should carry its own dependency/license handling if enabled or distributed. The engine implementation and inspected portable package do not need the oracle.

The OpenXRay `License.txt` also says OpenXRay is a fan-created derivative work and directs projects modifying GSC games to the GSC EULA and Fan Content Creation Guidelines. The MIT grant for OpenXRay/project code does not grant rights to original Call of Pripyat assets or override those separate terms.

## 5. Notices to preserve or add

### Preserve

- Keep the full project `License.txt` with all distributions of the OpenXRay-derived source, including its MIT copyright, permission, and disclaimer text.
- Preserve upstream OpenXRay notices in existing upstream files and applicable third-party notices for dependencies actually shipped or used.
- If the optional `LZO_TEST_ORACLE` is used, preserve the LZO license/attribution applicable to the reference headers/library in that test environment.

### Add for the project-authored codec

- Add an explicit copyright holder/year notice to each new encoder/decoder source/header and the test, or provide a clear centralized notice that unambiguously covers all five files.
- Mark the files as MIT-licensed, preferably with `SPDX-License-Identifier: MIT`.
- Record the codec's project authorship in the changelog or a short component attribution document.

Do not copy the LZO SDK header's author/copyright line onto the new codec files unless later evidence demonstrates that a specific portion was derived from it. No such evidence was found in this audit.

## 6. Publication conclusion

- **Authorship:** The LZO1X Encoder and Decoder are project-authored, independently developed OpenXRay COP macOS ARM64 code, as confirmed by the project owner. The inspected source and Git state contain no concrete evidence contradicting that attribution.
- **OpenXRay license requirements:** The repository's `License.txt` applies the MIT License to modifications and new contributor code. Preserve the full MIT notice and disclaimer, and retain upstream notices for upstream code.
- **Can the changes be published?** **Yes, as project-authored MIT changes**, provided the project keeps the existing `License.txt` and adds clear attribution for these new files (copyright holder and MIT/SPDX notice). This conclusion addresses the OpenXRay code only; it does not authorize distribution of GSC game assets. If the optional reference-oracle test is built or distributed, handle its LZO dependency notices separately.
- **Git history limitation:** The codec files remain untracked in `source` and are absent from `xray-16`; no commit currently records their addition. This does not negate their authorship, but the first public commit should include the codec, test, and attribution together so future history records them.

