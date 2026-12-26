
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
        std::cerr << "[FAIL] Wrong exception type: "
                  << testName << "\n";
        ++g_failed;
        return;
    }

    std::cerr << "[FAIL] Expected exception not thrown: "
              << testName << "\n";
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

    require(a < b && b > a,
            "Comparison operators < and >");

    a += 100;

    require(a.getPrice() == 400,
            "operator+= updates price");

    a -= 150;

    require(a.getPrice() == 250,
            "operator-= updates price");

    const std::string text = static_cast<std::string>(a);

    require(text.find("Model A") != std::string::npos &&
            text.find("$250") != std::string::npos,
            "operator std::string() formatting");

    requireThrows<InvalidPriceException>([&] {
        a += -10;
    }, "Negative extra in operator+= throws InvalidPriceException");

    requireThrows<InvalidPriceException>([&] {
        a -= -10;
    }, "Negative extra in operator-= throws InvalidPriceException");

    requireThrows<InvalidPriceException>([&] {
        a -= 9999;
    }, "Discount below zero in operator-= throws InvalidPriceException");
}

void testOverflowProtection() {
    requireThrows<std::overflow_error>([] {
        Monitor m("Huge", 100000, 100000, 500);
    }, "width * height overflow throws std::overflow_error");

    requireThrows<std::overflow_error>([] {
        Monitor m("Expensive", 50, 30,
                  std::numeric_limits<int>::max() - 10);
        m += 100;
    }, "price += delta overflow throws std::overflow_error");

    requireThrows<std::overflow_error>([] {
        InventoryService svc;
        svc.addMonitor(Monitor("Safe", 50, 30, 500));
        svc.adjustMonitorPrice(0, std::numeric_limits<int>::min());
    }, "adjustMonitorPrice(INT_MIN) throws std::overflow_error");
}

void testInventoryServiceAddAndDuplicate() {
    InventoryService svc;

    svc.addMonitor(Monitor("Dell UltraSharp", 60, 35, 500));
    svc.addTVSet(TVSet("Sony Bravia", 120, 70, 1100, 2160));

    require(svc.getMonitors().size() == 1 &&
            svc.getTVSets().size() == 1,
            "InventoryService adds Monitor and TVSet");

    require(svc.hasMonitorModel("dell ultrasharp") &&
            svc.hasTVModel("SONY BRAVIA"),
            "InventoryService model existence is case-insensitive");

    requireThrows<std::invalid_argument>([&] {
        svc.addMonitor(Monitor("dell ultrasharp", 50, 30, 300));
    }, "InventoryService blocks duplicate Monitor model");

    requireThrows<std::invalid_argument>([&] {
        svc.addTVSet(TVSet("SONY BRAVIA", 100, 60, 900, 1080));
    }, "InventoryService blocks duplicate TV model");

    require(!svc.hasMonitorModel("Unknown") &&
            !svc.hasTVModel("Unknown"),
            "InventoryService returns false for unknown models");
}

void testInventoryServiceDelete() {
    InventoryService svc;

    svc.addMonitor(Monitor("Dell", 60, 35, 500));
    svc.addMonitor(Monitor("LG", 60, 36, 400));

    require(svc.deleteMonitor(0) &&
            svc.getMonitors().size() == 1 &&
            svc.getMonitors()[0].getModel() == "LG",
            "InventoryService deletes valid Monitor index");

    require(!svc.deleteMonitor(1) &&
            svc.getMonitors().size() == 1,
            "InventoryService rejects out-of-range delete index");

    require(!svc.deleteMonitor(100),
            "InventoryService rejects large delete index");
}

void testInventoryServicePriceAdjustment() {
    InventoryService svc;

    svc.addMonitor(Monitor("Dell", 60, 35, 500));

    svc.adjustMonitorPrice(0, 100);

    require(svc.getMonitors()[0].getPrice() == 600,
            "InventoryService increases Monitor price");

    svc.adjustMonitorPrice(0, -150);

    require(svc.getMonitors()[0].getPrice() == 450,
            "InventoryService decreases Monitor price");

    requireThrows<std::out_of_range>([&] {
        svc.adjustMonitorPrice(1, 100);
    }, "adjustMonitorPrice rejects invalid index");

    requireThrows<std::out_of_range>([&] {
        svc.adjustMonitorPrice(100, 100);
    }, "adjustMonitorPrice rejects large index");

    requireThrows<std::overflow_error>([&] {
        svc.adjustMonitorPrice(0, std::numeric_limits<int>::min());
    }, "adjustMonitorPrice rejects INT_MIN");

    requireThrows<InvalidPriceException>([&] {
        svc.adjustMonitorPrice(0, -1000);
    }, "adjustMonitorPrice rejects price below zero");
}

