#ifndef PROGRAMMER_CALCULATOR_H
#define PROGRAMMER_CALCULATOR_H

#include "Calculator.h"
#include <cstdint>
#include <string>

enum class NumberBase { HEX, DEC, OCT, BIN };
enum class BitWidth { BYTE, WORD, DWORD, QWORD };

class ProgrammerCalculator : public Calculator {
private:
    NumberBase currentBase;
    BitWidth bitWidth;
    int64_t currentValue;

public:
    ProgrammerCalculator();

    // 重写
    double evaluate(const std::string& expr) override;
    std::string getModeName() const override;
    std::vector<std::string> getSupportedOps() const override;

    // 进制转换
    std::string toHex(int64_t value) const;
    std::string toDec(int64_t value) const;
    std::string toOct(int64_t value) const;
    std::string toBin(int64_t value) const;

    // 位运算
    int64_t bitwiseAnd(int64_t a, int64_t b) const;
    int64_t bitwiseOr(int64_t a, int64_t b) const;
    int64_t bitwiseNot(int64_t a) const;
    int64_t bitwiseXor(int64_t a, int64_t b) const;
    int64_t shiftLeft(int64_t a, int bits) const;
    int64_t shiftRight(int64_t a, int bits) const;

    // 设置
    void setBase(NumberBase base);
    void setBitWidth(BitWidth width);
    NumberBase getBase() const;
    BitWidth getBitWidth() const;
};

#endif
