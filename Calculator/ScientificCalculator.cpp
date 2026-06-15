#include "ScientificCalculator.h"
#include "StandardCalculator.h"

ScientificCalculator::ScientificCalculator() : isDegreeMode(true) {}

double ScientificCalculator::evaluate(const std::string& expr) {
    currentExpression = expr;
    StandardCalculator stdCalc;
    return stdCalc.evaluate(expr);
}

std::string ScientificCalculator::getModeName() const {
    return "科学";
}

std::vector<std::string> ScientificCalculator::getSupportedOps() const {
    return {
        "+", "-", "*", "/", "(", ")",
        "%", "1/x", "x^2", "sqrt(x)",
        "sin", "cos", "tan",
        "pi", "e",
        "x^y", "10^x", "log", "ln",
        "n!", "abs(x)", "mod",
        "MC", "MR", "M+", "M-", "MS",
        "DEG", "RAD"
    };
}

void ScientificCalculator::setDegreeMode(bool degree) {
    isDegreeMode = degree;
}

bool ScientificCalculator::getDegreeMode() const {
    return isDegreeMode;
}

double ScientificCalculator::toRadians(double degrees) const {
    return degrees * 3.14159265358979323846 / 180.0;
}