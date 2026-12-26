#ifndef INVENTORY_SERVICE_H
#define INVENTORY_SERVICE_H

#include <cstddef>
#include <string>
#include <vector>

#include "Monitor.h"
#include "TVSet.h"

class InventoryService {
private:
    std::vector<Monitor> monitors;
    std::vector<TVSet> tvSets;

public:
    const std::vector<Monitor>& getMonitors() const;
    const std::vector<TVSet>& getTVSets() const;

    bool hasMonitorModel(const std::string& model) const;
    bool hasTVModel(const std::string& model) const;

    void addMonitor(const Monitor& monitor);
    void addTVSet(const TVSet& tv);

    bool deleteMonitor(std::size_t index);
    void adjustMonitorPrice(std::size_t index, int delta);

    void sortByPriceAsc();
    void sortByPriceDesc();
    void sortByAreaAsc();

    std::vector<std::size_t> searchMonitorsByModel(const std::string& keyword) const;

    bool loadFromCSV(const std::string& filename);
    bool saveToCSV(const std::string& filename) const;
    void seedDefaults();
};

#endif