void testInventoryServiceSorting() {
    InventoryService svc;

    svc.addMonitor(Monitor("Medium", 50, 30, 300));
    svc.addMonitor(Monitor("Expensive", 60, 40, 700));
    svc.addMonitor(Monitor("Cheap", 40, 20, 100));

    svc.sortByPriceAsc();

    require(svc.getMonitors()[0].getModel() == "Cheap" &&
            svc.getMonitors()[1].getModel() == "Medium" &&
            svc.getMonitors()[2].getModel() == "Expensive",
            "sortByPriceAsc sorts prices ascending");

    svc.sortByPriceDesc();

    require(svc.getMonitors()[0].getModel() == "Expensive" &&
            svc.getMonitors()[1].getModel() == "Medium" &&
            svc.getMonitors()[2].getModel() == "Cheap",
            "sortByPriceDesc sorts prices descending");

    svc.sortByAreaAsc();

    require(svc.getMonitors()[0].getModel() == "Cheap" &&
            svc.getMonitors()[1].getModel() == "Medium" &&
            svc.getMonitors()[2].getModel() == "Expensive",
            "sortByAreaAsc sorts screen areas ascending");
}

void testInventoryServiceSearch() {
    InventoryService svc;

    svc.addMonitor(Monitor("Dell UltraSharp U2723QE", 60, 35, 500));
    svc.addMonitor(Monitor("LG UltraGear 27GP850", 60, 36, 400));
    svc.addMonitor(Monitor("Samsung Odyssey G5", 70, 40, 300));

    const auto matches = svc.searchMonitorsByModel("ULTRA");

    require(matches.size() == 2 &&
            matches[0] == 0 &&
            matches[1] == 1,
            "searchMonitorsByModel supports case-insensitive partial search");

    const auto exactMatch = svc.searchMonitorsByModel("Samsung");

    require(exactMatch.size() == 1 &&
            exactMatch[0] == 2,
            "searchMonitorsByModel returns correct index");

    require(svc.searchMonitorsByModel("").empty(),
            "searchMonitorsByModel returns empty for empty keyword");

    require(svc.searchMonitorsByModel("NotFound").empty(),
            "searchMonitorsByModel returns empty when no match exists");
}

void testInventoryServiceSeedDefaults() {
    InventoryService svc;

    svc.addMonitor(Monitor("Temporary Monitor", 50, 30, 200));
    svc.addTVSet(TVSet("Temporary TV", 100, 60, 800, 1080));

    svc.seedDefaults();

    require(svc.getMonitors().size() == 4 &&
            svc.getTVSets().size() == 1,
            "seedDefaults creates four Monitors and one TV");

    require(svc.hasMonitorModel("Dell UltraSharp U2723QE") &&
            svc.hasTVModel("Sony Bravia XR"),
            "seedDefaults creates expected default models");

    require(!svc.hasMonitorModel("Temporary Monitor") &&
            !svc.hasTVModel("Temporary TV"),
            "seedDefaults clears previous inventory");

    svc.seedDefaults();

    require(svc.getMonitors().size() == 4 &&
            svc.getTVSets().size() == 1,
            "seedDefaults can be called repeatedly");
}

void testInventoryService() {
    testInventoryServiceAddAndDuplicate();
    testInventoryServiceDelete();
    testInventoryServicePriceAdjustment();
    testInventoryServiceSorting();
    testInventoryServiceSearch();
    testInventoryServiceSeedDefaults();
}

