#ifndef STANDARD_CALCULATOR_H
#define STANDARD_CALCULATOR_H

#include "Calculator.h"
#include "ExpressionParser.h"

class StandardCalculator : public Calculator {
protected:
    ExpressionParser parser;

public:
    StandardCalculator();

    double evaluate(const std::string& expr) override;
    std::string getModeName() const override;
    std::vector<std::string> getSupportedOps() const override;
};

#endif