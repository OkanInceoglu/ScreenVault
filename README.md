# ScreenVault

[![C++17 Build & Test](https://github.com/OkanInceoglu/ScreenVault/actions/workflows/ci.yml/badge.svg)](https://github.com/OkanInceoglu/ScreenVault/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![CMake](https://img.shields.io/badge/CMake-3.16%2B-064F8C.svg)
![Release](https://img.shields.io/badge/Release-v1.1-brightgreen.svg)
![License](https://img.shields.io/badge/License-MIT-yellow.svg)

A modular, tested C++17 console application for managing, comparing, and persisting Monitor and TV inventory with strict CSV validation, overflow safety, and automated CTest integration.

## Project Overview

**ScreenVault** is designed with clean separation of concerns—isolating domain models, business logic (`InventoryService`), file persistence (`CSVStorage`), and an EOF-safe CLI layer (`main.cpp`).

It focuses on defensive C++17 programming, reliable data storage, and reproducible builds with CMake on supported platforms.

## Features & OOP Concepts

- **Inheritance & Polymorphism:** `Monitor` base class and `TVSet` derived class with a virtual destructor.
- **Operator Overloading:** Custom implementations for `+=`, `-=`, `<`, `>`, `operator int()`, `operator std::string()`, and `operator<<`.
- **Templates:** Generic `compareTopThree<T>` utility in `src/Utils.h`.
- **Custom Exceptions:** Dedicated exception hierarchy (`InvalidModelNameException`, `InvalidDimensionException`, `InvalidPriceException`).
- **Modular Architecture:**
  - `InventoryService` – Case-insensitive search, duplicate model prevention, lambda-based sorting, and price adjustments.
  - `CSVStorage` – Decoupled file persistence layer.
  - `main.cpp` – CLI layer with shared input helpers (`readCommonDisplayFields`).

## Security & Reliability

- **Integer Overflow Protection:** Bounds checks for screen area (`width * height`), price updates (`price += delta`), and `INT_MIN` discounts.
- **Input Validation:** Strict numeric parsing that rejects `NaN`, `Inf`, negative prices, and discounts that would drop prices below zero.
- **EOF-Safe CLI:** Proper handling of `Ctrl+Z` (Windows) and `Ctrl+D` (Linux/macOS) to prevent infinite input loops.
- **Compiler Warnings:** GCC build uses `-Wall -Wextra -Wpedantic`.

## CSV Import/Export & Backup

- **Export (`inventory.csv`):** Writes structured inventory data with proper comma and quote escaping.
- **Import Validation:** Enforces strict header validation, skips malformed rows safely, and prints line-numbered warnings without crashing.
- **Automatic Backups:** Creates a `.bak` backup copy automatically before overwriting existing CSV files.

## Requirements

- **Compiler:** C++17-compatible compiler (MSVC 2019+, GCC 9+, or Clang 10+).
- **Build System:** CMake 3.16+.
- **Version Control:** Git.

## Installation

Clone the repository:

```bash
git clone https://github.com/OkanInceoglu/ScreenVault.git
cd ScreenVault
```

### Build with CMake

**Windows (Visual Studio / MSVC):**

```powershell
cmake -S . -B build
cmake --build build --config Release
```

Run:

```powershell
.\build\Release\ScreenVault.exe
```

**Linux:**

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Run:

```bash
./build/ScreenVault
```

### Direct Compilation with g++ (Linux)

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic src/main.cpp src/Monitor.cpp src/TVSet.cpp src/CSVStorage.cpp src/InventoryService.cpp -o ScreenVault
```

Run:

```bash
./ScreenVault
```

## Quick Start

After launching ScreenVault:

- **1–2:** Add Monitors or TV sets.
- **3:** List inventory.
- **4:** Search monitors by model.
- **5:** Adjust monitor price.
- **6:** Delete a monitor.
- **7:** Compare three numbers.
- **8–9:** Save to or load from `inventory.csv`.
- **0:** Exit.

## CLI Preview

```text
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
```

## Testing

The project includes **28 Release-safe unit checks** in `tests/test_screenvault.cpp`, covering constructors, inheritance, exceptions, operators, overflow protection, `InventoryService`, and `CSVStorage`.

Run the test suite:

**Windows:**

```powershell
ctest --test-dir build -C Release --output-on-failure
```

**Linux:**

```bash
ctest --test-dir build --output-on-failure
```

Expected result:

```text
100% tests passed out of 1
```

## Project Structure

```text
ScreenVault/
├── .github/workflows/ci.yml
├── src/
│   ├── Exceptions.h
│   ├── Monitor.h / .cpp
│   ├── TVSet.h / .cpp
│   ├── CSVStorage.h / .cpp
│   ├── InventoryService.h / .cpp
│   ├── Utils.h
│   └── main.cpp
├── tests/
│   └── test_screenvault.cpp
├── CHANGELOG.md
├── CMakeLists.txt
├── LICENSE
└── README.md
```

## License

This project is licensed under the **MIT License** – see the [LICENSE](LICENSE) file for details.