void testCSVStorage() {
    namespace fs = std::filesystem;

    const std::string testFile = "test_inventory_tmp.csv";
    const std::string bakFile = testFile + ".bak";

    std::error_code ec;

    fs::remove(testFile, ec);
    fs::remove(bakFile, ec);

    std::vector<Monitor> monitors = {
        Monitor("Pro \"Display\", 27\"", 60, 35, 650)
    };

    std::vector<TVSet> tvSets = {
        TVSet("Sony, XR", 120, 70, 1200, 2160)
    };

    require(CSVStorage::save(monitors, tvSets, testFile),
            "CSVStorage save initial");

    require(CSVStorage::save(monitors, tvSets, testFile),
            "CSVStorage save creates backup");

    require(fs::exists(bakFile),
            "CSVStorage backup file exists");

    const std::string failureFile = "test_backup_failure.csv";
    const std::string failureBackup = failureFile + ".bak";

    fs::remove(failureFile, ec);
    fs::remove_all(failureBackup, ec);

    {
        std::ofstream original(failureFile);

        original << "original content\n";

        require(original.good(),
                "CSVStorage backup failure test creates original file");
    }

    const bool backupDirCreated =
        fs::create_directory(failureBackup, ec);

    require(backupDirCreated && !ec,
            "CSVStorage backup failure test setup");

    if (backupDirCreated && !ec) {
        require(!CSVStorage::save(monitors, tvSets, failureFile),
                "CSVStorage save fails when backup creation fails");

        std::ifstream original(failureFile);
        std::string content;

        std::getline(original, content);

        require(original.good() || original.eof(),
                "CSVStorage original file can be read after backup failure");

        require(content == "original content",
                "CSVStorage preserves original file when backup fails");
    }

    fs::remove(failureFile, ec);
    fs::remove_all(failureBackup, ec);

    std::vector<Monitor> loadedMonitors;
    std::vector<TVSet> loadedTVSets;

    require(CSVStorage::load(
                loadedMonitors,
                loadedTVSets,
                testFile),
            "CSVStorage load valid");

    require(loadedMonitors.size() == 1 &&
            loadedMonitors[0].getModel() == "Pro \"Display\", 27\"" &&
            loadedTVSets.size() == 1 &&
            loadedTVSets[0].getModel() == "Sony, XR",
            "CSVStorage round-trip escaping");

    {
        std::ofstream bad(testFile, std::ios::app);

        bad << "Monitor,\"Unterminated,10,10,100,0\n";
        bad << "Monitor,BadNum,10abc,10,100,0\n";
        bad << "Monitor,\"Dell\"garbage,10,10,100,0\n";
    }

    require(CSVStorage::load(
                loadedMonitors,
                loadedTVSets,
                testFile) &&
            loadedMonitors.size() == 1,
            "CSVStorage skips malformed quote and numeric rows");

    {
        std::ofstream badHeader(testFile);

        badHeader << "wrong,header,columns\n";
    }

    require(!CSVStorage::load(
                loadedMonitors,
                loadedTVSets,
                testFile) &&
            loadedMonitors.size() == 1,
            "CSVStorage invalid header preserves existing data");

    fs::remove(testFile, ec);
    fs::remove(bakFile, ec);
}

void testInventoryServiceCSV() {
    namespace fs = std::filesystem;

    const std::string filename = "test_inventory_service.csv";
    const std::string backup = filename + ".bak";

    std::error_code ec;

    fs::remove(filename, ec);
    fs::remove(backup, ec);

    InventoryService source;

    source.addMonitor(Monitor("Service Dell", 60, 35, 500));
    source.addTVSet(TVSet("Service Sony", 120, 70, 1100, 2160));

    require(source.saveToCSV(filename),
            "InventoryService saves inventory to CSV");

    InventoryService loaded;

    require(loaded.loadFromCSV(filename),
            "InventoryService loads inventory from CSV");

    require(loaded.getMonitors().size() == 1 &&
            loaded.getTVSets().size() == 1 &&
            loaded.getMonitors()[0].getModel() == "Service Dell" &&
            loaded.getTVSets()[0].getModel() == "Service Sony",
            "InventoryService CSV round-trip");

    fs::remove(filename, ec);
    fs::remove(backup, ec);
}

} // namespace

int main() {
    std::cout << "=== Running ScreenVault Unit Tests ===\n";

    testMonitorConstructor();
    testTVSetConstructorAndInheritance();
    testExceptions();
    testOperators();
    testOverflowProtection();
    testInventoryService();
    testCSVStorage();
    testInventoryServiceCSV();

    if (g_failed > 0) {
        std::cerr << "=== " << g_failed
                  << " TEST(S) FAILED ===\n";

        return EXIT_FAILURE;
    }

    std::cout << "=== ALL TESTS PASSED ===\n";

    return EXIT_SUCCESS;
}
