# Miyo

A programming language. So far it parses a file and prints its AST.

## Layout

| Path | What it holds |
|---|---|
| `grammar/miyo.y` | the syntax rules (Bison) |
| `grammar/miyo.l` | the tokens (Flex) |
| `source/ast/` | the AST and its printer |
| `source/parser/` | the parser's interface, `parser::parse` |
| `source/support/` | source files, errors and how they're printed, colours |
| `source/main.cpp` | the command line, using [clapp](https://github.com/acctress/clapp) |
| `tests/` | each `x.mi` must print exactly `x.expected` |

The generated parser goes in `build/generated/`.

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
