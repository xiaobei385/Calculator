#include "Token.h"

Token::Token(TokenType t, const std::string& v)
    : type(t), value(v), numericValue(0)
{
}

Token::Token(double num)
    : type(TokenType::NUMBER), value(std::to_string(num)), numericValue(num)
{
}