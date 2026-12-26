
#include "CSVStorage.h"

#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

namespace {

constexpr const char* kExpectedHeader =
    "type,model,width,height,price,resolution";

std::string trim(const std::string& value) {
    const auto start = value.find_first_not_of(" \t\r\n");

    if (start == std::string::npos) {
        return "";
    }

    const auto end = value.find_last_not_of(" \t\r\n");

    return value.substr(start, end - start + 1);
}

std::string escapeCsv(const std::string& value) {
    std::string result = "\"";

    for (char c : value) {
        if (c == '"') {
            result += "\"\"";
        } else {
            result += c;
        }
    }

    result += "\"";
    return result;
}

bool parseCsvLine(const std::string& line,
                  std::vector<std::string>& fields) {
    fields.clear();

    std::string field;
    bool insideQuotes = false;
    bool quoteClosed = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        const char c = line[i];

        if (insideQuotes) {
            if (c == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    field += '"';
                    ++i;
                } else {
                    insideQuotes = false;
                    quoteClosed = true;
                }
            } else {
                field += c;
            }
        } else {
            if (c == ',') {
                fields.push_back(field);
                field.clear();
                quoteClosed = false;
            } else if (c == '"') {
                if (!field.empty() || quoteClosed) {
                    return false;
                }

                insideQuotes = true;
            } else {
                if (quoteClosed) {
                    return false;
                }

                field += c;
            }
        }
    }

    if (insideQuotes) {
        return false;
    }

    fields.push_back(field);
    return true;
}

bool parseIntStrict(const std::string& value, int& result) {
    try {
        const std::string cleaned = trim(value);

        if (cleaned.empty()) {
            return false;
        }

        std::size_t processed = 0;
        const int parsed = std::stoi(cleaned, &processed);

        if (processed != cleaned.size()) {
            return false;
        }

        result = parsed;
        return true;
    } catch (...) {
        return false;
    }
}

} // namespace

bool CSVStorage::save(const std::vector<Monitor>& monitors,
                      const std::vector<TVSet>& tvSets,
                      const std::string& filename) {
    namespace fs = std::filesystem;

    std::error_code ec;

    const bool fileExists = fs::exists(filename, ec);

    if (ec) {
        std::cerr << "[CSVStorage] Failed to check existing file '"
                  << filename << "': " << ec.message() << "\n";
        return false;
    }

    if (fileExists) {
        fs::copy_file(
            filename,
            filename + ".bak",
            fs::copy_options::overwrite_existing,
            ec
        );

        if (ec) {
            std::cerr << "[CSVStorage] Failed to create backup '"
                      << filename << ".bak': " << ec.message() << "\n";
            return false;
        }
    }

    std::ofstream out(filename);

    if (!out.is_open()) {
        std::cerr << "[CSVStorage] Failed to open '"
                  << filename << "' for writing.\n";
        return false;
    }

    out << kExpectedHeader << "\n";

    for (const auto& monitor : monitors) {
        out << "Monitor,"
            << escapeCsv(monitor.getModel()) << ","
            << monitor.getWidth() << ","
            << monitor.getHeight() << ","
            << monitor.getPrice() << ",0\n";
    }

    for (const auto& tv : tvSets) {
        out << "TV,"
            << escapeCsv(tv.getModel()) << ","
            << tv.getWidth() << ","
            << tv.getHeight() << ","
            << tv.getPrice() << ","
            << tv.getVerticalResolution() << "\n";
    }

    out.flush();

    if (!out.good()) {
        std::cerr << "[CSVStorage] Write error occurred while saving '"
                  << filename << "'.\n";
        return false;
    }

    return true;
}

bool CSVStorage::load(std::vector<Monitor>& monitors,
                      std::vector<TVSet>& tvSets,
                      const std::string& filename) {
    std::ifstream in(filename);

    if (!in.is_open()) {
        std::cerr << "[CSVStorage] Failed to open '"
                  << filename << "' for reading.\n";
        return false;
    }

    std::string line;

    if (!std::getline(in, line)) {
        std::cerr << "[CSVStorage] CSV file is empty.\n";
        return false;
    }

    if (trim(line) != kExpectedHeader) {
        std::cerr << "[CSVStorage] Invalid CSV header.\n";
        return false;
    }

    std::vector<Monitor> loadedMonitors;
    std::vector<TVSet> loadedTVSets;

    std::size_t lineNumber = 1;

    while (std::getline(in, line)) {
        ++lineNumber;

        if (trim(line).empty()) {
            continue;
        }

        std::vector<std::string> fields;

        if (!parseCsvLine(line, fields)) {
            std::cerr << "[CSVStorage] Malformed CSV quotes at line "
                      << lineNumber << ". Skipping row.\n";
            continue;
        }

        if (fields.size() != 6) {
            std::cerr << "[CSVStorage] Invalid column count at line "
                      << lineNumber << ". Skipping row.\n";
            continue;
        }

        const std::string type = trim(fields[0]);
        const std::string model = trim(fields[1]);

        int width = 0;
        int height = 0;
        int price = 0;
        int resolution = 0;

        if (!parseIntStrict(fields[2], width) ||
            !parseIntStrict(fields[3], height) ||
            !parseIntStrict(fields[4], price) ||
            !parseIntStrict(fields[5], resolution)) {
            std::cerr << "[CSVStorage] Invalid numeric value at line "
                      << lineNumber << ". Skipping row.\n";
            continue;
        }

        if (width <= 0 || height <= 0 || price < 0) {
            std::cerr << "[CSVStorage] Invalid data values at line "
                      << lineNumber << ". Skipping row.\n";
            continue;
        }

        try {
            if (type == "Monitor") {
                loadedMonitors.emplace_back(
                    model,
                    width,
                    height,
                    price
                );
            } else if (type == "TV") {
                if (resolution <= 0) {
                    std::cerr << "[CSVStorage] Invalid TV resolution at line "
                              << lineNumber << ". Skipping row.\n";
                    continue;
                }

                loadedTVSets.emplace_back(
                    model,
                    width,
                    height,
                    price,
                    resolution
                );
            } else {
                std::cerr << "[CSVStorage] Unknown device type at line "
                          << lineNumber << ". Skipping row.\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "[CSVStorage] Failed to create device at line "
                      << lineNumber << ": " << e.what() << "\n";
        }
    }

    if (in.bad()) {
        std::cerr << "[CSVStorage] Read error occurred while loading '"
                  << filename << "'. Existing data was preserved.\n";
        return false;
    }

    monitors = std::move(loadedMonitors);
    tvSets = std::move(loadedTVSets);

    return true;
}
