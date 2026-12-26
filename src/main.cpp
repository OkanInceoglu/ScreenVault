#include <algorithm>
#include <cctype>
#include <cstddef>
#include <exception>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>

#include "InventoryService.h"
#include "Utils.h"

namespace {

constexpr const char* kInventoryFile = "inventory.csv";

std::string trim(const std::string& text) {
    const auto start = std::find_if_not(text.begin(), text.end(), [](unsigned char ch) {
        return std::isspace(ch);
    });
    const auto end = std::find_if_not(text.rbegin(), text.rend(), [](unsigned char ch) {
        return std::isspace(ch);
    }).base();
    return (start < end) ? std::string(start, end) : std::string{};
}

std::string toLower(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return text;
}

bool readLineSafe(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    if (!std::getline(std::cin, out)) {
        return false;  // EOF (Ctrl+Z / Ctrl+D) detected
    }
    out = trim(out);
    return true;
}

bool readIntSafe(const std::string& prompt, int& value) {
    std::string input;
    while (true) {
        if (!readLineSafe(prompt, input)) {
            return false;
        }
        try {
            std::size_t pos = 0;
            const int parsed = std::stoi(input, &pos);
            if (pos == input.size()) {
                value = parsed;
                return true;
            }
        } catch (const std::exception&) {
        }
        std::cout << "Invalid input. Please enter a valid whole number.\n";
    }
}

bool readDoubleSafe(const std::string& prompt, double& value) {
    std::string input;
    while (true) {
        if (!readLineSafe(prompt, input)) {
            return false;
        }
        try {
            std::size_t pos = 0;
            const double parsed = std::stod(input, &pos);
            if (pos == input.size() && std::isfinite(parsed)) {
                value = parsed;
                return true;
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
    std::cout << "=== ScreenVault v1.1 - Monitor & TV Manager ===\n"
              << "1. View all monitors\n"
              << "2. Add a new monitor\n"
              << "3. Update monitor price (increase / discount)\n"
              << "4. Sort monitors by price (Low to High)\n"
              << "5. Sort monitors by price (High to Low)\n"
              << "6. Sort monitors by screen size (Small to Large)\n"
              << "7. Compare 3 monitors by price\n"
              << "8. Compare 3 numbers (prices or sizes)\n"
              << "9. View / Add TV sets\n"
              << "10. Search monitor by model\n"
              << "11. Delete a monitor\n"
              << "0. Exit (auto-saves to CSV)\n";
}

}  // namespace

int main() {
    InventoryService service;

    if (service.loadFromCSV(kInventoryFile)) {
        std::cout << "Loaded catalog from " << kInventoryFile << ".\n\n";
    } else {
        service.seedDefaults();
        service.saveToCSV(kInventoryFile);
        std::cout << "Created new catalog in " << kInventoryFile << ".\n\n";
    }

    int choice = -1;
    while (choice != 0) {
        printMenu();
        if (!readIntSafe("Choose an option: ", choice)) {
            std::cout << "\nEOF detected. Saving catalog and exiting...\n";
            service.saveToCSV(kInventoryFile);
            break;
        }

        switch (choice) {
            case 1:
                printMonitors(service.getMonitors(), "Monitor Catalog");
                break;
            case 2: {
                std::string model;
                int width = 0, height = 0, price = 0;
                if (!readLineSafe("Model name: ", model) ||
                    !readIntSafe("Width (cm): ", width) ||
                    !readIntSafe("Height (cm): ", height) ||
                    !readIntSafe("Price ($): ", price)) {
                    std::cout << "\nInput cancelled (EOF).\n";
                    choice = 0;
                    break;
                }
                try {
                    service.addMonitor(Monitor(model, width, height, price));
                    service.saveToCSV(kInventoryFile);
                    std::cout << "Monitor added and saved to " << kInventoryFile << ".\n\n";
                } catch (const std::exception& e) {
                    std::cout << "Could not add monitor -> " << e.what() << "\n\n";
                }
                break;
            }
            case 3: {
                const auto& monitors = service.getMonitors();
                if (monitors.empty()) {
                    std::cout << "No monitors available to update.\n\n";
                    break;
                }
                printMonitors(monitors, "Select a Monitor");
                int index = 0, delta = 0;
                if (!readIntSafe("Enter monitor index: ", index)) {
                    choice = 0;
                    break;
                }
                if (!isValidIndex(index, monitors.size())) {
                    std::cout << "Invalid selection.\n\n";
                    break;
                }
                if (!readIntSafe("Amount to add (use negative for discount, e.g. -50): ", delta)) {
                    choice = 0;
                    break;
                }
                try {
                    service.adjustMonitorPrice(static_cast<std::size_t>(index), delta);
                    service.sortByPriceAsc();
                    service.saveToCSV(kInventoryFile);
                    printMonitors(service.getMonitors(), "Updated Catalog (Sorted & Saved)");
                } catch (const std::exception& e) {
                    std::cout << "Could not update price -> " << e.what() << "\n\n";
                }
                break;
            }
            case 4:
                service.sortByPriceAsc();
                printMonitors(service.getMonitors(), "Monitors by Price (Low to High)");
                break;
            case 5:
                service.sortByPriceDesc();
                printMonitors(service.getMonitors(), "Monitors by Price (High to Low)");
                break;
            case 6:
                service.sortByAreaAsc();
                printMonitors(service.getMonitors(), "Monitors by Screen Size (Small to Large)");
                break;
            case 7: {
                const auto& monitors = service.getMonitors();
                if (monitors.size() < 3) {
                    std::cout << "You need at least 3 monitors to compare.\n\n";
                    break;
                }
                printMonitors(monitors, "Select 3 Monitors to Compare");
                int i1 = 0, i2 = 0, i3 = 0;
                if (!readIntSafe("First monitor index: ", i1) ||
                    !readIntSafe("Second monitor index: ", i2) ||
                    !readIntSafe("Third monitor index: ", i3)) {
                    choice = 0;
                    break;
                }
                if (!isValidIndex(i1, monitors.size()) ||
                    !isValidIndex(i2, monitors.size()) ||
                    !isValidIndex(i3, monitors.size())) {
                    std::cout << "Invalid selection.\n\n";
                    break;
                }
                std::cout << "\n";
                compareTopThree(monitors[static_cast<std::size_t>(i1)],
                                monitors[static_cast<std::size_t>(i2)],
                                monitors[static_cast<std::size_t>(i3)]);
                break;
            }
            case 8: {
                int type = 0;
                if (!readIntSafe("\nCompare (1 = Whole numbers, 2 = Decimals): ", type)) {
                    choice = 0;
                    break;
                }
                if (type == 1) {
                    int a = 0, b = 0, c = 0;
                    if (!readIntSafe("First number: ", a) ||
                        !readIntSafe("Second number: ", b) ||
                        !readIntSafe("Third number: ", c)) {
                        choice = 0;
                        break;
                    }
                    std::cout << "\n";
                    compareTopThree(a, b, c);
                } else if (type == 2) {
                    double a = 0.0, b = 0.0, c = 0.0;
                    if (!readDoubleSafe("First number: ", a) ||
                        !readDoubleSafe("Second number: ", b) ||
                        !readDoubleSafe("Third number: ", c)) {
                        choice = 0;
                        break;
                    }
                    std::cout << "\n";
                    compareTopThree(a, b, c);
                } else {
                    std::cout << "Invalid selection.\n\n";
                }
                break;
            }
            case 9: {
                printTVSets(service.getTVSets());
                int addOption = 0;
                if (!readIntSafe("Add a new TV? (1 = Yes, 0 = No): ", addOption)) {
                    choice = 0;
                    break;
                }
                if (addOption != 1) {
                    std::cout << "\n";
                    break;
                }
                std::string model;
                int width = 0, height = 0, price = 0, resolution = 0;
                if (!readLineSafe("TV model name: ", model) ||
                    !readIntSafe("Width (cm): ", width) ||
                    !readIntSafe("Height (cm): ", height) ||
                    !readIntSafe("Price ($): ", price) ||
                    !readIntSafe("Vertical resolution (e.g. 1080, 2160): ", resolution)) {
                    choice = 0;
                    break;
                }
                try {
                    service.addTVSet(TVSet(model, width, height, price, resolution));
                    service.saveToCSV(kInventoryFile);
                    std::cout << "TV added and saved to " << kInventoryFile << ".\n\n";
                } catch (const std::exception& e) {
                    std::cout << "Could not add TV -> " << e.what() << "\n\n";
                }
                break;
            }
            case 10: {
                std::string keyword;
                if (!readLineSafe("Enter model keyword to search: ", keyword)) {
                    choice = 0;
                    break;
                }
                const auto matches = service.searchMonitorsByModel(keyword);
                const auto& monitors = service.getMonitors();
                std::cout << "\n--- Search Results ---\n";
                if (matches.empty()) {
                    std::cout << "No monitors matched \"" << keyword << "\".\n";
                } else {
                    for (std::size_t idx : matches) {
                        std::cout << "[" << idx << "] " << monitors[idx] << "\n";
                    }
                }
                std::cout << "\n";
                break;
            }
            case 11: {
                const auto& monitors = service.getMonitors();
                if (monitors.empty()) {
                    std::cout << "No monitors available to delete.\n\n";
                    break;
                }
                printMonitors(monitors, "Select a Monitor to Delete");
                int index = 0;
                if (!readIntSafe("Enter monitor index: ", index)) {
                    choice = 0;
                    break;
                }
                if (!isValidIndex(index, monitors.size())) {
                    std::cout << "Invalid selection.\n\n";
                    break;
                }
                std::string confirm;
                if (!readLineSafe("Are you sure you want to delete this monitor? (y/n): ", confirm)) {
                    choice = 0;
                    break;
                }
                confirm = toLower(confirm);
                if (confirm != "y" && confirm != "yes") {
                    std::cout << "Deletion cancelled.\n\n";
                    break;
                }
                service.deleteMonitor(static_cast<std::size_t>(index));
                service.saveToCSV(kInventoryFile);
                std::cout << "Monitor deleted and catalog saved.\n\n";
                break;
            }
            case 0:
                service.saveToCSV(kInventoryFile);
                std::cout << "Catalog saved. Goodbye.\n";
                break;
            default:
                std::cout << "Unknown option. Please try again.\n\n";
                break;
        }
    }

    return 0;
}
