#include "StandardCalculator.h"

StandardCalculator::StandardCalculator() {}

double StandardCalculator::evaluate(const std::string& expr) {
    currentExpression = expr;
    double result = parser.calculate(expr);
    addHistory(expr, result);
    return result;
}

std::string StandardCalculator::getModeName() const {
    return "±ê×¼";
}

std::vector<std::string> StandardCalculator::getSupportedOps() const {
    return {
        "+", "-", "*", "/", "(", ")",
        "%", "1/x", "x?", "¡Ìx",
        "MC", "MR", "M+", "M-", "MS"
    };
}