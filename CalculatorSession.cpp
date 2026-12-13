#include "CalculatorSession.hpp"

#include <cctype>
#include <locale>
#include <sstream>
#include <stdexcept>

using namespace std;

long double CalculatorSession::calculate(const string& expression) {
    const long double result = evaluate(expression);
    calculations.push_back({expression, result});
    return result;
}

const vector<Calculation>& CalculatorSession::history() const {
    return calculations;
}

long double CalculatorSession::evaluate(const string& expression) const {
    istringstream input(expression);
    input.imbue(locale::classic());
    long double left;
    long double right;
    char extra;
    input >> ws;

    if (isalpha(input.peek())) {
        string name;
        if (input >> name >> left) {
            input >> ws;
            if (input.eof()) {
                return calculator.calculate(name, left);
            }
            if (input >> right && !(input >> extra)) {
                return calculator.calculate(left, name, right);
            }
        }
    } else {
        char symbol;
        if (input >> left >> symbol >> right) {
            input >> ws;
            if (input.eof()) {
                return calculator.calculate(left, symbol, right);
            }
            if (input.get() == '%' && !(input >> extra)) {
                switch (symbol) {
                case '+':
                case '-':
                    return calculator.calculate(
                        left, symbol, calculator.calculate(left, '%', right));
                case '*':
                    return calculator.calculate(left, '%', right);
                case '/':
                    return calculator.calculate(
                        left, '/', calculator.calculate(right, '%', 1.0L));
                }
            }
        }
    }
    throw invalid_argument("Invalid expression. Enter help to see examples.");
}
