#pragma once

#include <functional>
#include <map>
#include <string>

class Calculator {
public:
    using Operation = std::function<long double(long double, long double)>;
    using UnaryOperation = std::function<long double(long double)>;

    Calculator();
    void registerOperation(char symbol, const Operation& operation);
    void registerOperation(const std::string& name, const Operation& operation);
    void registerUnaryOperation(const std::string& name, const UnaryOperation& operation);
    long double calculate(long double left, char symbol, long double right) const;
    long double calculate(long double left, const std::string& name, long double right) const;
    long double calculate(const std::string& name, long double value) const;

private:
    std::map<std::string, Operation> operations;
    std::map<std::string, UnaryOperation> unaryOperations;
};
