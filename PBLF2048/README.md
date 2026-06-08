# PBLF 2048

A desktop 2048 game written in C++ with EasyX and Visual Studio project support.

## Features

- 4x4 and 5x5 board modes
- Keyboard controls with `W/A/S/D` and arrow keys
- Mouse-click controls for movement and game actions
- Score, best score, move counter, pause state, and history records
- Simple Windows GUI build with EasyX

## Project Structure

```text
PBLF2048/
├─ assets/
│  └─ images/              # Original image assets kept with the project
├─ build/                  # Build outputs and runtime data
│  ├─ data/                # Game record file generated at runtime
│  ├─ win32/
│  └─ x64/
├─ include/                # Header files
├─ src/                    # C++ source files
├─ .gitignore
├─ Makefile
├─ PBLF2048.vcxproj
├─ PBLF2048.vcxproj.filters
└─ README.md
```

## Requirements

- Windows
- Visual Studio 2022 with C++ workload, or a compatible MSVC toolchain
- EasyX installed and available to Visual Studio

## Build

### Visual Studio

1. Open `PBLF2048.sln`.
2. Select `Release|x86`, `Release|x64`, or another target.
3. Build the project.

Build outputs are written into:

- `build/win32/Release/`
- `build/win32/Debug/`
- `build/x64/Release/`
- `build/x64/Debug/`

### Makefile

The included `Makefile` can be used with MSVC `cl` in a configured developer shell.

If your EasyX library path differs, override `EASYX_LIB` before building.

Example:

```powershell
mingw32-make EASYX_LIB="F:\VisualStudio\Product\VC\Auxiliary\VS\lib\x86\EasyXa.lib"
```

The Makefile output is written to `build/bin/PBLF.exe`.

## Run

After building, run the generated `PBLF.exe`.

At runtime, the game stores history data in:

```text
build/data/gameinfo.txt
```

## Controls

- `W / A / S / D`: move tiles
- `Arrow keys`: move tiles
- `R`: restart
- `P`: pause or resume
- `H`: show history
- `K`: choose board size
- `Q` or `Esc`: quit
- Mouse: click the on-screen buttons

## Notes

- The repository ignores Visual Studio cache files and compiled binaries.
- The `assets/images` directory preserves the original image resources from earlier versions of the project, even though the current UI is drawn directly with EasyX primitives.
