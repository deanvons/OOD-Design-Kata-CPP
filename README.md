# Library Management System Refactoring Activity

## Overview

This activity focuses on refactoring a library management system using SOLID principles. The aim is to transform the system from a tightly coupled and low cohesion design to a more maintainable, adaptable, and loosely coupled architecture.

### Branches

- **Main**: Contains the starting point of the project. This version of the system has tight coupling and low cohesion.
- **Solution**: This branch contains the refactored version of the system, adhering to SOLID principles.

## Activity Objective

The goal of this activity is to refactor the library management system in the `Main` branch by applying SOLID principles. You will start with a system that has tightly coupled classes and low cohesion and work towards making it more modular, maintainable, and scalable.

## Instructions

1. **Clone the Repository**: Start by cloning the repository and checking out the `Main` branch.

2. **Analyze the Current System**: Review the existing code on the `Main` branch to understand its structure and dependencies.

3. **Identify Issues**: Identify areas where the system is tightly coupled and lacks cohesion. Make a note of these areas for reference during the refactoring process.

4. **Refactor**: Switch to a `Solution` branch. Here, SOLID principles can be applied to refactor the system. Focused on:
    - Separating concerns and responsibilities into different classes.
    - Reducing dependencies between classes to achieve loose coupling.
    - Enhancing cohesion within individual classes.

5. **Compare and Learn**: After refactoring, compare your solution with the provided refactored version (will be discussed in class and then provided). Analyze the differences and understand the rationale behind each refactoring decision.

6. **Test and Validate**: Ensure that the refactored system is functioning as expected. Write tests to validate the behavior of the system and its components.

## Expected Outcome

By the end of this activity, you should have a clear understanding of how to apply SOLID principles to improve the design of a software system. The refactored library management system should demonstrate the benefits of these principles in creating a more robust, adaptable, and maintainable software architecture.

## Solution: SOLID refactor

This branch splits the original `LibraryManager` god class (public data members, all responsibilities in one type) into focused collaborators behind abstractions:

- [include/Interfaces/IBookRepository.hpp](include/Interfaces/IBookRepository.hpp), [IMemberRepository.hpp](include/Interfaces/IMemberRepository.hpp), [IBorrowingService.hpp](include/Interfaces/IBorrowingService.hpp) — small, role-specific abstractions (**ISP**) that `LibraryManager` depends on instead of concrete storage (**DIP**).
- [include/Repositories/InMemoryBookRepository.hpp](include/Repositories/InMemoryBookRepository.hpp), [InMemoryMemberRepository.hpp](include/Repositories/InMemoryMemberRepository.hpp) — own book/member CRUD respectively; each has exactly one reason to change (**SRP**).
- [include/Services/InMemoryBorrowingService.hpp](include/Services/InMemoryBorrowingService.hpp) — owns the borrow/return/view logic and the borrowed-books map, decoupled from how books/members are stored (**SRP**).
- [include/LibraryManager.hpp](include/LibraryManager.hpp) — a thin facade that wires the collaborators together via constructor injection and delegates every call. New storage backends (e.g. a database-backed repository) can be added by implementing the interfaces, with no changes to `LibraryManager` (**OCP**) and any conforming implementation can be substituted for another (**LSP**).
- [src/main.cpp](src/main.cpp) — the composition root: constructs the concrete `InMemory*` implementations and injects them into `LibraryManager`.

`Book` and `Member` ([include/Data/](include/Data/)) are unchanged — they were already simple, single-purpose data classes.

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
g++ -std=c++17 -Iinclude src/main.cpp -o library_management
./library_management
```

### What the demo does

`src/main.cpp` adds a couple of books, registers a member, borrows and returns a book, printing the library's and member's state at each step.
