#include "CalculatorSession.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

TEST(CalculatorTest, CalculatesArithmetic) {
    const Calculator calculator;
    struct Example {
        char operation;
        long double expected;
    };
    const Example examples[] = {{'+', 10.0L}, {'-', 6.0L}, {'*', 16.0L}, {'/', 4.0L}};
    for (const auto& example : examples) {
        EXPECT_EQ(calculator.calculate(8.0L, example.operation, 2.0L), example.expected);
    }
    EXPECT_EQ(calculator.calculate(-3.0L, '/', 2.0L), -1.5L);
}

TEST(CalculatorTest, CalculatesSquareRoot) {
    const Calculator calculator;
    EXPECT_EQ(calculator.calculate("sqrt", 9.0L), 3.0L);
    EXPECT_EQ(calculator.calculate("sqrt", 0.0L), 0.0L);
}

TEST(CalculatorTest, CalculatesLogarithm) {
    const Calculator calculator;
    const long double tolerance = 64 * numeric_limits<long double>::epsilon();
    EXPECT_LE(abs(calculator.calculate(8.0L, "log", 2.0L) - 3.0L), tolerance);
    EXPECT_LE(abs(calculator.calculate(0.25L, "log", 0.5L) - 2.0L), tolerance);
}

TEST(CalculatorTest, CalculatesTrigonometryInDegrees) {
    const Calculator calculator;
    const long double tolerance = 64 * numeric_limits<long double>::epsilon();
    EXPECT_LE(abs(calculator.calculate("sin", 30.0L) - 0.5L), tolerance);
    EXPECT_LE(abs(calculator.calculate("cos", 60.0L) - 0.5L), tolerance);
    EXPECT_LE(abs(calculator.calculate("tg", 225.0L) - 1.0L), tolerance);
    EXPECT_LE(abs(calculator.calculate("ctg", -45.0L) + 1.0L), tolerance);
    EXPECT_EQ(calculator.calculate("sin", 180.0L), 0.0L);
    EXPECT_EQ(calculator.calculate("cos", 90.0L), 0.0L);
}

TEST(CalculatorTest, CalculatesPercentage) {
    const Calculator calculator;
    EXPECT_EQ(calculator.calculate(200.0L, '%', 15.0L), 30.0L);
    EXPECT_EQ(calculator.calculate(-200.0L, '%', 15.0L), -30.0L);
    EXPECT_EQ(calculator.calculate(200.0L, '%', 0.0L), 0.0L);
}

TEST(CalculatorTest, AvoidsUnnecessaryOverflowInPercentage) {
    const Calculator calculator;
    const long double value = numeric_limits<long double>::max() / 2.0L;
    const long double result = calculator.calculate(value, '%', 50.0L);
    EXPECT_TRUE(isfinite(result));
    EXPECT_LE(abs(result / (value / 2.0L) - 1.0L),
              8 * numeric_limits<long double>::epsilon());
}

TEST(CalculatorTest, RejectsInvalidDomains) {
    const Calculator calculator;
    EXPECT_THROW(calculator.calculate(1.0L, '/', 0.0L), domain_error);
    EXPECT_THROW(calculator.calculate("sqrt", -1.0L), domain_error);
    EXPECT_THROW(calculator.calculate(0.0L, "log", 2.0L), domain_error);
    EXPECT_THROW(calculator.calculate(8.0L, "log", 1.0L), domain_error);
    EXPECT_THROW(calculator.calculate(8.0L, "log", -2.0L), domain_error);
    EXPECT_THROW(calculator.calculate("tg", 90.0L), domain_error);
    EXPECT_THROW(calculator.calculate("ctg", 180.0L), domain_error);
}

TEST(CalculatorTest, RejectsUnknownAndNonFiniteInputs) {
    const Calculator calculator;
    const long double infinity = numeric_limits<long double>::infinity();
    EXPECT_THROW(calculator.calculate(1.0L, '?', 2.0L), invalid_argument);
    EXPECT_THROW(calculator.calculate("missing", 1.0L), invalid_argument);
    EXPECT_THROW(calculator.calculate(infinity, '+', 2.0L), invalid_argument);
    EXPECT_THROW(calculator.calculate("sin", infinity), invalid_argument);
}

