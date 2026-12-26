#include <limits>

#include "InventoryService.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>

#include "CSVStorage.h"

namespace {

std::string toLowerCopy(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return text;
}

}  // namespace

const std::vector<Monitor>& InventoryService::getMonitors() const {
    return monitors;
}

const std::vector<TVSet>& InventoryService::getTVSets() const {
    return tvSets;
}

bool InventoryService::hasMonitorModel(const std::string& model) const {
    const std::string target = toLowerCopy(model);
    return std::any_of(monitors.begin(), monitors.end(), [&](const Monitor& m) {
        return toLowerCopy(m.getModel()) == target;
    });
}

bool InventoryService::hasTVModel(const std::string& model) const {
    const std::string target = toLowerCopy(model);
    return std::any_of(tvSets.begin(), tvSets.end(), [&](const TVSet& tv) {
        return toLowerCopy(tv.getModel()) == target;
    });
}

void InventoryService::addMonitor(const Monitor& monitor) {
    if (hasMonitorModel(monitor.getModel())) {
        throw std::invalid_argument("A monitor with model \"" + monitor.getModel() + "\" already exists.");
    }
    monitors.push_back(monitor);
}

void InventoryService::addTVSet(const TVSet& tv) {
    if (hasTVModel(tv.getModel())) {
        throw std::invalid_argument("A TV with model \"" + tv.getModel() + "\" already exists.");
    }
    tvSets.push_back(tv);
}

bool InventoryService::deleteMonitor(std::size_t index) {
    if (index >= monitors.size()) {
        return false;
    }
    monitors.erase(monitors.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

void InventoryService::adjustMonitorPrice(std::size_t index, int delta) {
    if (index >= monitors.size()) {
        throw std::out_of_range("Monitor index is out of range.");
    }
    if (delta >= 0) {
        monitors[index] += delta;
    } else if (delta == std::numeric_limits<int>::min()) {
        throw std::overflow_error("Discount amount exceeds integer limit.");
    } else {
        monitors[index] -= (-delta);
    }
}

void InventoryService::sortByPriceAsc() {
    std::sort(monitors.begin(), monitors.end());
}

void InventoryService::sortByPriceDesc() {
    std::sort(monitors.begin(), monitors.end(),
              [](const Monitor& a, const Monitor& b) { return a > b; });
}

void InventoryService::sortByAreaAsc() {
    std::sort(monitors.begin(), monitors.end(),
              [](const Monitor& a, const Monitor& b) {
                  return static_cast<int>(a) < static_cast<int>(b);
              });
}

std::vector<std::size_t> InventoryService::searchMonitorsByModel(const std::string& keyword) const {
    std::vector<std::size_t> matches;
    const std::string query = toLowerCopy(keyword);
    if (query.empty()) {
        return matches;
    }
    for (std::size_t i = 0; i < monitors.size(); ++i) {
        if (toLowerCopy(monitors[i].getModel()).find(query) != std::string::npos) {
            matches.push_back(i);
        }
    }
    return matches;
}

bool InventoryService::loadFromCSV(const std::string& filename) {
    return CSVStorage::load(monitors, tvSets, filename);
}

bool InventoryService::saveToCSV(const std::string& filename) const {
    return CSVStorage::save(monitors, tvSets, filename);
}

void InventoryService::seedDefaults() {
    monitors.clear();
    tvSets.clear();
    monitors.emplace_back("Dell UltraSharp U2723QE", 61, 36, 580);
    monitors.emplace_back("LG UltraGear 27GP850", 61, 37, 420);
    monitors.emplace_back("Samsung Odyssey G5", 71, 42, 310);
    monitors.emplace_back("ASUS ProArt PA248QV", 53, 32, 240);
    tvSets.emplace_back("Sony Bravia XR", 122, 71, 1100, 2160);
}
