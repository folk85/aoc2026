# Advent of Code 2026

C++ and Python solutions and tests for Days 1-12. Puzzle inputs are account-specific.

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
  solver.py             Python solver and command-line entry point
  test_solver.py        Python tests for that day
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

## Python solutions

The Python implementations use only the standard library and require Python
3.10 or later. Each solver reads standard input and selects the puzzle part
with `--part` (default: `1`); Day 12 has no computational Part Two.

| Day | Approach |
|---|---|
| 1 | Count IDs, then sort by frequency; O(n + k log k) time and O(k) space for n IDs and k distinct IDs. |
| 2 | Track positions on the color cycle; Part Two greedily selects the farthest available color. O(n) time and O(1) space. |
| 3 | Check axis-aligned corners, or pairs of diagonal corners for arbitrary orientations. Part Two takes O(t²) time and O(t) space for t trees. |
| 4 | Test candidate periods while matching known barcode colors. O(n²) worst-case time and O(n) space per barcode. |
| 5 | Breadth-first search over reachable display values. Part Two uses O(10000b) time and O(10000) space for b buttons. |
| 6 | Use BFS distances from grid corners to reconstruct coordinates, then test rotations and reflections. O(V + E) time and space. |
| 7 | Resolve dependencies; if necessary, use sparse exact Gaussian elimination. Worst-case O(V³) arithmetic operations and O(V²) space. |
| 8 | Map each requested character backward through reversed copy blocks, without constructing the expanded string. O(L log log N) mapping steps for L characters at position N, with O(L) output space. |
| 9 | Propagate possible trace shapes; Part Two branches and prunes disconnected possibilities. Search is exponential in the worst case. |
| 10 | A* over joint robot positions with distance-based lower bounds. Time and space are exponential in the number of robots in the worst case. |
| 11 | Execute the instructions or propagate disjoint intervals backward from the target. Cost depends on the number of intervals generated. |
| 12 | Contract room-boundary graphs bottom-up using shortest paths instead of expanding the full grid. Cost depends on the number of reachable boundary ports per room and level. |

```powershell
Get-Content -Raw .\day6\input.txt | python .\day6\solver.py --part 2
python .\day6\test_solver.py
```

Run all Python test files independently from the project root:

```powershell
foreach ($day in 1..12) {
    python ".\day$day\test_solver.py"
    if ($LASTEXITCODE -ne 0) { throw "Day $day tests failed" }
}
```
