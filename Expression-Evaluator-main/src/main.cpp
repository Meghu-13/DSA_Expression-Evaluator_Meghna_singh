#include <iostream>
#include <string>
#include "ExpressionEvaluator.h"

int main() {
    std::string expr;
    ExpressionEvaluator evaluator;

    std::cout << "Expression Evaluator (type 'exit' to quit)\n";

    while (true) {
        std::cout << "\n> ";
        std::getline(std::cin, expr);

        if (expr == "exit" || expr == "quit") break;

        try {
            double result = evaluator.evaluate(expr);
            std::cout << "= " << result << "\n";
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }

    return 0;
}
