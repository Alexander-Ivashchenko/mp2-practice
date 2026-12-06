#include "postfix_form.h"
#include <iostream>
#include <exception>

int main() {
    std::cout << "Arithmetic expression calculator\n";
    std::cout << "Enter your expression: ";

    std::string line;
    if (!std::getline(std::cin, line)) return 1;

    try {
        ArithmeticExpression exp(line);
        std::string postfix = exp.GetPostfix();
        std::cout << "Postfix form: " << postfix << '\n';

        double res = exp.Compute(exp.MakeVectorPair());
        std::cout << "\nResult: " << res << '\n';
    }
    catch (const std::exception& ex) {
        std::cout << "Error: " << ex.what() << '\n';
    }
    return 0;
}