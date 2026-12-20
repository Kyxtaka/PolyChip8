#### Author information
Author: Nathan RANDRIANTSOA
Git account: Kyxtaka
Email: nathan.randriantsoa.pro@gmail.com

This code managament and quality of this project is based from what I learn in my BUT3 in software developement
For some example of code implementation --> refers to my previous repo Kyxtaka/TDTP-C or my School OpenGL TP

#### Contributors

Contributor 1: Tendry MANAMBITSOA

# PolyChip8 Development Setup

This guide describes the tools and SDL2 dependency needed to work on PolyChip8.
Choose one compiler/toolchain for your platform and one way to provide SDL2.

## Requirements

- Git
- CMake 3.21 or newer (the project uses CMake Presets version 3)
- A C compiler and its build tools
- SDL2 development files
- VS Code
- Some VS code extensions

**Install VS Code extension**
```sh
code --install-extension cschlosser.doxdocgen
code --install-extension donjayamanne.githistory
code --install-extension esbenp.prettier-vscode
code --install-extension fanaticpythoner.better-todo-tree
code --install-extension kylinideteam.cmake-intellisence
code --install-extension mhutchie.git-graph
code --install-extension ms-azuretools.vscode-containers
code --install-extension ms-vscode-remote.remote-containers
code --install-extension ms-vscode-remote.remote-ssh-edit
code --install-extension ms-vscode-remote.remote-wsl
code --install-extension ms-vscode.cmake-tools
code --install-extension ms-vscode.cpp-devtools
code --install-extension ms-vscode.cpptools
code --install-extension ms-vscode.cpptools-extension-pack
code --install-extension ms-vscode.cpptools-themes
code --install-extension ms-vscode.hexeditor
code --install-extension ms-vscode.makefile-tools
code --install-extension twxs.cmake
code --install-extension wayou.vscode-todo-highlight
```

## Dev rules: 

- alayws format code before pushing `prettier code formatter`
- always fetch targeted branch
- resolve any conflict locally
- Then create a PR to the target merging branch

## Debug
You can debug your code with C/C++ vscode debugger, by clicking on the debug icon and choose (gdb) Launch Debug

Nota: Ensure to compile the project before any debugging
## Requirements installation tuto

### Msys64 & GCC MinGW