TEST(CalculatorTest, RejectsOverflow) {
    const Calculator calculator;
    EXPECT_THROW(calculator.calculate(numeric_limits<long double>::max(), '*', 2.0L),
                 overflow_error);
}

TEST(CalculatorTest, RegistersNewOperations) {
    Calculator calculator;
    calculator.registerOperation('m', [](long double left, long double right) {
        return fmod(left, right);
    });
    calculator.registerUnaryOperation("neg", [](long double value) {
        return -value;
    });
    EXPECT_EQ(calculator.calculate(8.0L, 'm', 3.0L), 2.0L);
    EXPECT_EQ(calculator.calculate("neg", 2.0L), -2.0L);
    EXPECT_THROW(calculator.registerOperation('?', {}), invalid_argument);
    EXPECT_THROW(calculator.registerUnaryOperation("empty", {}), invalid_argument);
    EXPECT_THROW(calculator.registerOperation('m', [](long double a, long double b) {
        return a + b;
    }), invalid_argument);
}

TEST(CalculatorSessionTest, ParsesTerminalExpressions) {
    CalculatorSession session;
    EXPECT_EQ(session.calculate("8/2"), 4.0L);
    EXPECT_EQ(session.calculate("-5 ^ 2"), 25.0L);
    EXPECT_EQ(session.calculate("sqrt 9"), 3.0L);
    EXPECT_EQ(session.calculate("200 % 15"), 30.0L);
    EXPECT_EQ(session.calculate("1.5e2 + 2.5"), 152.5L);
}

TEST(CalculatorSessionTest, PreservesAvailableLongDoublePrecision) {
    CalculatorSession session;
    const long double next = 1.0L + numeric_limits<long double>::epsilon();
    ostringstream input;
    input.precision(numeric_limits<long double>::max_digits10);
    input << next << " - 1";
    EXPECT_EQ(session.calculate(input.str()), numeric_limits<long double>::epsilon());
}

TEST(CalculatorSessionTest, RecordsOnlySuccessfulCalculations) {
    CalculatorSession session;
    EXPECT_TRUE(session.history().empty());
    session.calculate("8/2");
    EXPECT_THROW(session.calculate("8/0"), domain_error);
    EXPECT_THROW(session.calculate("sqrt 9 extra"), invalid_argument);
    EXPECT_THROW(session.calculate("8+2 extra"), invalid_argument);
    EXPECT_THROW(session.calculate(""), invalid_argument);
    session.calculate("8/2");
    ASSERT_EQ(session.history().size(), 2u);
    for (const auto& calculation : session.history()) {
        EXPECT_EQ(calculation.expression, "8/2");
        EXPECT_EQ(calculation.result, 4.0L);
    }
}

TEST(CalculatorSessionTest, KeepsSessionsIndependent) {
    CalculatorSession first;
    const CalculatorSession second;
    first.calculate("1+2");
    EXPECT_TRUE(second.history().empty());
}

TEST(CalculatorSessionTest, CalculatesPercentInExpressions) {
    CalculatorSession session;
    EXPECT_EQ(session.calculate("200 - 15%"), 170.0L);
    EXPECT_EQ(session.calculate("200+15%"), 230.0L);
    EXPECT_EQ(session.calculate("200 * 15%"), 30.0L);
    EXPECT_EQ(session.calculate("200 / 25%"), 800.0L);
    EXPECT_EQ(session.calculate("200 - -15%"), 230.0L);
    EXPECT_EQ(session.calculate("200 - 100%"), 0.0L);
    EXPECT_EQ(session.calculate("200 - 0%"), 200.0L);
    EXPECT_THROW(session.calculate("200 / 0%"), domain_error);
    EXPECT_THROW(session.calculate("200 - 15% extra"), invalid_argument);
    EXPECT_THROW(session.calculate("200 % 15%"), invalid_argument);
    EXPECT_EQ(session.history().front().expression, "200 - 15%");
    EXPECT_EQ(session.history().front().result, 170.0L);
}

TEST(CalculatorTest, ReplacesSquareWithPower) {
    const Calculator calculator;
    EXPECT_EQ(calculator.calculate(-5.0L, '^', 2.0L), 25.0L);
    EXPECT_THROW(calculator.calculate("sqr", 5.0L), invalid_argument);
}
