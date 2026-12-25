# ScreenVault

A modular C++17 console application for managing, sorting, and comparing Monitors and TV sets.

## Features
- **Inventory Management:** View and add Monitors and TV sets.
- **Custom Exceptions:** Input validation via `InvalidModelNameException` and `InvalidDimensionException`.
- **Operator Overloading:** Price adjustments (`+=`, `-=`), comparisons (`<`, `>`), stream output (`<<`), and type conversions (`int`, `std::string`).
- **Generic Comparison:** Template function `compareTopThree<T>` for descending comparisons of monitors, integers, or doubles.
- **Sorting:** Sort monitors by price (ascending/descending) and screen area using `std::sort` and lambdas.
- **Inheritance:** `TVSet` inherits from `Monitor` and adds vertical resolution.

## Project Structure
- `src/Exceptions.h` — Custom exception classes
- `src/Utils.h` — Template comparison function
- `src/Monitor.h` / `src/Monitor.cpp` — Base Monitor class
- `src/TVSet.h` / `src/TVSet.cpp` — Derived TVSet class
- `src/main.cpp` — Modular menu-driven console interface

## Build & Run

Using `g++`:
```bash
g++ -std=c++17 src/*.cpp -o ScreenVault
./ScreenVault
