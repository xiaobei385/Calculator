#include "Calculator.h"
#include <ctime>
#include <sstream>
#include <iomanip>

Calculator::Calculator() : memory(0) {}

// ========== 记忆功能 ==========
void Calculator::memoryClear() {
    memory = 0;
}

double Calculator::memoryRecall() const {
    return memory;
}

void Calculator::memoryAdd(double value) {
    memory += value;
}

void Calculator::memorySubtract(double value) {
    memory -= value;
}

void Calculator::memoryStore(double value) {
    memory = value;
}

// ========== 历史记录 ==========
void Calculator::addHistory(const std::string& expr, double result) {
    HistoryRecord record;
    record.expression = expr;
    record.result = result;

    // 获取当前时间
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
    record.timestamp = ss.str();

    history.push_back(record);
}

std::vector<HistoryRecord> Calculator::getHistory() const {
    return history;
}

void Calculator::clearHistory() {
    history.clear();
}

// ========== 表达式管理 ==========
std::string Calculator::getCurrentExpression() const {
    return currentExpression;
}

void Calculator::setCurrentExpression(const std::string& expr) {
    currentExpression = expr;
}