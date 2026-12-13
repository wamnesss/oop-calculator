#pragma once

#include "Calculator.hpp"

#include <string>
#include <vector>

struct Calculation {
    std::string expression;
    long double result;
};

class CalculatorSession {
public:
    long double calculate(const std::string& expression);
    const std::vector<Calculation>& history() const;

private:
    long double evaluate(const std::string& expression) const;

    Calculator calculator;
    std::vector<Calculation> calculations;
};
