#ifndef HISTORY_MANAGER_H
#define HISTORY_MANAGER_H

#include <string>
#include <vector>
#include <fstream>
#include <ctime>

struct HistoryRecord {
    std::string expression;
    double result;
    std::string timestamp;
};

class HistoryManager {
private:
    std::string filename;
    std::vector<HistoryRecord> records;

public:
    HistoryManager(const std::string& fname = "history.txt");

    void load();
    void save();
    void addRecord(const std::string& expr, double result);
    std::vector<HistoryRecord> getRecords() const;
    void clear();
};

#endif