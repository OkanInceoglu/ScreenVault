# ScreenVault

[![C++17 Build & Test](https://github.com/OkanInceoglu/ScreenVault/actions/workflows/ci.yml/badge.svg)](https://github.com/OkanInceoglu/ScreenVault/actions/workflows/ci.yml)

**ScreenVault** is a modular, tested C++17 console application for managing, comparing, and persisting Monitor and TV inventory.

---

## Features

- **OOP & Domain Modeling:** `Monitor` base class and `TVSet` derived class with virtual destructor, operator overloading (`+=`, `-=`, `<`, `>`, `operator int()`, `operator std::string()`, `operator<<`), and custom exceptions (`InvalidModelNameException`, `InvalidDimensionException`, `InvalidPriceException`).
- **Modular Architecture:**
  - `InventoryService` (`src/InventoryService.h/.cpp`) – Business logic, case-insensitive search, duplicate model prevention, sorting, and price updates.
  - `CSVStorage` (`src/CSVStorage.h/.cpp`) – Strict CSV persistence with comma/quote escaping, header validation, malformed row skipping with line-level warnings, and automatic `.bak` backups.
  - `main.cpp` – Thin, EOF-safe CLI layer with strict numeric parsing (`NaN`/`Inf` rejection).
- **Security & Reliability:**
  - Integer overflow protection for screen area (`width * height`), price updates (`price += delta`), and `INT_MIN` discounts.
  - Prevention of negative prices and discounts that drop prices below zero.
  - Safe EOF (`Ctrl+Z` / `Ctrl+D`) handling to prevent infinite input loops.
- **Automated Testing & CI/CD:**
  - 28 Release-safe (`-DNDEBUG`) unit checks in `tests/test_screenvault.cpp` covering constructors, inheritance, exceptions, operators, overflow protection, `InventoryService`, and `CSVStorage`.
  - CMake + CTest integration and GitHub Actions CI.

---

## Project Structure

```text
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
