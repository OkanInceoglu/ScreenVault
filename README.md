# ScreenVault

[![C++17 Build & Test](https://github.com/OkanInceoglu/ScreenVault/actions/workflows/ci.yml/badge.svg)](https://github.com/OkanInceoglu/ScreenVault/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![CMake](https://img.shields.io/badge/CMake-3.16%2B-064F8C.svg)
![Release](https://img.shields.io/badge/Release-v1.1-brightgreen.svg)
![License](https://img.shields.io/badge/License-MIT-yellow.svg)

**ScreenVault** is a modular, tested C++17 console application for managing, comparing, and persisting Monitor and TV inventory with strict CSV validation, overflow safety, and automated CTest integration.

## Features

- **OOP & Domain Modeling:**
  - `Monitor` base class and `TVSet` derived class with virtual destructor.
  - Operator overloading (`+=`, `-=`, `<`, `>`, `operator int()`, `operator std::string()`, `operator<<`).
  - Custom exception hierarchy (`InvalidModelNameException`, `InvalidDimensionException`, `InvalidPriceException`).
- **Modular Architecture:**
  - `InventoryService` (`src/InventoryService.h/.cpp`) – Business logic, case-insensitive search, duplicate model prevention, sorting, and price updates.
  - `CSVStorage` (`src/CSVStorage.h/.cpp`) – Strict CSV persistence with comma/quote escaping, header validation, malformed row skipping with line-level warnings, and automatic `.bak` backups.
  - `main.cpp` – Thin, EOF-safe CLI layer with strict numeric parsing (`NaN`/`Inf` rejection) and shared input helpers (`readCommonDisplayFields`).
- **Security & Reliability:**
  - Integer overflow protection for screen area (`width * height`), price updates (`price += delta`), and `INT_MIN` discounts.
  - Prevention of negative prices and discounts that drop prices below zero.
  - Safe EOF (`Ctrl+Z` / `Ctrl+D`) handling to prevent infinite input loops.
- **Automated Testing & CI/CD:**
  - 28 Release-safe (`-DNDEBUG`) unit checks in `tests/test_screenvault.cpp` covering constructors, inheritance, exceptions, operators, overflow protection, `InventoryService`, and `CSVStorage`.
  - CMake + CTest integration and GitHub Actions CI.

## Project Structure

ScreenVault/
├── .github/workflows/ci.yml   # GitHub Actions build & test pipeline
├── src/
│   ├── Exceptions.h           # Custom exception classes
│   ├── Monitor.h / .cpp       # Monitor entity & operators
│   ├── TVSet.h / .cpp         # TVSet entity (inherits Monitor)
│   ├── CSVStorage.h / .cpp    # Strict CSV load/save & .bak backups
│   ├── InventoryService.h/.cpp# Inventory business logic
│   ├── Utils.h                # compareTopThree<T> template
│   └── main.cpp               # CLI user interface
├── tests/
│   └── test_screenvault.cpp   # 28 Release-safe unit tests
├── CHANGELOG.md
├── CMakeLists.txt
├── LICENSE
└── README.md

## Quick Start

### Build & Test with CMake (Recommended)

git clone https://github.com/OkanInceoglu/ScreenVault.git
cd ScreenVault
cmake -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure

### Direct Compilation with g++

g++ -std=c++17 -Wall -Wextra -Wpedantic src/main.cpp src/Monitor.cpp src/TVSet.cpp src/CSVStorage.cpp src/InventoryService.cpp -o ScreenVault

### Run

Windows: .\build\Release\ScreenVault.exe
Linux/macOS: ./ScreenVault

## CLI Preview

=== ScreenVault Inventory Menu ===
1. Add Monitor
2. Add TV Set
3. List Inventory
4. Search Monitors by Model
5. Adjust Monitor Price
6. Delete Monitor
7. Compare Three Numbers
8. Save to CSV
9. Load from CSV
0. Exit
Choice:

## Changelog

See [CHANGELOG.md](CHANGELOG.md) for version history and detailed release notes.

## License

This project is licensed under the MIT License – see the [LICENSE](LICENSE) file for details.
