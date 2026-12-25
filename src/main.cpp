#include <algorithm>
#include <cctype>
#include <cstddef>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "Monitor.h"
#include "TVSet.h"
#include "Utils.h"

namespace {

std::string trim(const std::string& text) {
    const auto start = std::find_if_not(text.begin(), text.end(), [](unsigned char ch) {
        return std::isspace(ch);
    });
    const auto end = std::find_if_not(text.rbegin(), text.rend(), [](unsigned char ch) {
        return std::isspace(ch);
    }).base();

    return (start < end) ? std::string(start, end) : std::string{};
}

std::string readLine(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    std::getline(std::cin, line);
    return trim(line);
}

int readInt(const std::string& prompt) {
    while (true) {
        const std::string input = readLine(prompt);
        try {
            std::size_t pos = 0;
            const int value = std::stoi(input, &pos);
            if (pos == input.size()) {
                return value;
            }
        } catch (const std::exception&) {
        }
        std::cout << "Invalid input. Please enter a valid whole number.\n";
    }
}

double readDouble(const std::string& prompt) {
    while (true) {
        const std::string input = readLine(prompt);
        try {
            std::size_t pos = 0;
            const double value = std::stod(input, &pos);
            if (pos == input.size()) {
                return value;
            }
        } catch (const std::exception&) {
        }
        std::cout << "Invalid input. Please enter a valid decimal number.\n";
    }
}

bool isValidIndex(int index, std::size_t size) {
    return index >= 0 && static_cast<std::size_t>(index) < size;
}

void printMonitors(const std::vector<Monitor>& monitors, const std::string& title) {
    std::cout << "\n--- " << title << " ---\n";
    if (monitors.empty()) {
        std::cout << "No monitors in the catalog.\n\n";
        return;
    }
    for (std::size_t i = 0; i < monitors.size(); ++i) {
        std::cout << "[" << i << "] " << monitors[i] << "\n";
    }
    std::cout << "\n";
}

void printTVSets(const std::vector<TVSet>& tvSets) {
    std::cout << "\n--- TV Catalog ---\n";
    if (tvSets.empty()) {
        std::cout << "No TV sets in the catalog.\n\n";
        return;
    }
    for (std::size_t i = 0; i < tvSets.size(); ++i) {
        std::cout << "[" << i << "] " << tvSets[i] << "\n";
    }
    std::cout << "\n";
}

void printMenu() {
    std::cout << "=== ScreenVault - Monitor & TV Manager ===\n"
              << "1. View all monitors\n"
              << "2. Add a new monitor\n"
              << "3. Update monitor price (increase / discount)\n"
              << "4. Sort monitors by price (Low to High)\n"
              << "5. Sort monitors by price (High to Low)\n"
              << "6. Sort monitors by screen size (Small to Large)\n"
              << "7. Compare 3 monitors by price\n"
              << "8. Compare 3 numbers (prices or sizes)\n"
              << "9. View / Add TV sets\n"
              << "0. Exit\n";
}

void handleAddMonitor(std::vector<Monitor>& inventory) {
    const std::string model = readLine("Model name: ");
    const int width = readInt("Width (cm): ");
    const int height = readInt("Height (cm): ");
    const int price = readInt("Price ($): ");

    try {
        inventory.emplace_back(model, width, height, price);
        std::cout << "Monitor added to the catalog.\n\n";
    } catch (const std::exception& e) {
        std::cout << "Could not add monitor -> " << e.what() << "\n\n";
    }
}

void handleAdjustPrice(std::vector<Monitor>& inventory) {
    if (inventory.empty()) {
        std::cout << "No monitors available to update.\n\n";
        return;
    }

    printMonitors(inventory, "Select a Monitor");
    const int index = readInt("Enter monitor index: ");
    if (!isValidIndex(index, inventory.size())) {
        std::cout << "Invalid selection.\n\n";
        return;
    }

    const int delta = readInt("Amount to add (use negative for discount, e.g. -50): ");
    Monitor& selected = inventory[static_cast<std::size_t>(index)];
    if (delta >= 0) {
        selected += delta;
    } else {
        selected -= (-delta);
    }

    std::sort(inventory.begin(), inventory.end());
    printMonitors(inventory, "Updated Catalog (Sorted Low to High)");
}

void handleCompareMonitors(const std::vector<Monitor>& inventory) {
    if (inventory.size() < 3) {
        std::cout << "You need at least 3 monitors to compare.\n\n";
        return;
    }

    printMonitors(inventory, "Select 3 Monitors to Compare");
    const int i1 = readInt("First monitor index: ");
    const int i2 = readInt("Second monitor index: ");
    const int i3 = readInt("Third monitor index: ");

    if (!isValidIndex(i1, inventory.size()) ||
        !isValidIndex(i2, inventory.size()) ||
        !isValidIndex(i3, inventory.size())) {
        std::cout << "Invalid selection.\n\n";
        return;
    }

    std::cout << "\n";
    compareTopThree(
        inventory[static_cast<std::size_t>(i1)],
        inventory[static_cast<std::size_t>(i2)],
        inventory[static_cast<std::size_t>(i3)]
    );
}

void handleCompareNumbers() {
    const int type = readInt("\nCompare (1 = Whole numbers, 2 = Decimals): ");
    if (type == 1) {
        const int a = readInt("First number: ");
        const int b = readInt("Second number: ");
        const int c = readInt("Third number: ");
        std::cout << "\n";
        compareTopThree(a, b, c);
    } else if (type == 2) {
        const double a = readDouble("First number: ");
        const double b = readDouble("Second number: ");
        const double c = readDouble("Third number: ");
        std::cout << "\n";
        compareTopThree(a, b, c);
    } else {
        std::cout << "Invalid selection.\n\n";
    }
}

void handleTVSection(std::vector<TVSet>& tvInventory) {
    printTVSets(tvInventory);
    const int addOption = readInt("Add a new TV? (1 = Yes, 0 = No): ");
    if (addOption != 1) {
        std::cout << "\n";
        return;
    }

    const std::string model = readLine("TV model name: ");
    const int width = readInt("Width (cm): ");
    const int height = readInt("Height (cm): ");
    const int price = readInt("Price ($): ");
    const int resolution = readInt("Vertical resolution (e.g. 1080, 2160): ");

    try {
        tvInventory.emplace_back(model, width, height, price, resolution);
        std::cout << "TV added to the catalog.\n\n";
    } catch (const std::exception& e) {
        std::cout << "Could not add TV -> " << e.what() << "\n\n";
    }
}

void seedCatalog(std::vector<Monitor>& inventory, std::vector<TVSet>& tvInventory) {
    inventory.emplace_back("Dell UltraSharp U2723QE", 61, 36, 580);
    inventory.emplace_back("LG UltraGear 27GP850", 61, 37, 420);
    inventory.emplace_back("Samsung Odyssey G5", 71, 42, 310);
    inventory.emplace_back("ASUS ProArt PA248QV", 53, 32, 240);

    tvInventory.emplace_back("Sony Bravia XR", 122, 71, 1100, 2160);
}

}  // namespace

