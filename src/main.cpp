#include <iostream>
#include "Exceptions.h"
#include "Utils.h"

int main() {
    std::cout << "=== ScreenVault ===\n\n";

    std::cout << "[Integer values]\n";
    compareTopThree(350, 1200, 750);

    std::cout << "[Double values]\n";
    compareTopThree(52.5, 68.2, 41.8);

    std::cout << "[Custom Exceptions]\n";
    try {
        throw InvalidDimensionException("Width cannot be negative.");
    } catch (const std::exception& e) {
        std::cout << "Caught -> " << e.what() << "\n";
    }

    try {
        throw InvalidModelNameException("Model name cannot be empty.");
    } catch (const std::exception& e) {
        std::cout << "Caught -> " << e.what() << "\n";
    }

    return 0;
}
