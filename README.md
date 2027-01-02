<p align="center">
  <img src="package/Interface/CommunityShaders/Icons/Nymphs%20Shader%20Logo/nymphs-logo.png" alt="Nymphs Shader logo" width="160">
</p>

<h1 align="center">Nymphs Shader II</h1>

<p align="center">A Community Shader made for <a href="https://github.com/Babyjawz/nymphs-savage-world">Nymphs Savage World</a>, usable by everyone (Skyrim SE/AE).</p>

<p align="center">A fork of <a href="https://github.com/community-shaders/skyrim-community-shaders">Community Shaders</a> 2.2.3. <b>Independent project: not affiliated with or endorsed by the Community Shaders team, the Open Shaders team, Bottled Shaders or any mod list other than Nymphs Savage World.</b> Please do not ask those teams for support with it.</p>

<p align="center"><a href="https://nymphnerds.com">Website</a> &nbsp;·&nbsp; <a href="https://discord.gg/ezJVqBJvVj">Discord</a> &nbsp;·&nbsp; <a href="./COPYING.txt">License</a></p>

## What is in it and where it came from

### The base: Community Shaders 2.2.3

The plugin, the shader framework and most features are the work of the Community Shaders authors and contributors, including Physical Sky and its "Default Physical Sky" preset (by Jiaye).

### Added from Bottled Shaders, by InTheBottle

- Rainbows
- Heat Haze over fires
- Camera FX
- Particle Simulation
- The underwater look in Water Effects

### Added from Open Shaders

- Fur Shells (originally by InTheBottle, Open Shaders version by Alan Tse)

### Added for Nymphs

- Body Deformation (under Characters), ported from [Better Body Deformation](https://github.com/asdasdduck/Better-Body-Deformation) by asdasdduck (GPL-3.0); turn that mod off
- Vanilla Fresnel (under Lighting, on by default), carried over from the first Nymphs Shader
- The "Nymphs Shader" preset, built on Babyjawz's settings for the list
- A Terrain Physics page in the shader menu (the [plugin](https://github.com/CageTV/Terrain-Physics) is a separate download)
- Disc brightness and texture colour settings for Masser and Secunda, so the moons no longer glow like suns
- Darker interiors, caves and exteriors in the Physical Sky preset
- Nymphs name, logo, green theme and links



### Changed

The Procedural Sun is not included: it conflicts with Physical Sky, which draws its own sun.

## Requirements

- SKSE
- Address Library for SKSE Plugins
- SSE Engine Fixes
- Optional: Terrain Physics, for footprints and deep snow

Made and tested on Skyrim 1.7.104. VR has not been tested.

## Install

1. Disable Community Shaders, Open Shaders and the first Nymphs Shader. Nymphs Shader II replaces them; do not run them together. It does not work with ENB.
2. Install the release zip with your mod manager.
3. Start the game and let the shaders compile.

It keeps the file name `CommunityShaders.dll` so existing settings and presets still work.

## Building

Clone with submodules (`git clone --recursive`), set `VCPKG_ROOT` and run `BuildRelease.bat ALL` with Visual Studio. The package is written to `build/ALL/aio`.

## Thank you

A big thank you to all the authors and contributors of Community Shaders, Open Shaders, Bottled Shaders and the distributions, to InTheBottle, to Sswaye and to Babyjawz for the settings. If the Community Shaders team would like to incorporate any of this into their project, please go ahead.

## Source and licence

[GPL-3.0](COPYING.txt) with the exceptions in [EXCEPTIONS.md](EXCEPTIONS.md). Third-party notices are in `SKSE/Plugins/CommunityShaders/Licenses`. The Community Shaders name and logo belong to the Community Shaders team ([trademark policy](TRADEMARKS.md)); the logo is not included here.
