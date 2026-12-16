# S.T.A.L.K.E.R.: Call of Pripyat on macOS Apple Silicon

An independent engineering project adapting the OpenXRay engine for S.T.A.L.K.E.R.: Call of Pripyat on Apple Silicon Macs (ARM64).

This repository is not an official OpenXRay project or a GSC Game World release. It is a focused source overlay with project-authored LZO1X codec files, engine patches, and technical reports; it is not a complete OpenXRay source checkout. Original game assets are not included.

## macOS Apple Silicon ARM64 port

The work targets macOS on Apple Silicon and explores a portable runtime layout with loader-relative library paths and dependency staging. The portable audit documents an ARM64 build, successful staging, and component-level SDL/OpenGL checks on an Apple M3.

These results do not establish compatibility with every macOS version, Call of Pripyat installation, or game-data layout. The exact supported game-data arrangement remains unconfirmed.

## Key engineering contributions

- Portable runtime and dependency-loading changes, including RPATH and staging validation.
- macOS OpenGL and SDL compatibility investigation, with rendering, screenshot, texture, and shader-resource changes.
- Engine changes across physics, AI/detail paths, gameplay, saves, networking, diagnostics, and utilities.
- Focused build and component-test tooling.

Some changes are experimental or have only been inspected in the working trees. The patch set omits files that differ between the two source copies; see the patch index for the conflict list and per-patch status. These contributions do not represent a claim that all game defects are fixed.

## In-tree LZO1X Encoder/Decoder

The project-authored LZO1X Encoder and Decoder are integrated into the engine through an in-tree implementation. The engine does not require liblzo2 for this codec. The separate LZO1X documentation describes the implementation, tests, reported results, and license notices.

The final ARM64 LZO test results are reported by the project maintainer as passing, including encoder/decoder, interoperability, CTest, sanitizer, xrCore smoke, and Mach-O dependency checks. The audit found no retained raw test logs or build manifest to independently tie that reported suite to the inspected source state. Earlier intermediate packages using liblzo2 are distinct from the reported in-tree-codec build.

See [LZO1X implementation and test notes](LZO1X.md).

## Engine patches

These seven focused patches preserve OpenXRay source-tree paths and target the shared upstream base documented in the patch index. They are not a complete engine source tree.

- [macOS portable runtime](patches/macos-portable-runtime.patch)
- [OpenGL and rendering](patches/opengl-rendering.patch)
- [Physics and collision](patches/physics-collision.patch)
- [AI and detail paths](patches/ai-detail-paths.patch)
- [Gameplay, saves, and networking](patches/gameplay-save-network.patch)
- [Diagnostics and audio](patches/diagnostics-audio.patch)
- [Build system and utilities](patches/build-system-utilities.patch)

Review [patch descriptions, statuses, exclusions, and unresolved source conflicts](patches/README.md) before applying them.

## Build and test status

Results below are limited to the configurations and checks recorded in the project reports.

| Check | Recorded result | Scope |
|---|---|---|
| Isolated portable ARM64 build and staging | PASS — 1817/1817 build steps; install succeeded | Build and staging, not a full game session |
| Manual component checks | PASS — 7/7 | Selected dependency loading, SDL initialization/video, OpenGL context/capabilities, 3D texture storage, and selected GL entry points |
| Debug reconstruction build | PASS — 278/278 steps | The reconstructed game was not launched from this build |
| CTest in portable-audit configuration | 0 tests discovered | These seven manual checks were separate executables; this configuration did not run a CTest suite |
| Final in-tree LZO1X suite | Maintainer-reported PASS | Raw logs and an exact build manifest were not retained for independent verification |

The portable audit created an SDL OpenGL context reporting OpenGL 4.1 on Apple M3 and successfully tested 3D GL_RG8 texture storage. These component results do not establish that the engine renderer, shaders, menu, or levels work end to end.

## Known limitations

- Full gameplay compatibility, long-session stability, and clean-machine installation are not established by the portable audit.
- Renderer initialization inside the engine, shader compilation, sound initialization, level loading, and broad gameplay regression coverage remain unverified in that audit.
- Compatibility across different Call of Pripyat installations and the exact required game-data layout have not been confirmed.
- The two local source copies contain divergent versions of 15 changed files. Those files are withheld from the published patch set rather than silently choosing one version.
- AI/detail-path and other gameplay changes include experiments; not every change has a confirmed fix or regression result.

A project maintainer reports a later game launch and check in the LZO1X notes. That report does not establish a complete playthrough or broad installation compatibility.

## Documentation

- [Project changelog](docs/CHANGELOG.md)
- [Source and build reconstruction report](docs/RECONSTRUCTION-REPORT.md)
- [Portable build and component audit](docs/PORTABLE_AUDIT_REPORT.md)
- [LZO1X final implementation audit](docs/LZO1X-FINAL-AUDIT.md)
- [LZO1X authorship and license audit](docs/LZO1X-AUTHORSHIP-AND-LICENSE.md)
- [LZO1X implementation details](LZO1X.md)
- [Engine patch index and conflict register](patches/README.md)

## License and disclaimer

OpenXRay-derived source changes and the project-authored LZO1X contribution are distributed under the MIT terms described by the retained [OpenXRay license and notices](licenses/OpenXRay.txt). Preserve applicable copyright, license, and attribution notices.

The MIT license for engine code does not grant rights to S.T.A.L.K.E.R. game assets or other GSC Game World material. No original game resources are included here. Review the [GSC Game World EULA](https://www.gsc-game.com/eula/) and [Fan Content Creation Guidelines](https://www.gsc-game.com/guidelines/) before distributing game-related material.

This is an experimental, independent fan project. It is not an official OpenXRay or GSC Game World release, is not endorsed by either, and is provided without warranty.
