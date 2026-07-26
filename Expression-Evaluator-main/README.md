# Expression Evaluator (Calculator Engine)

A console-based C++ application that evaluates mathematical expressions involving `+`, `-`, `*`, `/`, and parentheses, following standard operator precedence.

Example: `(12.5 + 5) * 3 - 10 / 2` → `47.5`

## Features
- Handles `+ - * /` with correct precedence and left-to-right associativity.
- Supports **floating-point arithmetic** (`double`), including multi-digit and decimal inputs.
- Supports **unary minus** operations (e.g., `-5 + 3` or `-12.5 * 3`).
- Fully supports nested parentheses.
- Employs the **Shunting Yard algorithm** to convert infix notation to postfix (Reverse Polish Notation) using stacks.
- Detects and gracefully handles errors without crashing: unmatched parentheses, invalid characters, division by zero, and malformed operator sequences.

## Architecture

The system revolves around a central `ExpressionEvaluator` class that manages the complete evaluation pipeline:

1. **Tokenization:** Scans the raw string and converts it into a `std::vector<Token>`. Distinguishes between `NUMBER`, `OPERATOR`, `LPAREN`, and `RPAREN`.
2. **Infix-to-Postfix Conversion:** Uses the Shunting Yard algorithm and an operator stack to reorder tokens based on precedence rules.
3. **Postfix Evaluation:** Evaluates the resulting postfix token sequence using an operand stack to compute the final `double` result.

## Project Structure
```text
Expression-Evaluator/
├── include/
│   └── ExpressionEvaluator.h    # Class definition, TokenType enum, Token struct
├── src/
│   ├── ExpressionEvaluator.cpp  # Implementation of tokenization, conversion, and evaluation
│   └── main.cpp                 # Entry point, coordinates user I/O loop
├── test/
│   └── testcases.txt
├── run.bat                      # Windows compilation/run script
├── README.md
└── .gitignore
```

## Build & Run

### Using Windows Script
Simply double-click `run.bat` or run it from the command line:
```bash
run.bat
```

### Manual Compilation
```bash
g++ -I./include src/*.cpp -o evaluator.exe
evaluator.exe
```

## Usage
```text
Expression Evaluator (type 'exit' to quit)

> -12.5 * 3
= -37.5

> ( 2 + 3
Error: Mismatched parentheses - missing ')'

> 5 / 0
Error: Division by zero

> exit
```
