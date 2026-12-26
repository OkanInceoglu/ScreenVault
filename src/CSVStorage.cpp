#include "CSVStorage.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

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

std::vector<std::string> parseCsvLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    bool inQuotes = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        const char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    current += '"';
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                current += ch;
            }
        } else {
            if (ch == '"') {
                inQuotes = true;
            } else if (ch == ',') {
                fields.push_back(current);
                current.clear();
            } else {
                current += ch;
            }
        }
    }
    fields.push_back(current);
    return fields;
}

}  // namespace

bool CSVStorage::save(const std::vector<Monitor>& monitors,
                      const std::vector<TVSet>& tvSets,
                      const std::string& filename) {
    namespace fs = std::filesystem;

    // Automatic backup before overwriting existing file
    std::error_code ec;
    if (fs::exists(filename, ec)) {
        fs::copy_file(filename, filename + ".bak", fs::copy_options::overwrite_existing, ec);
    }

    std::ofstream out(filename);
    if (!out.is_open()) {
        return false;
    }

    out << "type,model,width,height,price,resolution\n";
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
        return false;
    }

    monitors.clear();
    tvSets.clear();

    while (std::getline(in, line)) {
        if (trim(line).empty()) {
            continue;
        }
        const auto fields = parseCsvLine(line);
        if (fields.size() < 6) {
            continue;  // Skip malformed rows safely
        }

        try {
            const std::string type = trim(fields[0]);
            const std::string model = trim(fields[1]);
            const int width = std::stoi(trim(fields[2]));
            const int height = std::stoi(trim(fields[3]));
            const int price = std::stoi(trim(fields[4]));
            const int resolution = std::stoi(trim(fields[5]));

            if (type == "Monitor") {
                monitors.emplace_back(model, width, height, price);
            } else if (type == "TV") {
                tvSets.emplace_back(model, width, height, price, resolution);
            }
        } catch (const std::exception&) {
            // Skip invalid/corrupted rows safely
        }
    }
    return true;
}
