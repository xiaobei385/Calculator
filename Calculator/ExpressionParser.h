#ifndef EXPRESSION_PARSER_H
#define EXPRESSION_PARSER_H
#include <string>
#include <vector>
#include <stack>
#include "Token.h"

class ExpressionParser {
public:
    std::vector<Token> tokenize(const std::string& expr);
    std::vector<Token> infixToPostfix(const std::vector<Token>& tokens);
    double evaluatePostfix(const std::vector<Token>& postfix);
    double calculate(const std::string& expression);

private:
    bool isOperator(char c);
    bool isBitOp(const std::string& s);
    bool isShiftOp(const std::string& s);
    bool isFunction(const std::string& s);
    int precedence(const std::string& op);
    bool isLeftAssociative(const std::string& op);
};

#endif