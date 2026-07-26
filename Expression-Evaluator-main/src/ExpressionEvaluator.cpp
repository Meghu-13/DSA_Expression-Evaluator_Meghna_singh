#include "ExpressionEvaluator.h"
#include <stack>
#include <cctype>
#include <stdexcept>
#include <cmath>

bool ExpressionEvaluator::isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int ExpressionEvaluator::precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

std::vector<Token> ExpressionEvaluator::tokenize(const std::string& expr) {
    std::vector<Token> tokens;
    bool expectOperand = true; // True if we expect a unary sign or a number

    for (size_t i = 0; i < expr.length(); ++i) {
        char c = expr[i];

        if (std::isspace(c)) {
            continue;
        }

        if (std::isdigit(c) || c == '.') {
            // Read full number including decimals
            size_t startIdx = i;
            bool hasDecimal = (c == '.');
            while (i + 1 < expr.length() && (std::isdigit(expr[i + 1]) || expr[i + 1] == '.')) {
                if (expr[i + 1] == '.') {
                    if (hasDecimal) throw std::runtime_error("Invalid number format - multiple decimals");
                    hasDecimal = true;
                }
                i++;
            }
            std::string numStr = expr.substr(startIdx, i - startIdx + 1);
            double num = std::stod(numStr);
            tokens.push_back({TokenType::NUMBER, num, '\0'});
            expectOperand = false;
        } else if (c == '(') {
            tokens.push_back({TokenType::LPAREN, 0.0, '('});
            expectOperand = true;
        } else if (c == ')') {
            tokens.push_back({TokenType::RPAREN, 0.0, ')'});
            expectOperand = false;
        } else if (isOperator(c)) {
            // Handle unary minus
            if (expectOperand && c == '-') {
                // Determine the sign
                int sign = -1;
                i++;
                // Skip spaces
                while (i < expr.length() && std::isspace(expr[i])) i++;
                
                if (i < expr.length() && (std::isdigit(expr[i]) || expr[i] == '.')) {
                    size_t startIdx = i;
                    bool hasDecimal = (expr[i] == '.');
                    while (i + 1 < expr.length() && (std::isdigit(expr[i + 1]) || expr[i + 1] == '.')) {
                        if (expr[i + 1] == '.') {
                            if (hasDecimal) throw std::runtime_error("Invalid number format - multiple decimals");
                            hasDecimal = true;
                        }
                        i++;
                    }
                    std::string numStr = expr.substr(startIdx, i - startIdx + 1);
                    double num = std::stod(numStr) * sign;
                    tokens.push_back({TokenType::NUMBER, num, '\0'});
                    expectOperand = false;
                } else {
                    throw std::runtime_error("Invalid expression - unexpected operator");
                }
            } else if (expectOperand) {
                throw std::runtime_error("Invalid expression - unexpected operator");
            } else {
                tokens.push_back({TokenType::OPERATOR, 0.0, c});
                expectOperand = true;
            }
        } else {
            throw std::runtime_error(std::string("Invalid character: ") + c);
        }
    }
    
    // Catch cases like "4 + "
    if (expectOperand && !tokens.empty()) {
        throw std::runtime_error("Invalid expression - trailing operator");
    }

    return tokens;
}

std::vector<Token> ExpressionEvaluator::infixToPostfix(const std::vector<Token>& infixTokens) {
    std::vector<Token> postfix;
    std::stack<Token> opStack;

    for (const auto& token : infixTokens) {
        if (token.type == TokenType::NUMBER) {
            postfix.push_back(token);
        } else if (token.type == TokenType::LPAREN) {
            opStack.push(token);
        } else if (token.type == TokenType::RPAREN) {
            bool matched = false;
            while (!opStack.empty()) {
                Token top = opStack.top();
                opStack.pop();
                if (top.type == TokenType::LPAREN) {
                    matched = true;
                    break;
                }
                postfix.push_back(top);
            }
            if (!matched) {
                throw std::runtime_error("Mismatched parentheses - missing '('");
            }
        } else if (token.type == TokenType::OPERATOR) {
            while (!opStack.empty() && opStack.top().type == TokenType::OPERATOR &&
                   precedence(opStack.top().op) >= precedence(token.op)) {
                postfix.push_back(opStack.top());
                opStack.pop();
            }
            opStack.push(token);
        }
    }

    while (!opStack.empty()) {
        Token top = opStack.top();
        opStack.pop();
        if (top.type == TokenType::LPAREN || top.type == TokenType::RPAREN) {
            throw std::runtime_error("Mismatched parentheses - missing ')'");
        }
        postfix.push_back(top);
    }

    return postfix;
}

double ExpressionEvaluator::evaluatePostfix(const std::vector<Token>& postfixTokens) {
    std::stack<double> operands;

    for (const auto& token : postfixTokens) {
        if (token.type == TokenType::NUMBER) {
            operands.push(token.numValue);
        } else if (token.type == TokenType::OPERATOR) {
            if (operands.size() < 2) {
                throw std::runtime_error("Invalid expression - missing operands");
            }
            double b = operands.top(); operands.pop();
            double a = operands.top(); operands.pop();
            
            double result = 0;
            switch (token.op) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/': 
                    if (b == 0) throw std::runtime_error("Division by zero");
                    result = a / b; 
                    break;
            }
            operands.push(result);
        }
    }

    if (operands.empty()) return 0; // Empty expression
    if (operands.size() > 1) {
        throw std::runtime_error("Invalid expression - malformed");
    }

    return operands.top();
}

double ExpressionEvaluator::evaluate(const std::string& expression) {
    if (expression.empty()) return 0;
    
    std::vector<Token> infix = tokenize(expression);
    if (infix.empty()) return 0;

    std::vector<Token> postfix = infixToPostfix(infix);
    return evaluatePostfix(postfix);
}
