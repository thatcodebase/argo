# Building on macOS

Install the Xcode Command Line Tools for Clang and LLDB, along with CMake 3.10 or
newer. Configure and build from the repository root:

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

## VS Code and LLDB

The repository includes [`.vscode/launch.json`](../../.vscode/launch.json) with
an **(lldb) Launch** configuration. Install the VS Code C/C++ extension, build
into the `build` directory as shown above, then select **(lldb) Launch** in Run
and Debug. The configuration expects the executable at `build/argo`.

The launch file also contains a GDB configuration, but GDB is not typically the
default debugger on macOS. The root [`.gdbinit`](../../.gdbinit) applies only
when using GDB; it configures GDB to pass SIGINT to the debugged process without
stopping.
