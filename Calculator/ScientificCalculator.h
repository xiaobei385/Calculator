#ifndef SCIENTIFIC_CALCULATOR_H
#define SCIENTIFIC_CALCULATOR_H

#include "StandardCalculator.h"

class ScientificCalculator : public StandardCalculator {
private:
    bool isDegreeMode;

public:
    ScientificCalculator();

    double evaluate(const std::string& expr) override;
    std::string getModeName() const override;
    std::vector<std::string> getSupportedOps() const override;

    void setDegreeMode(bool degree);
    bool getDegreeMode() const;
    double toRadians(double degrees) const;
};

#endif