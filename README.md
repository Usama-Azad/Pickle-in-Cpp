# Pickle-in-C++

[![CI](https://github.com/Usama-Azad/Pickle-in-Cpp/actions/workflows/ci.yml/badge.svg)](https://github.com/Usama-Azad/Pickle-in-Cpp/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
![C++11](https://img.shields.io/badge/C%2B%2B-11%2B-blue)
![Header only](https://img.shields.io/badge/header--only-yes-brightgreen)

**Save C++ objects to a binary file and load them back, in one line.**
A tiny, dependency-free, header-only library inspired by Python's `pickle`.

```cpp
usa::Pickle pickle;
pickle.dump("scores", scores);   // writes scores.bin
pickle.load("scores", scores);   // reads it back
```

## Contents

- [Features](#features)
- [Installation](#installation)
- [Quick start](#quick-start)
- [API reference](#api-reference)
- [Error handling](#error-handling)
- [Supported types and limitations](#supported-types-and-limitations)
- [Building the examples and tests](#building-the-examples-and-tests)
- [Contributing](#contributing)
- [License](#license)

## Features

- **Simple:** four functions: `dump`, `load`, `dumps`, `loads`.
- **Header-only:** copy two files, no build step, no dependencies beyond the standard library.
- **Safe by default:** types that cannot be stored safely (e.g. `std::string`, `std::vector`, pointers) are rejected at **compile time**.
- **Clear errors:** invalid names, missing files and short or failed reads throw descriptive exceptions.
- **Works with** any C++11 (or newer) compiler: GCC, Clang, MSVC.

## Installation

### Option 1: copy the headers

Copy [`pickle.h`](pickle.h) and [`pickleException.h`](pickleException.h) into your project and include them:

```cpp
#include "pickle.h"
```

### Option 2: CMake

```cmake
include(FetchContent)
FetchContent_Declare(
  pickle
  GIT_REPOSITORY https://github.com/Usama-Azad/Pickle-in-Cpp.git
  GIT_TAG        master)
FetchContent_MakeAvailable(pickle)

target_link_libraries(your_target PRIVATE Pickle::pickle)
```

## Quick start

### Save an object

```cpp
#include <array>
#include <iostream>
#include "pickle.h"

int main()
{
    std::array<int, 100> squares;
    for (int i = 0; i < 100; i++)
        squares[i] = i * i;

    usa::Pickle pickle;
    pickle.dump("output", squares);   // creates output.bin
    return 0;
}
```

### Load it back

```cpp
#include <array>
#include <iostream>
#include "pickle.h"

int main()
{
    std::array<int, 100> squares;

    usa::Pickle pickle;
    pickle.load("output", squares);   // reads output.bin

    for (int v : squares)
        std::cout << v << "\n";
    return 0;
}
```

### Plain structs and C arrays

```cpp
struct Player { int id; double score; char grade; };

Player p{1, 98.5, 'A'};
pickle.dump("player", p);
pickle.load("player", p);

int values[5] = {1, 2, 3, 4, 5};
pickle.dumps("values", values);   // arrays use dumps / loads
pickle.loads("values", values);
```

More runnable code is in [`examples/`](examples).

## API reference

All functions are members of `usa::Pickle`. Pass the file name **without an extension**; `.bin` is added for you, and the file is created in the current working directory.

| Function | Description |
| --- | --- |
| `dump(filename, obj)` | Writes `obj` to `<filename>.bin`, replacing any existing file. |
| `load(filename, obj)` | Reads `<filename>.bin` into `obj`. |
| `dumps(filename, arr)` | Writes every element of the C array `arr` to `<filename>.bin`, replacing any existing file. |
| `loads(filename, arr)` | Reads `<filename>.bin` into the C array `arr`. |

The object you load into must have the same type as the one you saved.

## Error handling

All errors derive from `std::runtime_error`.

| Exception | Thrown when |
| --- | --- |
| `file_name_error` | The file name contains `.` or `*` (pass the name without extension). |
| `file_open_error` | The file can't be opened (missing, or no permission). |
| `file_write_error` | Writing fails (for example, the disk is full). |
| `file_read_error` | Reading fails, or the file is smaller than the object being loaded. |

```cpp
try {
    pickle.load("output", data);
} catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
}
```

## Supported types and limitations

Pickle writes an object's raw bytes. That is fast and simple, but it means:

- **Only trivially copyable types work:** `int`, `double`, `char`, plain structs, `std::array` of those, C arrays of those.
- **Types that own heap memory are not supported** (`std::string`, `std::vector`, `std::map`, raw pointers, and classes containing them). Saving them would store a meaningless address, so they fail to compile.
- **Files are not portable between systems.** Byte order, struct padding and type sizes can differ between platforms and compilers. Load a file on the same platform, compiler and build settings that wrote it. Don't use it as a long-term or cross-platform exchange format.
- **Don't load files you don't trust** into types where arbitrary bit patterns are invalid (for example `bool` or enums).

## Building the examples and tests

Requires CMake 3.14+ and a C++11 compiler.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Contributing

Issues and pull requests are welcome. Please run the tests before opening a PR, and add a test for any behaviour you change.

## License

Released under the [MIT License](LICENSE). © 2020-2021 [Usama Azad](https://github.com/Usama-Azad/).
