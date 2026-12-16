# In-tree LZO1X codec

This repository publishes the project-authored LZO1X encoder and decoder used by the independent OpenXRay COP macOS ARM64 project. It is a focused source overlay and integration patch, not a complete OpenXRay source checkout.

The implementation was developed for this project. It is not presented as official OpenXRay or GSC Game World code. Copyright for this contribution: © 2026 OpenXRay COP macOS ARM64 project contributors. The contribution is distributed under the MIT terms in [licenses/OpenXRay.txt](licenses/OpenXRay.txt); preserve that notice with copies and substantial portions.

## Contents

- `src/xrCore/Compression/lzo1x_encoder.cpp/.h` — in-tree LZO1X encoder.
- `src/xrCore/Compression/lzo1x_decoder.cpp/.h` — in-tree LZO1X decoder.
- `src/xrCore/Compression/lzo_compressor.cpp/.h` — engine adapter using the internal encoder/decoder.
- `src/xrCore/Compression/tests/lzo1x_codec_test.cpp` — codec tests.
- `patches/lzo1x-cmake-integration.patch` — focused CMake integration changes.

Copy the files under `src/` into the corresponding paths of the OpenXRay source tree. Apply the CMake patch against the OpenXRay baseline used by this project (upstream base `e973013044fd9afcfa4eb214a811988d14b71a0d`). The patch removes the required LZO package lookup/link and adds an opt-in CTest target.

## Implementation

The encoder emits LZO1X literal and match sequences, supports fast and high-compression search modes, accepts a history dictionary, enforces an output capacity, and returns errors for invalid input or exhausted output capacity.

The decoder handles LZO1X M1–M4 forms, dictionary history, exact output-size checks, truncated or malformed streams, invalid look-behind distances, and trailing data. The engine adapter translates codec failures into the engine's LZO error result and diagnostics.

The engine build uses the internal codec and does not require or link liblzo2. The test source has an optional `LZO_TEST_ORACLE` section for cross-implementation checks; that optional test oracle is separate from the engine dependency and is not part of the runtime package.

## Tests and reported results

The codec test source covers deterministic round trips over small and large buffers, dictionary and no-dictionary cases, repetitive and generated data, dictionary-distance boundaries, fast/high-compression modes, output limits, exact output sizes, truncated input, invalid look-behind, trailing bytes, a known literal stream, and malformed-input robustness. Its optional oracle mode compares the in-tree encoder/decoder with the reference LZO implementation.

The project-maintainer-reported final ARM64 validation results are:

- ARM64 build and staging — **PASS**
- LZO1X codec interoperability — **PASS**
- Encoder tests — **PASS**
- Decoder tests — **PASS**
- CTest — **PASS**
- Sanitizer checks — **PASS**
- `xrCore` smoke test — **PASS**
- Mach-O dependency audit — **PASS**, with no external LZO library references in the checked final binaries

The game was subsequently launched and checked by the project maintainer. This source-focused repository does not include build products or test logs. An earlier portable-audit configuration reported zero CTest tests; that was a different build configuration and is separate from the reported final LZO1X CTest run.

Earlier intermediate packages that contained `liblzo2.2.dylib` are not the final in-tree-codec package.

## License and notices

The OpenXRay MIT license and OpenXRay fan-project notices are retained in [licenses/OpenXRay.txt](licenses/OpenXRay.txt). They cover OpenXRay/project code as described in that file. They do not grant rights to S.T.A.L.K.E.R. game assets. Do not distribute original game data with this source overlay.
