#ifndef CSV_STORAGE_H
#define CSV_STORAGE_H

#include <string>
#include <vector>

#include "Monitor.h"
#include "TVSet.h"

class CSVStorage {
public:
    static bool save(const std::vector<Monitor>& monitors,
                     const std::vector<TVSet>& tvSets,
                     const std::string& filename);

    static bool load(std::vector<Monitor>& monitors,
                     std::vector<TVSet>& tvSets,
                     const std::string& filename);
};

#endif