int main() {
    std::vector<Monitor> inventory;
    std::vector<TVSet> tvInventory;
    seedCatalog(inventory, tvInventory);

    int choice = -1;
    while (choice != 0) {
        printMenu();
        choice = readInt("Choose an option: ");

        switch (choice) {
            case 1:
                printMonitors(inventory, "Monitor Catalog");
                break;
            case 2:
                handleAddMonitor(inventory);
                break;
            case 3:
                handleAdjustPrice(inventory);
                break;
            case 4:
                std::sort(inventory.begin(), inventory.end());
                printMonitors(inventory, "Monitors by Price (Low to High)");
                break;
            case 5:
                std::sort(inventory.begin(), inventory.end(),
                          [](const Monitor& a, const Monitor& b) { return a > b; });
                printMonitors(inventory, "Monitors by Price (High to Low)");
                break;
            case 6:
                std::sort(inventory.begin(), inventory.end(),
                          [](const Monitor& a, const Monitor& b) {
                              return static_cast<int>(a) < static_cast<int>(b);
                          });
                printMonitors(inventory, "Monitors by Screen Size (Small to Large)");
                break;
            case 7:
                handleCompareMonitors(inventory);
                break;
            case 8:
                handleCompareNumbers();
                break;
            case 9:
                handleTVSection(tvInventory);
                break;
            case 0:
                std::cout << "Goodbye.\n";
                break;
            default:
                std::cout << "Unknown option. Please try again.\n\n";
                break;
        }
    }

    return 0;
}
