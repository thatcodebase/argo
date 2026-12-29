# Building on Linux

The CMake build requires CMake 3.10 or newer, a C++11-capable GCC or Clang
toolchain, and a build tool supported by the chosen CMake generator.

From the repository root, configure and build a Debug version:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
```

For an optimized build, use a separate directory:

```sh
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release --parallel
```

With the default single-configuration generator, the executables are
`build/argo` and `build/testargo`. Run the tests with:

```sh
./build/testargo test all
```

## VS Code and GDB

The repository includes [`.vscode/launch.json`](../../.vscode/launch.json)
configurations for GDB and LLDB.
Install the VS Code C/C++ extension and GDB, build into the `build` directory as
shown above, then select **(gdb) Launch** in Run and Debug. The launch
configuration expects the executable at `build/argo`.

The root [`.gdbinit`](../../.gdbinit) contains:

```gdb
handle SIGINT nostop print pass
```

This tells GDB not to stop on SIGINT, to report it, and to pass it to the
debugged process. GDB may refuse to auto-load a repository `.gdbinit` unless the
repository is in its safe path. If so, explicitly add this repository to GDB's
safe paths in your user GDB initialization file.
