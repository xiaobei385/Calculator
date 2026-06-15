#include "ProgrammerCalculator.h"
#include "StandardCalculator.h"
#include <sstream>
#include <iomanip>

ProgrammerCalculator::ProgrammerCalculator()
    : currentBase(NumberBase::DEC), bitWidth(BitWidth::QWORD), currentValue(0)
{
}

double ProgrammerCalculator::evaluate(const std::string& expr) {
    currentExpression = expr;
    StandardCalculator stdCalc;
    double result = stdCalc.evaluate(expr);
    currentValue = static_cast<int64_t>(result);
    return result;
}

std::string ProgrammerCalculator::getModeName() const {
    return "≥Ã–Ú‘±";
}

std::vector<std::string> ProgrammerCalculator::getSupportedOps() const {
    return {
        "AND", "OR", "NOT", "XOR",
        "<<", ">>",
        "HEX", "DEC", "OCT", "BIN",
        "BYTE", "WORD", "DWORD", "QWORD",
        "A", "B", "C", "D", "E", "F"
    };
}

std::string ProgrammerCalculator::toHex(int64_t value) const {
    std::stringstream ss;
    ss << "0x" << std::uppercase << std::hex << value;
    return ss.str();
}

std::string ProgrammerCalculator::toDec(int64_t value) const {
    return std::to_string(value);
}

std::string ProgrammerCalculator::toOct(int64_t value) const {
    std::stringstream ss;
    ss << "0" << std::oct << value;
    return ss.str();
}

std::string ProgrammerCalculator::toBin(int64_t value) const {
    if (value == 0) return "0";
    std::string result;
    int64_t v = value;
    while (v > 0) {
        result = std::to_string(v & 1) + result;
        v >>= 1;
    }
    return result;
}

int64_t ProgrammerCalculator::bitwiseAnd(int64_t a, int64_t b) const {
    return a & b;
}

int64_t ProgrammerCalculator::bitwiseOr(int64_t a, int64_t b) const {
    return a | b;
}

int64_t ProgrammerCalculator::bitwiseNot(int64_t a) const {
    return ~a;
}

int64_t ProgrammerCalculator::bitwiseXor(int64_t a, int64_t b) const {
    return a ^ b;
}

int64_t ProgrammerCalculator::shiftLeft(int64_t a, int bits) const {
    return a << bits;
}

int64_t ProgrammerCalculator::shiftRight(int64_t a, int bits) const {
    return a >> bits;
}

void ProgrammerCalculator::setBase(NumberBase base) {
    currentBase = base;
}

void ProgrammerCalculator::setBitWidth(BitWidth width) {
    bitWidth = width;
}

NumberBase ProgrammerCalculator::getBase() const {
    return currentBase;
}

BitWidth ProgrammerCalculator::getBitWidth() const {
    return bitWidth;
}