Go to the  : ![VS code gcc installation doc](https://code.visualstudio.com/docs/cpp/config-mingw)
 
### C CMake tool set up

Go to the : ![Download page for CMake](https://cmake.org/download/)

## Windows with GCC (MSYS2 UCRT64)

Install MSYS2 and open the **UCRT64** terminal. Install SDL2 and `pkg-config`:

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-SDL2 mingw-w64-ucrt-x86_64-pkgconf
```

Also ensure that GCC, CMake, and `mingw32-make` are installed and available in
the environment used to run CMake. Check that SDL2 is discoverable:

```sh
pkg-config --modversion sdl2
```

The existing configure preset is `gcc-windows-debug`:

```sh
cmake --preset gcc-windows-debug
cmake --build --preset gcc-windows-debug
```

## Linux with GCC

On Debian or Ubuntu, install the compiler, CMake, `pkg-config`, and SDL2 headers:

```sh
sudo apt update
sudo apt install build-essential cmake pkg-config libsdl2-dev
```

Check SDL2 discovery. The following commands configure and build the project
after its CMake target has been updated to select the Linux library variant:

```sh
pkg-config --modversion sdl2
cmake -S . -B build-linux -DCMAKE_BUILD_TYPE=Debug
cmake --build build-linux --parallel
```

Other Linux distributions provide equivalent packages through their package
manager.

## Windows with MSVC

Install Visual Studio 2022 with the **Desktop development with C++** workload.
This provides MSVC, the Windows SDK, and the Visual Studio CMake generator.

The repository includes a vcpkg manifest for SDL2 (`vcpkg.json`) and an MSVC
configure preset named `msvc-debug`. Set `VCPKG_ROOT` to your vcpkg installation
directory. The preset configures vcpkg, but update `CMakeLists.txt` as described
in **Current CMake platform note** before configuring or building with MSVC.

```powershell
cmake --preset msvc-debug
cmake --build --preset msvc-debug --config Debug
```

## Using vcpkg

The repository already has a `vcpkg.json` manifest declaring SDL2. You do not
need to run `vcpkg new --application` or `vcpkg add port sdl2` again unless you
are creating or changing the manifest.

Install and bootstrap vcpkg once on each developer's machine. For example:

Windows PowerShell:

```powershell
git clone https://github.com/microsoft/vcpkg "$env:USERPROFILE\vcpkg"
& "$env:USERPROFILE\vcpkg\bootstrap-vcpkg.bat"
$env:VCPKG_ROOT = "$env:USERPROFILE\vcpkg"
```

Linux:

```sh
git clone https://github.com/microsoft/vcpkg "$HOME/vcpkg"
"$HOME/vcpkg/bootstrap-vcpkg.sh"
export VCPKG_ROOT="$HOME/vcpkg"
```

Set `VCPKG_ROOT` persistently in your environment if you want to use the
provided CMake preset in future terminal sessions. CMake must be configured
with vcpkg's toolchain file; the `msvc-debug` preset already does this. In
manifest mode, vcpkg installs the declared dependencies during CMake
configuration.

The CMake code for vcpkg-provided SDL2 is:

```cmake
find_package(SDL2 CONFIG REQUIRED)
target_link_libraries(PolyChip8_RANDRIANTSOA PRIVATE SDL2::SDL2)
```

Use the triplet matching the compiler and target platform:

- MSVC on 64-bit Windows: `x64-windows` (the existing `msvc-debug` preset).
- MinGW on 64-bit Windows: a compatible MinGW triplet, such as
  `x64-mingw-dynamic`. This is a community triplet; configure
  `VCPKG_OVERLAY_TRIPLETS` to point to vcpkg's `triplets/community` directory.
- 64-bit Linux: `x64-linux`.

Do not use the `x64-windows` triplet with MinGW: it builds packages for MSVC.
Keep separate build directories when changing compiler or triplet, since CMake
caches the selected toolchain.

For a MinGW vcpkg preset, put the toolchain file and triplet settings in that
configure preset (not in `CMakeLists.txt`):

```json
{
  "toolchainFile": "$env{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake",
  "cacheVariables": {
    "VCPKG_TARGET_TRIPLET": "x64-mingw-dynamic",
    "VCPKG_OVERLAY_TRIPLETS": "$env{VCPKG_ROOT}/triplets/community"
  }
}
```

## SDL2 and CMake

For system-installed SDL2 (MSYS2 or Linux), use `pkg-config` from CMake:

```cmake
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
target_link_libraries(PolyChip8_RANDRIANTSOA PRIVATE PkgConfig::SDL2)
```

For vcpkg, use `find_package(SDL2 CONFIG REQUIRED)` and link
`SDL2::SDL2` instead. Do not configure both SDL2 lookup methods as unconditional
requirements; choose the method used by the build environment.

## Current CMake platform note

The current `CMakeLists.txt` still contains a hard-coded SDL2 include path,
requires `PkgConfig` unconditionally, and selects the MinGW `libprovided`
archive directly. It also uses GCC-specific compiler options. Consequently,
the current target does not yet support the vcpkg/MSVC setup or select the
Linux/MSVC `libprovided` variants listed below. Update the CMake target for the
chosen platform, SDL2 discovery method, and compiler before expecting those
builds to work.

## Project library

The project also uses a prebuilt `libprovided` library. The repository's
`lib/lib/0_help.txt` maps the supplied variants to platforms:

| Platform and compiler | Library variant |
| --- | --- |
| Linux with GCC, x86-64 | `lib/lib/x86_64` |
| Windows with MinGW | `lib/lib/mingw64` |
| Windows with MSVC | `lib/lib/msvc` |
| macOS with GCC, ARM64 | `lib/lib/arm64` |

Use the variant built for your compiler and architecture; MSVC libraries are
not interchangeable with MinGW or GCC libraries.

## Build output

The executable is written to the repository's `bin` directory. On Windows it
has the `.exe` extension.
