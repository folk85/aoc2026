# Advent of Code 2026

C++ solutions and tests for Days 1-12. Puzzle inputs are account-specific.

## Project structure

```text
CMakeLists.txt          Root CMake build and CTest configuration
.github/copilot-instructions.md
                        Repository-wide Copilot instructions
status-report.md        Puzzle progress, algorithms, and answers
dayN/
  description.txt       Puzzle statement (Day 1 uses description.md)
  input.txt             Puzzle input (Days 1 and 2 use input1.txt)
  solver.hpp, solver.cpp
                        Solver interface and implementation
  solution.cpp          Command-line entry point
  test_solution.cpp     Tests for that day
```

Some days have additional files: `solution_part2.cpp` or `part2.cpp`
provides a separate entry point; Day 11 also has `part2_solver.cpp`, and
Day 12 uses `contracted.hpp` for its boundary-graph algorithm.

## Build

Requirements: CMake 3.25 or newer, a C++20-capable compiler, and a build
tool such as Ninja. The code targets C++20 by default and is intended to
remain C++26-compatible. GCC 12 does not support C++26; to request it when
using a compiler and CMake version that do, configure with
`-DCMAKE_CXX_STANDARD=26`.

For example, in PowerShell with MSYS2 UCRT64 and Ninja:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;$env:PATH"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Use your own toolchain's paths as needed. For a multi-configuration generator
such as Visual Studio, omit `-DCMAKE_BUILD_TYPE` and add `--config Release`
to `cmake --build`; executables are then normally under `build\Release`.
To build a single target, use `cmake --build build --target day6_part2`.

## Run solutions

Programs read puzzle input from standard input. From the project root, using
a single-configuration Windows build:

```powershell
Get-Content -Raw .\day6\input.txt | & .\build\day6.exe
Get-Content -Raw .\day6\input.txt | & .\build\day6_part2.exe
Get-Content -Raw .\day9\input.txt | & .\build\day9.exe --part-two
```

Targets `day1`-`day4`, `day6`, and `day11` run Part One; corresponding
`day1_part2`-`day4_part2`, `day6_part2`, and `day11_part2` run Part Two.
`day9` runs Part One by default and Part Two with `--part-two`.
`day5`, `day7`, `day8`, and `day10` run Part Two; their Part One functions
remain available through their solver interfaces and tests. `day12` runs Part
One; its Part Two requires delivery on the Advent of Code website rather than
another calculation.

## Tests

CTest builds and registers one test executable per day by default:

```powershell
ctest --test-dir build --output-on-failure
ctest --test-dir build -R "^day6$" --output-on-failure
```

For multi-configuration generators add `-C Release`. Configure with
`-DBUILD_TESTING=OFF` to omit the test executables and registrations.
