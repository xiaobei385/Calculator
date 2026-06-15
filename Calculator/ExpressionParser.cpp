#include "ExpressionParser.h"
#include <cctype>
#include <cmath>
#include <stdexcept>
#include <cstdint>

bool ExpressionParser::isOperator(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^';
}

bool ExpressionParser::isBitOp(const std::string& s)
{
    return s == "AND" || s == "OR" || s == "XOR" || s == "NOT";
}

bool ExpressionParser::isShiftOp(const std::string& s)
{
    return s == "<<" || s == ">>";
}

bool ExpressionParser::isFunction(const std::string& s)
{
    return s == "sin" || s == "cos" || s == "tan" ||
        s == "log" || s == "ln" || s == "sqrt" ||
        s == "abs" || s == "fact";
}

int ExpressionParser::precedence(const std::string& op)
{
    if (op == "NOT")     return 5;
    if (isBitOp(op))     return 0;
    if (isShiftOp(op))   return 1;
    if (op == "+" || op == "-") return 2;
    if (op == "*" || op == "/" || op == "%") return 3;
    if (op == "^") return 4;
    return 0;
}

bool ExpressionParser::isLeftAssociative(const std::string& op)
{
    return op != "^";
}

std::vector<Token> ExpressionParser::tokenize(const std::string& expr)
{
    std::vector<Token> tokens;
    std::string current;
    size_t i = 0;
    size_t len = expr.length();

    while (i < len)
    {
        char c = expr[i];
        if (std::isspace(static_cast<unsigned char>(c)))
        {
            i++;
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(c)) || c == '.')
        {
            current.clear();
            while (i < len && (std::isdigit(static_cast<unsigned char>(expr[i])) || expr[i] == '.'))
            {
                current += expr[i++];
            }
            tokens.emplace_back(std::stod(current));
            continue;
        }

        if (std::isalpha(static_cast<unsigned char>(c)))
        {
            current.clear();
            while (i < len && std::isalpha(static_cast<unsigned char>(expr[i])))
            {
                current += expr[i++];
            }
            if (isBitOp(current))
            {
                tokens.emplace_back(TokenType::BIT_OP, current);
            }
            else if (isFunction(current))
            {
                tokens.emplace_back(TokenType::FUNCTION, current);
            }
            continue;
        }

        if (c == '<' && (i + 1 < len) && expr[i + 1] == '<')
        {
            tokens.emplace_back(TokenType::SHIFT_OP, "<<");
            i += 2;
            continue;
        }
        if (c == '>' && (i + 1 < len) && expr[i + 1] == '>')
        {
            tokens.emplace_back(TokenType::SHIFT_OP, ">>");
            i += 2;
            continue;
        }

        if (isOperator(c))
        {
            tokens.emplace_back(TokenType::OPERATOR, std::string(1, c));
            i++;
            continue;
        }

        if (c == '(')
        {
            tokens.emplace_back(TokenType::LEFT_PAREN, "(");
            i++;
            continue;
        }
        if (c == ')')
        {
            tokens.emplace_back(TokenType::RIGHT_PAREN, ")");
            i++;
            continue;
        }

        throw std::runtime_error("非法字符: " + std::string(1, c));
    }
    return tokens;
}

std::vector<Token> ExpressionParser::infixToPostfix(const std::vector<Token>& tokens)
{
    std::vector<Token> output;
    std::stack<Token> opStack;

    for (const auto& token : tokens)
    {
        switch (token.type)
        {
        case TokenType::NUMBER:
            output.push_back(token);
            break;

        case TokenType::FUNCTION:
        case TokenType::BIT_OP:
        case TokenType::SHIFT_OP:
        case TokenType::OPERATOR:
        {
            while (!opStack.empty() && opStack.top().type != TokenType::LEFT_PAREN)
            {
                std::string topOp = opStack.top().value;
                std::string currOp = token.value;

                bool topLeft = isLeftAssociative(topOp);
                bool currLeft = isLeftAssociative(currOp);

                int topPre = precedence(topOp);
                int currPre = precedence(currOp);

                if ((currLeft && topPre >= currPre) || (!currLeft && topPre > currPre))
                {
                    output.push_back(opStack.top());
                    opStack.pop();
                }
                else
                {
                    break;
                }
            }
            opStack.push(token);
            break;
        }

        case TokenType::LEFT_PAREN:
            opStack.push(token);
            break;

        case TokenType::RIGHT_PAREN:
        {
            while (!opStack.empty() && opStack.top().type != TokenType::LEFT_PAREN)
            {
                output.push_back(opStack.top());
                opStack.pop();
            }
            if (opStack.empty())
                throw std::runtime_error("括号不匹配：缺少左括号");
            opStack.pop();

            if (!opStack.empty() &&
                (opStack.top().type == TokenType::FUNCTION ||
                    opStack.top().type == TokenType::BIT_OP))
            {
                output.push_back(opStack.top());
                opStack.pop();
            }
            break;
        }
        }
    }

    while (!opStack.empty())
    {
        if (opStack.top().type == TokenType::LEFT_PAREN)
            throw std::runtime_error("括号不匹配：缺少右括号");
        output.push_back(opStack.top());
        opStack.pop();
    }
    return output;
}

