# Miyo

A programming language.

## Requirements

- CMake 3.25+ and Ninja
- A C++23 compiler (tested with clang++ on Windows)
- Bison 3.8+ and Flex. On Windows: `winget install WinFlexBison.win_flex_bison`

## Build and test

```bash
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=clang++
```

```bash
cmake --build build
```

```bash
ctest --test-dir build --output-on-failure
```

Then run `bin/exe/miyo tests/main.mi`, or `bin/exe/miyo --help` to see the options.
