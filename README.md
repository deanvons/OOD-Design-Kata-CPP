# OOD Design Kata — Library Management Refactor

A small header-only C++ library modeling a library management system (`Book`, `Member`, `LibraryManager`), used as a refactoring kata for object-oriented design.

## Structure

- [include/Data/Book.hpp](include/Data/Book.hpp) — `Book` entity (title, author)
- [include/Data/Member.hpp](include/Data/Member.hpp) — `Member` entity (name, member ID)
- [include/LibraryManager.hpp](include/LibraryManager.hpp) — manages books, members, and borrowing
- [src/main.cpp](src/main.cpp) — demo program exercising the API

## Build & run

Requires a C++17 compiler and CMake 3.15+.

```sh
cmake -B build -S .
cmake --build build --config Debug
```

Then run the executable. On Windows with the default (Visual Studio) generator, CMake produces a per-config subdirectory:

```sh
./build/Debug/library_management.exe
```

On single-config generators (e.g. Ninja, Unix Makefiles) it's simply:

```sh
./build/library_management
```

Or compile directly:

```sh
g++ -std=c++17 -Iinclude -Iinclude/Data src/main.cpp -o library_management
./library_management
```

## What the demo does

`src/main.cpp` adds a couple of books, registers a member, borrows and returns a book, printing the library's and member's state at each step.
