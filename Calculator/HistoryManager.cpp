#include "HistoryManager.h"
#include <sstream>
#include <iomanip>

HistoryManager::HistoryManager(const std::string& fname) : filename(fname) {}

void HistoryManager::load() {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        if (p1 != std::string::npos && p2 != std::string::npos) {
            HistoryRecord rec;
            rec.timestamp = line.substr(0, p1);
            rec.expression = line.substr(p1 + 1, p2 - p1 - 1);
            rec.result = std::stod(line.substr(p2 + 1));
            records.push_back(rec);
        }
    }
}

void HistoryManager::save() {
    std::ofstream file(filename);
    for (const auto& rec : records) {
        file << rec.timestamp << "|" << rec.expression << "|" << rec.result << "\n";
    }
}

void HistoryManager::addRecord(const std::string& expr, double result) {
    HistoryRecord rec;
    rec.expression = expr;
    rec.result = result;

    time_t now = time(nullptr);
    tm ltm;
    localtime_s(&ltm, &now);

    std::stringstream ss;
    ss << std::setfill('0')
        << std::setw(4) << (1900 + ltm.tm_year) << "-"
        << std::setw(2) << (1 + ltm.tm_mon) << "-"
        << std::setw(2) << ltm.tm_mday << " "
        << std::setw(2) << ltm.tm_hour << ":"
        << std::setw(2) << ltm.tm_min << ":"
        << std::setw(2) << ltm.tm_sec;
    rec.timestamp = ss.str();

    records.push_back(rec);
    save();
}

std::vector<HistoryRecord> HistoryManager::getRecords() const {
    return records;
}

void HistoryManager::clear() {
    records.clear();
    save();
}