---
applyTo: "{CMakeLists.txt,windows/**}"
---

# Build and configuration instructions

## CMake

- `CMakeLists.txt` defines `libargo`, `argo`, and `testargo`.
- `libargo` is a shared library; `argo` and `testargo` link to it.
- Keep source lists and install targets synchronized with project changes.
- Retain the existing platform-specific compile definitions and socket libraries.

## Visual Studio

- The v145 solution represents Visual Studio 2026 and uses the v145 project toolset.
- Older `v141`, `v142`, and `v143` solutions remain maintained for compatibility.
- When adding source or header files, update the CMake source list and all affected Visual Studio projects.
- Do not place generated binaries or build output under source directories; use ignored build directories.
