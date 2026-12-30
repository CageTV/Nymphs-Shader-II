# Making the release zip

1. Install Visual Studio with the C++ tools and vcpkg, and set `VCPKG_ROOT` to the vcpkg folder.
2. Run `BuildRelease.bat ALL`.
3. Copy `build/ALL/aio` to an empty staging folder. The build does not empty `aio` between runs,
   so delete it before building if you have switched branches or removed features.
4. Leave these two files out:
   - `SKSE/Plugins/CommunityShaders.pdb`
   - `SKSE/Plugins/CommunityShaders/SettingsUser.json`
5. Add these three files at the top level:
   - `README.txt` (from this folder; update it for the new version)
   - `LICENSE.txt` (a copy of `COPYING.txt`)
   - `EXCEPTIONS.md`
6. Zip the contents of the staging folder as `NymphsShaderII-<version>.zip`.