double ExpressionParser::evaluatePostfix(const std::vector<Token>& postfix)
{
    std::stack<double> valStack;
    for (const auto& token : postfix)
    {
        if (token.type == TokenType::NUMBER)
        {
            valStack.push(token.numericValue);
        }
        else if (token.type == TokenType::OPERATOR)
        {
            if (valStack.size() < 2)
                throw std::runtime_error("运算符缺少操作数");

            double b = valStack.top(); valStack.pop();
            double a = valStack.top(); valStack.pop();

            if (token.value == "+")  valStack.push(a + b);
            else if (token.value == "-")  valStack.push(a - b);
            else if (token.value == "*")  valStack.push(a * b);
            else if (token.value == "/")
            {
                if (b == 0) throw std::runtime_error("除零错误");
                valStack.push(a / b);
            }
            else if (token.value == "%")  valStack.push(std::fmod(a, b));
            else if (token.value == "^")  valStack.push(std::pow(a, b));
        }
        else if (token.type == TokenType::SHIFT_OP)
        {
            if (valStack.size() < 2)
                throw std::runtime_error("移位运算符缺少操作数");

            double b = valStack.top(); valStack.pop();
            double a = valStack.top(); valStack.pop();

            int64_t valA = static_cast<int64_t>(a);
            int64_t valB = static_cast<int64_t>(b);

            if (token.value == "<<")
                valStack.push(static_cast<double>(valA << valB));
            else if (token.value == ">>")
                valStack.push(static_cast<double>(valA >> valB));
        }
        else if (token.type == TokenType::BIT_OP)
        {
            if (token.value == "NOT")
            {
                if (valStack.empty())
                    throw std::runtime_error("NOT 缺少操作数");
                double a = valStack.top(); valStack.pop();
                int64_t val = static_cast<int64_t>(a);
                valStack.push(static_cast<double>(~val));
            }
            else
            {
                if (valStack.size() < 2)
                    throw std::runtime_error("位运算缺少操作数");

                double b = valStack.top(); valStack.pop();
                double a = valStack.top(); valStack.pop();

                int64_t valA = static_cast<int64_t>(a);
                int64_t valB = static_cast<int64_t>(b);

                if (token.value == "AND")
                    valStack.push(static_cast<double>(valA & valB));
                else if (token.value == "OR")
                    valStack.push(static_cast<double>(valA | valB));
                else if (token.value == "XOR")
                    valStack.push(static_cast<double>(valA ^ valB));
            }
        }
        else if (token.type == TokenType::FUNCTION)
        {
            if (valStack.empty())
                throw std::runtime_error("函数缺少参数");
            double a = valStack.top(); valStack.pop();

            if (token.value == "sin")    valStack.push(std::sin(a));
            else if (token.value == "cos") valStack.push(std::cos(a));
            else if (token.value == "tan") valStack.push(std::tan(a));
            else if (token.value == "log")
            {
                if (a <= 0) throw std::runtime_error("对数参数必须 > 0");
                valStack.push(std::log10(a));
            }
            else if (token.value == "ln")
            {
                if (a <= 0) throw std::runtime_error("对数参数必须 > 0");
                valStack.push(std::log(a));
            }
            else if (token.value == "sqrt")
            {
                if (a < 0) throw std::runtime_error("负数无法开平方");
                valStack.push(std::sqrt(a));
            }
            else if (token.value == "abs") valStack.push(std::fabs(a));
            else if (token.value == "fact")
            {
                if (a < 0 || std::floor(a) != a)
                    throw std::runtime_error("阶乘仅支持非负整数");
                double res = 1;
                for (int i = 2; i <= (int)a; i++) res *= i;
                valStack.push(res);
            }
            else
            {
                throw std::runtime_error("未知函数: " + token.value);
            }
        }
    }

    if (valStack.size() != 1)
        throw std::runtime_error("表达式计算错误");
    return valStack.top();
}

double ExpressionParser::calculate(const std::string& expression)
{
    auto tokens = tokenize(expression);
    auto postfix = infixToPostfix(tokens);
    return evaluatePostfix(postfix);
}