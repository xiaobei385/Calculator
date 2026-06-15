#ifndef TOKEN_H
#define TOKEN_H
#include <string>

enum class TokenType {
    NUMBER,
    OPERATOR,
    BIT_OP,
    SHIFT_OP,
    FUNCTION,
    LEFT_PAREN,
    RIGHT_PAREN
};

class Token {
public:
    TokenType type;
    std::string value;
    double numericValue;

    Token(TokenType t, const std::string& v);
    Token(double num);
};

#endif