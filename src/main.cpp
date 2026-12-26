#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "CSVStorage.h"
#include "InventoryService.h"
#include "Monitor.h"
#include "TVSet.h"
#include "Utils.h"

namespace {

constexpr const char* kDefaultCsvFile = "inventory.csv";

bool readLineSafe(std::string& out) {
    if (!std::getline(std::cin, out)) {
        return false;
    }
    return true;
}

bool readIntSafe(int& value) {
    std::string input;
    while (true) {
        if (!readLineSafe(input)) {
            return false;  // EOF (Ctrl+Z / Ctrl+D)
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
        std::cout << "Invalid integer. Please try again: ";
    }
}

bool readDoubleSafe(double& value) {
    std::string input;
    while (true) {
        if (!readLineSafe(input)) {
            return false;  // EOF (Ctrl+Z / Ctrl+D)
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
        std::cout << "Invalid number (NaN/Inf not allowed). Please try again: ";
    }
}

// Madde 13: Monitor ve TV ekleme kodlarındaki tekrarı azaltan ortak yardımcı fonksiyon
bool readCommonDisplayFields(std::string& model, int& width, int& height, int& price) {
    std::cout << "Model name: ";
    if (!readLineSafe(model)) {
        return false;
    }
    std::cout << "Width (cm): ";
    if (!readIntSafe(width)) {
        return false;
    }
    std::cout << "Height (cm): ";
    if (!readIntSafe(height)) {
        return false;
    }
    std::cout << "Price ($): ";
    if (!readIntSafe(price)) {
        return false;
    }
    return true;
}

void printMenu() {
    std::cout << "\n=== ScreenVault Inventory Menu ===\n"
              << "1. Add Monitor\n"
              << "2. Add TV Set\n"
              << "3. List Inventory\n"
              << "4. Search Monitors by Model\n"
              << "5. Adjust Monitor Price\n"
              << "6. Delete Monitor\n"
              << "7. Compare Three Numbers\n"
              << "8. Save to CSV\n"
              << "9. Load from CSV\n"
              << "0. Exit\n"
              << "Choice: ";
}

void handleAddMonitor(InventoryService& service) {
    std::string model;
    int width = 0, height = 0, price = 0;
    if (!readCommonDisplayFields(model, width, height, price)) {
        return;
    }
    try {
        service.addMonitor(Monitor(model, width, height, price));
        std::cout << "Monitor added successfully.\n";
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}

void handleAddTVSet(InventoryService& service) {
    std::string model;
    int width = 0, height = 0, price = 0, resolution = 0;
    if (!readCommonDisplayFields(model, width, height, price)) {
        return;
    }
    std::cout << "Vertical resolution (p): ";
    if (!readIntSafe(resolution)) {
        return;
    }
    try {
        service.addTVSet(TVSet(model, width, height, price, resolution));
        std::cout << "TV set added successfully.\n";
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}

void handleListInventory(const InventoryService& service) {
    const auto& monitors = service.getMonitors();
    const auto& tvSets = service.getTVSets();

    std::cout << "\n--- Monitors (" << monitors.size() << ") ---\n";
    for (std::size_t i = 0; i < monitors.size(); ++i) {
        std::cout << i << ". " << static_cast<std::string>(monitors[i]) << "\n";
    }

    std::cout << "\n--- TV Sets (" << tvSets.size() << ") ---\n";
    for (std::size_t i = 0; i < tvSets.size(); ++i) {
        std::cout << i << ". " << static_cast<std::string>(tvSets[i])
                  << " | Resolution: " << tvSets[i].getVerticalResolution() << "p\n";
    }
}

void handleSearchMonitors(const InventoryService& service) {
    std::cout << "Search keyword: ";
    std::string query;
    if (!readLineSafe(query)) {
        return;
    }
    const auto results = service.searchMonitorsByModel(query);
    if (results.empty()) {
        std::cout << "No matching monitors found.\n";
        return;
    }
    const auto& monitors = service.getMonitors();
    std::cout << "Found " << results.size() << " monitor(s):\n";
    for (std::size_t idx : results) {
        std::cout << "- [" << idx << "] " << static_cast<std::string>(monitors[idx]) << "\n";
    }
}

void handleAdjustMonitorPrice(InventoryService& service) {
    int index = 0, delta = 0;
    std::cout << "Monitor index: ";
    if (!readIntSafe(index) || index < 0) {
        std::cout << "Invalid index.\n";
        return;
    }
    std::cout << "Price change (negative for discount): ";
    if (!readIntSafe(delta)) {
        return;
    }
    try {
        service.adjustMonitorPrice(static_cast<std::size_t>(index), delta);
        std::cout << "Price updated successfully.\n";
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}

void handleDeleteMonitor(InventoryService& service) {
    int index = 0;
    std::cout << "Monitor index to delete: ";
    if (!readIntSafe(index) || index < 0) {
        std::cout << "Invalid index.\n";
        return;
    }
    if (service.deleteMonitor(static_cast<std::size_t>(index))) {
        std::cout << "Monitor deleted.\n";
    } else {
        std::cout << "Monitor index out of range.\n";
    }
}

void handleCompareNumbers() {
    double a = 0.0, b = 0.0, c = 0.0;
    std::cout << "First number: ";
    if (!readDoubleSafe(a)) return;
    std::cout << "Second number: ";
    if (!readDoubleSafe(b)) return;
    std::cout << "Third number: ";
    if (!readDoubleSafe(c)) return;

    compareTopThree(a, b, c);
}

}  // namespace

int main() {
    InventoryService service;

    while (true) {
        printMenu();
        int choice = -1;
        if (!readIntSafe(choice)) {
            std::cout << "\nInput stream closed. Exiting.\n";
            break;
        }

        switch (choice) {
            case 1:
                handleAddMonitor(service);
                break;
            case 2:
                handleAddTVSet(service);
                break;
            case 3:
                handleListInventory(service);
                break;
            case 4:
                handleSearchMonitors(service);
                break;
            case 5:
                handleAdjustMonitorPrice(service);
                break;
            case 6:
                handleDeleteMonitor(service);
                break;
            case 7:
                handleCompareNumbers();
                break;
            case 8: {
                if (CSVStorage::save(service.getMonitors(), service.getTVSets(), kDefaultCsvFile)) {
                    std::cout << "Saved to " << kDefaultCsvFile << "\n";
                } else {
                    std::cout << "Failed to save to " << kDefaultCsvFile << "\n";
                }
                break;
            }
            case 9: {
                std::vector<Monitor> loadedMonitors;
                std::vector<TVSet> loadedTVSets;
                if (CSVStorage::load(loadedMonitors, loadedTVSets, kDefaultCsvFile)) {
                    InventoryService reloaded;
                    for (const auto& m : loadedMonitors) {
                        reloaded.addMonitor(m);
                    }
                    for (const auto& tv : loadedTVSets) {
                        reloaded.addTVSet(tv);
                    }
                    service = std::move(reloaded);
                    std::cout << "Loaded from " << kDefaultCsvFile << "\n";
                } else {
                    std::cout << "Failed to load from " << kDefaultCsvFile << "\n";
                }
                break;
            }
            case 0:
                std::cout << "Goodbye!\n";
                return 0;
            default:
                std::cout << "Invalid choice. Please select 0-9.\n";
                break;
        }
    }

    return 0;
}
