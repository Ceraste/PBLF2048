# PBLF2048

A small Windows desktop 2048 game project written in C++ with EasyX.

- [中文说明](./README_CN.md)
- [Repository Home](./README.md)
- [Project Notes](./PBLF2048/README.md)

## Repository Layout

```text
.
+-- PBLF2048.sln
+-- README.md
+-- README_CN.md
+-- README_EN.md
+-- .gitignore
`-- PBLF2048/
    +-- assets/
    |   `-- images/
    +-- build/
    +-- include/
    +-- src/
    +-- Makefile
    +-- PBLF2048.vcxproj
    +-- PBLF2048.vcxproj.filters
    `-- README.md
```

## Project Highlights

- 4x4 and 5x5 game modes
- Keyboard input and mouse button interaction
- Score, best score, move counter, pause state, and record history
- Visual Studio solution and project files included

## Build

1. Open `PBLF2048.sln` in Visual Studio.
2. Build `Release|x86` or `Release|x64`.
3. The executable is generated under `PBLF2048/build/`.

More project-specific details are documented in [PBLF2048/README.md](./PBLF2048/README.md).
