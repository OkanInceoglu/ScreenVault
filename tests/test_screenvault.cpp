#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

#include "../src/CSVStorage.h"
#include "../src/Exceptions.h"
#include "../src/InventoryService.h"
#include "../src/Monitor.h"
#include "../src/TVSet.h"

namespace {

int g_failed = 0;

void require(bool condition, const std::string& testName) {
    if (!condition) {
        std::cerr << "[FAIL] " << testName << "\n";
        ++g_failed;
    } else {
        std::cout << "[PASS] " << testName << "\n";
    }
}

template <typename ExceptionType, typename Func>
void requireThrows(Func&& func, const std::string& testName) {
    try {
        func();
    } catch (const ExceptionType&) {
        std::cout << "[PASS] " << testName << "\n";
        return;
    } catch (...) {
        std::cerr << "[FAIL] Wrong exception type: " << testName << "\n";
        ++g_failed;
        return;
    }
    std::cerr << "[FAIL] Expected exception not thrown: " << testName << "\n";
    ++g_failed;
}

void testMonitorConstructor() {
    Monitor m("Dell U2723QE", 60, 35, 500);
    require(m.getModel() == "Dell U2723QE" &&
            m.getWidth() == 60 &&
            m.getHeight() == 35 &&
            m.getPrice() == 500 &&
            static_cast<int>(m) == 2100,
            "Monitor constructor & getters");
}

void testTVSetConstructorAndInheritance() {
    TVSet tv("Sony Bravia", 120, 70, 1100, 2160);
    const Monitor& baseRef = tv;
    require(tv.getModel() == "Sony Bravia" &&
            tv.getVerticalResolution() == 2160 &&
            static_cast<int>(baseRef) == 8400,
            "TVSet constructor & inheritance");
}

void testExceptions() {
    requireThrows<InvalidModelNameException>([] {
        Monitor m("", 50, 30, 200);
    }, "Empty model name throws InvalidModelNameException");

    requireThrows<InvalidDimensionException>([] {
        Monitor m("Test", -10, 30, 200);
    }, "Negative width throws InvalidDimensionException");

    requireThrows<InvalidDimensionException>([] {
        Monitor m("Test", 50, -5, 200);
    }, "Negative height throws InvalidDimensionException");

    requireThrows<InvalidPriceException>([] {
        Monitor m("Test", 50, 30, -100);
    }, "Negative price throws InvalidPriceException");

    requireThrows<InvalidDimensionException>([] {
        TVSet tv("Test TV", 100, 60, 800, -1080);
    }, "Negative TV resolution throws InvalidDimensionException");
}

void testOperators() {
    Monitor a("Model A", 50, 30, 300);
    Monitor b("Model B", 60, 40, 500);
    require(a < b && b > a, "Comparison operators < and >");

    a += 100;
    require(a.getPrice() == 400, "operator+= updates price");

    a -= 150;
    require(a.getPrice() == 250, "operator-= updates price");

    const std::string text = static_cast<std::string>(a);
    require(text.find("Model A") != std::string::npos &&
            text.find("$250") != std::string::npos,
            "operator std::string() formatting");

    requireThrows<InvalidPriceException>([&] { a += -10; },
        "Negative extra in operator+= throws InvalidPriceException");
    requireThrows<InvalidPriceException>([&] { a -= -10; },
        "Negative extra in operator-= throws InvalidPriceException");
    requireThrows<InvalidPriceException>([&] { a -= 9999; },
        "Discount below zero in operator-= throws InvalidPriceException");
}

void testOverflowProtection() {
    requireThrows<std::overflow_error>([] {
        Monitor m("Huge", 100000, 100000, 500);
    }, "width * height overflow throws std::overflow_error");

    requireThrows<std::overflow_error>([] {
        Monitor m("Expensive", 50, 30, std::numeric_limits<int>::max() - 10);
        m += 100;
    }, "price += delta overflow throws std::overflow_error");

    requireThrows<std::overflow_error>([] {
        InventoryService svc;
        svc.addMonitor(Monitor("Safe", 50, 30, 500));
        svc.adjustMonitorPrice(0, std::numeric_limits<int>::min());
    }, "adjustMonitorPrice(INT_MIN) throws std::overflow_error");
}

void testInventoryService() {
    InventoryService svc;
    svc.addMonitor(Monitor("Dell UltraSharp", 60, 35, 500));
    svc.addMonitor(Monitor("LG UltraGear", 60, 36, 400));

    requireThrows<std::invalid_argument>([&] {
        svc.addMonitor(Monitor("dell ultrasharp", 50, 30, 300));
    }, "InventoryService blocks duplicate model (case-insensitive)");

    const auto matches = svc.searchMonitorsByModel("ULTRA");
    require(matches.size() == 2, "InventoryService case-insensitive search");

    svc.adjustMonitorPrice(0, -100);
    require(svc.getMonitors()[0].getPrice() == 400, "InventoryService adjustMonitorPrice");

    require(svc.deleteMonitor(1) && svc.getMonitors().size() == 1,
            "InventoryService deleteMonitor");
}

void testCSVStorage() {
    namespace fs = std::filesystem;
    const std::string testFile = "test_inventory_tmp.csv";
    const std::string bakFile = testFile + ".bak";

    std::error_code ec;
    fs::remove(testFile, ec);
    fs::remove(bakFile, ec);

    std::vector<Monitor> monitors = {Monitor("Pro \"Display\", 27\"", 60, 35, 650)};
    std::vector<TVSet> tvSets = {TVSet("Sony, XR", 120, 70, 1200, 2160)};

    require(CSVStorage::save(monitors, tvSets, testFile), "CSVStorage save initial");
    require(CSVStorage::save(monitors, tvSets, testFile), "CSVStorage save creates backup");
    require(fs::exists(bakFile), "CSVStorage backup file exists");

    std::vector<Monitor> loadedMonitors;
    std::vector<TVSet> loadedTVSets;
    require(CSVStorage::load(loadedMonitors, loadedTVSets, testFile), "CSVStorage load valid");
    require(loadedMonitors.size() == 1 &&
            loadedMonitors[0].getModel() == "Pro \"Display\", 27\"" &&
            loadedTVSets.size() == 1 &&
            loadedTVSets[0].getModel() == "Sony, XR",
            "CSVStorage round-trip escaping");

    // Append malformed rows (bad quotes & trailing garbage in number)
    {
        std::ofstream bad(testFile, std::ios::app);
        bad << "Monitor,\"Unterminated,10,10,100,0\n";
        bad << "Monitor,BadNum,10abc,10,100,0\n";
    }
    require(CSVStorage::load(loadedMonitors, loadedTVSets, testFile) &&
            loadedMonitors.size() == 1,
            "CSVStorage skips malformed quote and trailing numeric garbage rows");

    // Invalid header must fail WITHOUT wiping existing vectors
    {
        std::ofstream badHeader(testFile);
        badHeader << "wrong,header,columns\n";
    }
    require(!CSVStorage::load(loadedMonitors, loadedTVSets, testFile) &&
            loadedMonitors.size() == 1,
            "CSVStorage invalid header preserves existing data");

    fs::remove(testFile, ec);
    fs::remove(bakFile, ec);
}

}  // namespace

int main() {
    std::cout << "=== Running ScreenVault Unit Tests ===\n";
    testMonitorConstructor();
    testTVSetConstructorAndInheritance();
    testExceptions();
    testOperators();
    testOverflowProtection();
    testInventoryService();
    testCSVStorage();

    if (g_failed > 0) {
        std::cerr << "=== " << g_failed << " TEST(S) FAILED ===\n";
        return EXIT_FAILURE;
    }
    std::cout << "=== ALL TESTS PASSED ===\n";
    return EXIT_SUCCESS;
}
