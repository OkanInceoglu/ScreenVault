#include "CSVStorage.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr const char* kExpectedHeader = "type,model,width,height,price,resolution";

std::string trim(const std::string& text) {
    const auto start = std::find_if_not(text.begin(), text.end(), [](unsigned char ch) {
        return std::isspace(ch);
    });
    const auto end = std::find_if_not(text.rbegin(), text.rend(), [](unsigned char ch) {
        return std::isspace(ch);
    }).base();
    return (start < end) ? std::string(start, end) : std::string{};
}

std::string escapeCsv(const std::string& field) {
    if (field.find_first_of(",\"\n\r") == std::string::npos) {
        return field;
    }
    std::string escaped = "\"";
    for (char ch : field) {
        if (ch == '"') {
            escaped += "\"\"";
        } else {
            escaped += ch;
        }
    }
    escaped += '"';
    return escaped;
}

bool parseCsvLine(const std::string& line, std::vector<std::string>& fields) {
    fields.clear();
    std::string current;
    bool inQuotes = false;
    bool fieldStartedQuoted = false;
    bool fieldClosedQuote = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        const char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    current += '"';
                    ++i;
                } else {
                    inQuotes = false;
                    fieldClosedQuote = true;
                }
            } else {
                current += ch;
            }
        } else {
            if (ch == ',') {
                fields.push_back(current);
                current.clear();
                fieldStartedQuoted = false;
                fieldClosedQuote = false;
            } else if (ch == '"') {
                if (!current.empty() || fieldStartedQuoted) {
                    return false;  // Unexpected quote inside unquoted field
                }
                inQuotes = true;
                fieldStartedQuoted = true;
            } else {
                if (fieldClosedQuote) {
                    return false;  // Unexpected character after closing quote
                }
                current += ch;
            }
        }
    }

    if (inQuotes) {
        return false;  // Unterminated quote
    }

    fields.push_back(current);
    return true;
}

bool parseIntStrict(const std::string& raw, int& out) {
    const std::string text = trim(raw);
    if (text.empty()) {
        return false;
    }
    try {
        std::size_t pos = 0;
        const int value = std::stoi(text, &pos);
        if (pos != text.size()) {
            return false;  // Trailing garbage like "120abc"
        }
        out = value;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

}  // namespace

bool CSVStorage::save(const std::vector<Monitor>& monitors,
                      const std::vector<TVSet>& tvSets,
                      const std::string& filename) {
    namespace fs = std::filesystem;

    // Automatic backup before overwriting existing file
    std::error_code ec;
    if (fs::exists(filename, ec)) {
        if (ec) {
            std::cerr << "[CSVStorage] Failed to check existing file '" << filename
                      << "': " << ec.message() << "\n";
            return false;
        }
        fs::copy_file(filename, filename + ".bak", fs::copy_options::overwrite_existing, ec);
        if (ec) {
            std::cerr << "[CSVStorage] Failed to create backup '" << filename
                      << ".bak': " << ec.message() << "\n";
            return false;
        }
    }

    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "[CSVStorage] Failed to open '" << filename << "' for writing.\n";
        return false;
    }

    out << kExpectedHeader << "\n";
    for (const auto& m : monitors) {
        out << "Monitor,"
            << escapeCsv(m.getModel()) << ","
            << m.getWidth() << ","
            << m.getHeight() << ","
            << m.getPrice() << ",0\n";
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
        std::cerr << "[CSVStorage] Write error occurred while saving '" << filename << "'.\n";
        return false;
    }
    return true;
}

bool CSVStorage::load(std::vector<Monitor>& monitors,
                      std::vector<TVSet>& tvSets,
                      const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }

    std::string line;
    if (!std::getline(in, line)) {
        std::cerr << "[CSVStorage] File '" << filename << "' is empty.\n";
        return false;
    }

    if (trim(line) != kExpectedHeader) {
        std::cerr << "[CSVStorage] Invalid CSV header in '" << filename
                  << "'. Expected: " << kExpectedHeader << "\n";
        return false;
    }

    // Load into temporary containers to avoid wiping existing data on failure
    std::vector<Monitor> loadedMonitors;
    std::vector<TVSet> loadedTVSets;
    std::vector<std::string> fields;
    std::size_t lineNumber = 1;

    while (std::getline(in, line)) {
        ++lineNumber;
        if (trim(line).empty()) {
            continue;
        }
        if (!parseCsvLine(line, fields)) {
            std::cerr << "[CSVStorage] Warning: malformed quotes on line " << lineNumber
                      << ", skipping.\n";
            continue;
        }
        if (fields.size() != 6) {
            std::cerr << "[CSVStorage] Warning: expected 6 columns on line " << lineNumber
                      << " (got " << fields.size() << "), skipping.\n";
            continue;
        }

        int width = 0, height = 0, price = 0, resolution = 0;
        if (!parseIntStrict(fields[2], width) ||
            !parseIntStrict(fields[3], height) ||
            !parseIntStrict(fields[4], price) ||
            !parseIntStrict(fields[5], resolution)) {
            std::cerr << "[CSVStorage] Warning: invalid numeric field on line " << lineNumber
                      << ", skipping.\n";
            continue;
        }

        try {
            const std::string type = trim(fields[0]);
            const std::string model = trim(fields[1]);

            if (type == "Monitor") {
                loadedMonitors.emplace_back(model, width, height, price);
            } else if (type == "TV") {
                loadedTVSets.emplace_back(model, width, height, price, resolution);
            } else {
                std::cerr << "[CSVStorage] Warning: unknown type '" << type
                          << "' on line " << lineNumber << ", skipping.\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "[CSVStorage] Warning: invalid record on line " << lineNumber
                      << " (" << e.what() << "), skipping.\n";
        }
    }

    monitors = std::move(loadedMonitors);
    tvSets = std::move(loadedTVSets);
    return true;
}
