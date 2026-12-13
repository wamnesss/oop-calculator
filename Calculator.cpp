#include "Calculator.hpp"

#include <cmath>
#include <stdexcept>

using namespace std;

namespace {
    const long double radiansPerDegree = acos(-1.0L) / 180.0L;

    long double checkedResult(long double result) {
        if (!isfinite(result)) {
            throw overflow_error("Result is not finite");
        }
        return result;
    }
}

Calculator::Calculator() {
    registerOperation('+', [](long double left, long double right) {
        return left + right;
    });
    registerOperation('-', [](long double left, long double right) {
        return left - right;
    });
    registerOperation('*', [](long double left, long double right) {
        return left * right;
    });
    registerOperation('/', [](long double left, long double right) {
        if (right == 0.0L) {
            throw domain_error("Division by zero");
        }
        return left / right;
    });
    registerOperation('^', [](long double base, long double exponent) {
        if (base == 0.0L && exponent <= 0.0L) {
            throw domain_error("Zero base requires a positive exponent");
        }
        if (base < 0.0L && trunc(exponent) != exponent) {
            throw domain_error("Negative base requires an integer exponent");
        }
        return pow(base, exponent);
    });
    registerOperation('%', [](long double value, long double percent) {
        if (abs(value) >= abs(percent)) {
            return (value / 100.0L) * percent;
        }
        return value * (percent / 100.0L);
    });
    registerOperation("log", [](long double value, long double base) {
        if (value <= 0.0L || base <= 0.0L || base == 1.0L) {
            throw domain_error("Log requires value > 0, base > 0 and base != 1");
        }
        return log(value) / log(base);
    });

    registerUnaryOperation("sqrt", [](long double value) {
        if (value < 0.0L) {
            throw domain_error("Square root requires value >= 0");
        }
        return sqrt(value);
    });
    registerUnaryOperation("sin", [](long double degrees) {
        const long double angle = remainder(degrees, 360.0L);
        return abs(angle) == 180.0L ? 0.0L : sin(angle * radiansPerDegree);
    });
    registerUnaryOperation("cos", [](long double degrees) {
        const long double angle = remainder(degrees, 360.0L);
        return abs(angle) == 90.0L ? 0.0L : cos(angle * radiansPerDegree);
    });
    registerUnaryOperation("tg", [](long double degrees) {
        const long double angle = remainder(degrees, 180.0L);
        if (abs(angle) == 90.0L) {
            throw domain_error("Tangent is undefined at this angle");
        }
        return tan(angle * radiansPerDegree);
    });
    registerUnaryOperation("ctg", [](long double degrees) {
        const long double angle = remainder(degrees, 180.0L);
        if (angle == 0.0L) {
            throw domain_error("Cotangent is undefined at this angle");
        }
        return abs(angle) == 90.0L ? 0.0L : 1.0L / tan(angle * radiansPerDegree);
    });
    registerUnaryOperation("tan", unaryOperations.at("tg"));
    registerUnaryOperation("cot", unaryOperations.at("ctg"));
}

void Calculator::registerOperation(char symbol, const Operation& operation) {
    registerOperation(string(1, symbol), operation);
}

void Calculator::registerOperation(const string& name, const Operation& operation) {
    if (!operation) {
        throw invalid_argument("Empty operation");
    }
    if (!operations.emplace(name, operation).second) {
        throw invalid_argument("Operation already registered");
    }
}

void Calculator::registerUnaryOperation(const string& name, const UnaryOperation& operation) {
    if (!operation) {
        throw invalid_argument("Empty operation");
    }
    if (!unaryOperations.emplace(name, operation).second) {
        throw invalid_argument("Operation already registered");
    }
}

long double Calculator::calculate(long double left, char symbol, long double right) const {
    return calculate(left, string(1, symbol), right);
}

long double Calculator::calculate(long double left, const string& name, long double right) const {
    const auto operation = operations.find(name);
    if (operation == operations.end()) {
        throw invalid_argument("Unknown operation");
    }
    if (!isfinite(left) || !isfinite(right)) {
        throw invalid_argument("Operands must be finite");
    }
    return checkedResult(operation->second(left, right));
}

long double Calculator::calculate(const string& name, long double value) const {
    const auto operation = unaryOperations.find(name);
    if (operation == unaryOperations.end()) {
        throw invalid_argument("Unknown operation");
    }
    if (!isfinite(value)) {
        throw invalid_argument("Operand must be finite");
    }
    return checkedResult(operation->second(value));
}
