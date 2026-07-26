#pragma once

#include <string>
#include <vector>
#include <stdexcept>

// Token types you'll need to distinguish while scanning the string
enum class TokenType { NUMBER, OPERATOR, LPAREN, RPAREN };

struct Token {
    TokenType type;
    double numValue; // used if type == NUMBER
    char op;         // used if type == OPERATOR
};

class ExpressionEvaluator {
private:
    int precedence(char op);
    bool isOperator(char c);

    std::vector<Token> tokenize(const std::string& expr);
    // TODO: throws / returns error state on invalid characters

    std::vector<Token> infixToPostfix(const std::vector<Token>& infixTokens);
    // TODO: use an operator stack, push numbers straight to output,
    // pop-and-output based on precedence when you see an operator,
    // handle '(' and ')' specially

    double evaluatePostfix(const std::vector<Token>& postfixTokens);
    // TODO: use an operand stack; pop two operands per operator

public:
    // returns result, or throws/reports a descriptive error
    double evaluate(const std::string& expression);
};
