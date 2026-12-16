# OpenXRay S.T.A.L.K.E.R.: Call of Pripyat macOS Apple Silicon

An independent, modified OpenXRay engine build adapted for **S.T.A.L.K.E.R.: Call of Pripyat** on Apple Silicon Macs.

This is a fan-made project. It is not an official OpenXRay or GSC Game World product, and it is not affiliated with or endorsed by OpenXRay or GSC Game World. S.T.A.L.K.E.R. and related names and content belong to their respective rights holders.

## Project status

The current candidate is a portable ARM64 application package. It does not contain the complete Call of Pripyat game data required to play. The `game/` directory currently contains configuration, scripts, and shader source files; their provenance and redistribution status are still being reviewed. No public binary release is currently available; any release depends on completing that review.

The launcher identifies macOS 27.0 as its minimum system version. The current app is ad hoc signed and has no Apple Developer Team ID; it is not notarized. Compatibility and first-launch behavior on a clean Mac have not been established.

## Requirements

- An Apple Silicon Mac (ARM64).
- macOS 27.0 or later, as declared in the current app bundle.
- A legally obtained copy of S.T.A.L.K.E.R.: Call of Pripyat and its required game data. The complete game archives and media are not included in this package.

## Installation and launch

The exact installation and launch procedure has not yet been confirmed. The required game-data directory structure and compatibility with different Call of Pripyat installations are still under investigation. Do not assume that an arbitrary game installation can be copied into the package's `game/` directory.

Instructions will be added after a supported game-data layout and launch procedure have been verified. The current candidate's launcher and game runtime have not been validated on a clean-user installation.

## Licenses and notices

Third-party license and notice files are provided in [`licenses/`](licenses/). They must remain with any redistributed binaries. The OpenXRay notice is included there as `OpenXRay.txt`.

The OpenXRay MIT license covers OpenXRay's modifications and new code as described in its notice. It does not grant rights to S.T.A.L.K.E.R. game content. The game engine and game-related files have separate rights and require review before redistribution. See the [GSC Game World EULA](https://www.gsc-game.com/eula/) and [Fan Content Creation Guidelines](https://www.gsc-game.com/guidelines/).

## Disclaimer

This project is provided as-is, without warranty. It is an independent fan project and does not replace or include a license for the original game.
