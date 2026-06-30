# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build

```bash
# From the project root, configure (first time only)
cd build
cmake .. -G "Unix Makefiles"

# Compile
make
```

Outputs land in `build/`: `calculator.exe` (main app) and `test_calculator.exe` (test runner).

## Run

```bash
# Interactive calculator
./build/calculator.exe

# Run all tests
./build/test_calculator.exe

# Run a specific test by name (Google Test filter)
./build/test_calculator.exe --gtest_filter=CalculatorTest.Division
```

## Architecture

The project separates concerns across three layers:

- **`src/calculator.h` / `calculator.cpp`** — pure arithmetic functions (`add`, `subtract`, `multiply`, `divide`) plus console input helpers (`getNumber`, `getOperator`). No global state. `divide` returns `0` and prints a Korean-language error message when the divisor is `0`.
- **`src/main.cpp`** — UI loop: reads two numbers and an operator via the input helpers, dispatches to the arithmetic functions, prints the result.
- **`test/test_calculator.cpp`** — Google Test + Google Mock suite. Uses `TEST_F` fixtures (`CalculatorTest`) for basic cases and separate `TestWithParam` fixtures (`AdditionParamTest`, etc.) for parameterized cases. Captures stdout with `testing::internal::CaptureStdout()` to assert on the divide-by-zero error message.
- **`googletest/`** — bundled Google Test library, added via `add_subdirectory`.

`CMakeLists.txt` defines two targets: `calculator` (links only `src/`) and `test_calculator` (links `src/calculator.cpp` + gtest + gmock). The test binary has its own `main()` and calls `RUN_ALL_TESTS()`.

## Tech stack

- C++11, CMake, GCC/MinGW on Windows
- Google Test + Google Mock (bundled as a git submodule under `googletest/`)
