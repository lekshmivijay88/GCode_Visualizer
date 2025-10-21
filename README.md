# GCode Visualizer (C++)

# 🧩 CNC G-Code Visualizer (C++ & OpenGL)

A lightweight **modern C++ G-code visualizer** that parses and renders CNC toolpaths using simple **CLI** and **OpenGL**.

This repository contains a small tool, `GCodeVisualizer`, that parses G-code and renders the toolpath for inspection. It includes a parser, a toolpath visualizer component, and sample G-code files.

---

## ✨ Features

✅ **Supports standard G-code motion commands**
Geometric parsing of CNC G-code commands (G0, G1, G2, G3)
- G0 / G1 – Linear moves  
- G2 / G3 – Arc moves (Clockwise / Counter Clockwise, with I/J offsets)

✅ **Visual rendering**
- 2D orthographic toolpath display using OpenGL
- Colored toolpaths per motion type

✅ **Modular C++20 architecture**
- `GCodeParser` handles parsing and validation
- `ToolpathVisualizer` manages OpenGL rendering
- Built with CMake and minimal dependencies

---

## Repository layout

- `src/` — source files: `main.cpp`, `GCodeParser.cpp`, `ToolpathVisualizer.cpp`.
- `include/` — headers: `GCodeParser.hpp`, `ToolpathVisualizer.hpp`.
- `sample_files/` — example G-code files (`pocket_demo.gcode`, `pocket_demo_inner.gcode`).
- `build/` — out-of-source CMake build directory (generated).

## Requirements

- CMake 3.10+ (or matching your environment)
- A C++17-capable compiler (MSVC on Windows, clang/gcc on Linux/macOS)
- OpenGL development headers/libraries if the visualizer uses OpenGL (project currently builds with the existing CMake configuration)

## Build (Windows PowerShell)

Open PowerShell in the repository root and run:

```powershell
# Create and enter a build directory (optional: remove existing build for a clean build)
mkdir build; cd build

# Generate build files with CMake (use Visual Studio generator or default)
cmake ..

# Build the project
make

# The resulting executable will be in the build directory (e.g., GCodeVisualizer.exe)
```

## Run

From the `build` directory run the visualizer with a sample file:

```powershell
./GCodeVisualizer ../sample_files/pocket_demo_inner.gcode
```

If everything is wired correctly, the program will parse the G-code and open a viewer window showing the toolpath. The program also prints basic parsing and rendering status to the console.

## Sample files

Two sample files are provided in `sample_files/`:

- `pocket_demo.gcode` — Rounded rectangle pocket (outer contour)
- `pocket_demo_inner.gcode` — inner pocket demo used during testing
