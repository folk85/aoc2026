# Project instructions

This repository contains Advent of Code 2026 solutions in C++. Read the
relevant day's description, input format, existing solver, and tests before
making changes. Puzzle inputs are account-specific.

## Solving puzzles

- Identify the problem type and choose an appropriate competitive-programming
  algorithm. Explain the approach and its time and space complexity.
- Use test-driven development: add focused tests before implementation, using
  published examples and independently checked edge cases. Verify expected
  values rather than guessing them.
- Implement both correctness and practical performance for the actual input.
  Avoid hard-coded answers and unjustified search limits. Use suitable integer
  types and handle overflow or invalid input explicitly where relevant.
- Preserve existing solutions and behavior when extending a puzzle to Part Two.
  Report the computed answer, tests run, and any unverified limitations.
- Do not submit answers or perform completion actions on Advent of Code unless
  the user explicitly requests it. Do not request or expose session cookies or
  credentials.

## Code and layout

- Follow the existing `dayN` layout: `solver.hpp` and `solver.cpp` for reusable
  logic, `solution.cpp` or a Part Two entry point for the CLI, and
  `test_solution.cpp` for tests. The CLI reads from standard input.
- Day 1 uses `description.md`; Days 1 and 2 use `input1.txt`. Other days use
  `description.txt` and `input.txt`. Check the actual files before assuming a
  new day follows the same naming.
- Reuse existing helpers and maintain the current public interfaces and CLI
  behavior. Keep changes focused, and update CMake targets and relevant
  documentation when adding source files, executables, tests, or days.
- CMake defaults to C++20 and the code should remain C++26-compatible.
  Request C++26 only when the installed compiler supports it; do not describe
  a C++20 or C++2b build as a verified C++26 build.

## Build and verification

Use the CMake and CTest workflow documented in `README.md`. For the installed
MSYS2 UCRT64 toolchain in PowerShell, commands can be run as follows:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;$env:PATH"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

Run the relevant day's tests and real input after changes. Use focused CTest
selection when appropriate, and run the complete suite for build-system or
cross-day changes. Keep `status-report.md` accurate when reporting puzzle
progress and distinguish computed answers from answers accepted on the site.
