#include "CalculatorSession.hpp"

#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

using namespace std;

TEST(PowerTest, CalculatesPositiveAndNegativeIntegerExponents) {
    const Calculator calculator;
    EXPECT_EQ(calculator.calculate(2.0L, '^', 10.0L), 1024.0L);
    EXPECT_EQ(calculator.calculate(2.0L, '^', -3.0L), 0.125L);
    EXPECT_EQ(calculator.calculate(-2.0L, '^', 3.0L), -8.0L);
    EXPECT_EQ(calculator.calculate(-2.0L, '^', -3.0L), -0.125L);
    EXPECT_EQ(calculator.calculate(5.0L, '^', 0.0L), 1.0L);
}

TEST(PowerTest, CalculatesFractionalExponents) {
    const Calculator calculator;
    EXPECT_EQ(calculator.calculate(16.0L, '^', 0.5L), 4.0L);
    EXPECT_EQ(calculator.calculate(16.0L, '^', -0.5L), 0.25L);
    EXPECT_EQ(calculator.calculate(0.0L, '^', 2.0L), 0.0L);
}

TEST(PowerTest, RejectsInvalidDomains) {
    const Calculator calculator;
    EXPECT_THROW(calculator.calculate(-2.0L, '^', 0.5L), domain_error);
    EXPECT_THROW(calculator.calculate(0.0L, '^', -1.0L), domain_error);
    EXPECT_THROW(calculator.calculate(0.0L, '^', 0.0L), domain_error);
}

TEST(PowerTest, RejectsOverflow) {
    const Calculator calculator;
    EXPECT_THROW(calculator.calculate(numeric_limits<long double>::max(), '^', 2.0L),
                 overflow_error);
}

TEST(PowerTest, ParsesExpressionAndRecordsHistory) {
    CalculatorSession session;
    EXPECT_EQ(session.calculate("2^10"), 1024.0L);
    EXPECT_EQ(session.calculate("16 ^ 0.5"), 4.0L);
    ASSERT_EQ(session.history().size(), 2u);
    EXPECT_EQ(session.history().front().expression, "2^10");
    EXPECT_EQ(session.history().back().result, 4.0L);
}
