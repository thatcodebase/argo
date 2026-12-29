# Building on Windows

The Windows projects support Visual Studio 2017, 2019, 2022, and 2026. Use the
solution and toolset that match the installed Visual Studio version:

| Visual Studio | Project folder | Solution |
| --- | --- | --- |
| 2017 | `windows\v141` | [argo.sln](../../windows/v141/argo.sln) |
| 2019 | `windows\v142` | [argo.sln](../../windows/v142/argo.sln) |
| 2022 | `windows\v143` | [argo.sln](../../windows/v143/argo.sln) |
| 2026 | `windows\v145` | [argo.slnx](../../windows/v145/argo.slnx) |

## Visual Studio

Install the **Desktop development with C++** workload. Open the matching solution
from the table above and build with **Build > Build Solution** or Ctrl+Shift+B.

## Visual C++ command line

Open the matching Visual Studio Native Tools or Developer Command Prompt, change
to the repository root, and use MSBuild. For example, with Visual Studio 2026:

```bat
MSBuild windows\v145\argo.slnx /m /p:Configuration=Debug /p:Platform=x64
MSBuild windows\v145\argo.slnx /m /p:Configuration=Release /p:Platform=x64
```

Use `windows\v143\argo.sln` for Visual Studio 2022, or the corresponding solution
for another supported toolset. MSBuild writes outputs beneath the solution's
platform and configuration directories.

## CMake

Install CMake 3.10 or newer and a Visual C++ toolchain. Use a CMake release that
supports the Visual Studio version selected as its generator. From the repository
root:

```bat
cmake -S . -B build
cmake --build build --config Debug
cmake --build build --config Release
```

The selected CMake generator determines the output layout. With a Visual Studio
generator, the executables are typically under `build\Debug` or `build\Release`.

## make.bat

Each Visual Studio project folder contains a `make.bat` script. Run it from the
folder for the toolset you want to build; for example:

```bat
cd /d C:\path\to\argo\windows\v145
make.bat
```

The script builds Debug and Release for both x64 and x86. It also accepts:

- `make.bat clean` to remove the `Win32` and `x64` output folders.
- `make.bat install` to copy the x64 Release binaries to
  `C:\Windows\system32`. This is optional, requires elevation, and is not needed
  for normal development.

## Running tests

Run `testargo.exe test all` from the output directory containing the executable.
Add `dump` to print the Base64 input, encoded, and decoded buffers.
