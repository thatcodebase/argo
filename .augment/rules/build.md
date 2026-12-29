# Build rules

- CMake is the cross-platform build authority.
- The Visual Studio 2026 solution is `windows/v145/argo.slnx`.
- `libargo` is shared; `argo` and `testargo` depend on it.
- When source files change, update `CMakeLists.txt` and affected Visual Studio `.vcxproj` files.
- Preserve platform-specific definitions and library dependencies.
- Keep build outputs in ignored build directories or Visual Studio output directories.
