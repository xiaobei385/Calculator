#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <string>
#include <vector>

struct HistoryRecord {
    std::string expression;
    double result;
    std::string timestamp;
};

class Calculator {
protected:
    double memory;
    std::vector<HistoryRecord> history;
    std::string currentExpression;

public:
    Calculator();
    virtual ~Calculator() = default;

    virtual double evaluate(const std::string& expr) = 0;
    virtual std::string getModeName() const = 0;
    virtual std::vector<std::string> getSupportedOps() const = 0;

    void memoryClear();
    double memoryRecall() const;
    void memoryAdd(double value);
    void memorySubtract(double value);
    void memoryStore(double value);

    void addHistory(const std::string& expr, double result);
    std::vector<HistoryRecord> getHistory() const;
    void clearHistory();

    std::string getCurrentExpression() const;
    void setCurrentExpression(const std::string& expr);
};

#endif