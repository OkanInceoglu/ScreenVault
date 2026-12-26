# Changelog

All notable changes to ScreenVault will be documented in this file.

## [v1.1 - Day 2] - 2026-12-26

### Added
- `InventoryService` to separate business logic from the CLI layer.
- `CSVStorage` for `inventory.csv` persistence with comma/quote escaping, strict header validation, malformed row skipping with line-level warnings, and automatic `.bak` backups.
- Case-insensitive model search and delete with confirmation.
- Duplicate model detection for Monitors and TV sets.
- `InvalidPriceException` for price validation.
- 28 Release-safe (`-DNDEBUG`) unit checks in `tests/test_screenvault.cpp` integrated with CTest and GitHub Actions CI.

### Changed
- Refactored `src/main.cpp` to eliminate duplicate Monitor and TV input logic via the shared `readCommonDisplayFields` helper.
- Encapsulated CSV reload handling (`case 9`) without discarding `const` qualifiers on `InventoryService` getters.

### Fixed
- EOF (`Ctrl+Z` / `Ctrl+D`) handling in `main.cpp` to prevent infinite input loops.
- Strict numeric parsing rejecting `NaN` / `Inf` values.
- Integer overflow checks for `width * height`, `price += delta`, and `INT_MIN` discounts.
- Prevention of negative prices in constructor and negative results in `operator-=`.
- Fixed index-based search result display in `handleSearchMonitors` and `void` stream usage in `handleCompareNumbers`.

## [v1.0 - Day 1]

### Added
- Initial C++17 OOP implementation (`Monitor`, `TVSet`, `Exceptions.h`, `Utils.h`).
- Operator overloading (`+=`, `-=`, `<`, `>`, `operator int()`, `operator std::string()`, `operator<<`).
- Interactive CLI menu, sorting with lambdas, CMake configuration, and GitHub Actions CI.
