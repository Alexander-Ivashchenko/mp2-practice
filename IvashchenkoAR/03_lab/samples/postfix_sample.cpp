#include "postfix_form.h"
#include <iostream>
#include <exception>


int main()
{
    std::cout << "Arithmetic expression calculator\n";
    std::cout << "Enter your expression: ";

    std::string line;
    std::getline(std::cin, line);

    try
    {
        ArithmeticExpression exp(line);
        std::cout << "Postfix form: " << exp.GetPostfix() << '\n';
        double res = exp.Compute(exp.MakeVectorPair());
        std::cout << "Result: " << res << '\n';
    }
    catch (const std::exception& ex)
    {
        std::cout << ex.what() << '\n';
    }
    return 0;
}