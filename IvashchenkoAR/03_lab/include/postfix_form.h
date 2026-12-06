#ifndef __POSTFIX_FORM_H__
#define __POSTFIX_FORM_H__

#include <string>
#include <vector>
#include <utility>
#include "stack.h"

const std::size_t STACK_SIZE = 10000;

class ArithmeticExpression {
    std::string expression;
    const std::string all_operations = "+-*/()";

    bool isOperation(char c) const;
    bool isOperand(char c) const;
    int getPriority(char c) const;
    void validate() const;
    std::vector<char> GetUnique() const;

public:
    explicit ArithmeticExpression(const std::string& exp) : expression(exp) {
        validate();
    }

    std::string GetPostfix() const;
    double Compute(const std::vector<std::pair<char, double>>& vars) const;
    std::vector<std::pair<char, double>> MakeVectorPair() const;
};

#endif // __POSTFIX_FORM_H__