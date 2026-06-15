#include "CalcUI.h"

int main() {
    try {
        CalcUI calculator;
        calculator.run();
    }
    catch (const std::exception& e) {
        return 1;
    }
    return 0;
}