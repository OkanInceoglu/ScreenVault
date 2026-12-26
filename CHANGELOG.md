\# Changelog



All notable changes to ScreenVault will be documented in this file.



\## \[v1.1 - Day 2] - 2026-12-26

\### Added

\- `InventoryService` to separate business logic from UI.

\- `CSVStorage` for `inventory.csv` persistence with comma/quote escaping, malformed row skipping, and `.bak` automatic backups.

\- Case-insensitive model search (`Option 10`) and delete with confirmation (`Option 11`).

\- Duplicate model detection for Monitors and TV sets.

\- `InvalidPriceException` for price validation.

\- Unit test suite (`tests/test\_screenvault.cpp`) integrated with CTest and GitHub Actions CI.



\### Fixed

\- EOF (`Ctrl+Z` / `Ctrl+D`) handling in `main.cpp` to prevent infinite input loops.

\- Integer overflow checks for `width \* height` and `price += delta`.

\- Prevention of negative prices in constructor and negative results in `operator-=`.



\## \[v1.0 - Day 1]

\### Added

\- Initial C++17 OOP implementation (`Monitor`, `TVSet`, `Exceptions.h`, `Utils.h`).

\- Operator overloading (`+=`, `-=`, `<`, `>`, `operator int()`, `operator std::string()`, `operator<<`).

\- Interactive CLI menu, sorting with lambdas, CMake configuration, and GitHub Actions CI.



