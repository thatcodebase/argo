# Argo

## About

Argo is a multi-protocol communication service written in C++ for Linux, macOS, Windows, iOS and Android.

## Repository Structure
```
.augment ---+---- rules --------- (various files)            Build rules for Augment AI
.github ----+---- instructions -- (various files)
.vscode ----+-------------------- launch.json                VS Code launch script for gdb and lldb
docs -------+---- build ----+---- linux.md                   Linux build and debugging guide
                            +---- macos.md                   macOS build and debugging guide
                            +---- windows.md                 Windows build and debugging guide
windows ----+---- v141 -----+---- argo.props                 VS 2017 properties, solution, projects
            |               +---- argo.sln
            |               +---- argo.vcxproj
            |               +---- argo.vcxproj.filters
            |               +---- argo.vcxproj.user
            |               +---- libargo.vcxproj
            |               +---- libargo.vcxproj.filters
            |               +---- libargo.vcxproj.user
            |               +---- make.bat                   MSBuild script
            |               +---- testargo.vcxproj
            |               +---- testargo.vcxproj.filters
            |               +---- testargo.vcxproj.user
            +---- v142 -----+---- (same files as above)      VS 2019 properties, solution, projects
            +---- v143 -----+---- (same files as above)      VS 2022 properties, solution, projects
            +---- v145 -----+---- argo.slnx                  VS 2026 properties, solution, projects
                            +---- (remaining files as above)
.editorconfig                                                Editor configuration
.gdbinit                                                     GDB signal handling for SIGINT
.gitignore                                                   Git ignore file name patterns
CMakeLists.txt                                               CMake build script
LICENSE                                                      Source license
README.md                                                    Top level instructions
(additional source code files)
```

## Build

See the platform-specific guides:

- [Windows](docs/build/windows.md)
- [Linux](docs/build/linux.md)
- [macOS](docs/build/macos.md)

Android and iOS build instructions are not yet covered.
