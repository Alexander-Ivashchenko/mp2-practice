#include "gtest/gtest.h"
#include "postfix_form.h"

TEST(ArithmeticExpression, can_create_single_operand) {
    ASSERT_NO_THROW(ArithmeticExpression e("a"));
}

TEST(ArithmeticExpression, can_create_valid_expressions) {
    EXPECT_NO_THROW(ArithmeticExpression("(a+b)*c"));
    EXPECT_NO_THROW(ArithmeticExpression("a - b"));
    EXPECT_NO_THROW(ArithmeticExpression("a*(b+c)/d"));
}

TEST(ArithmeticExpression, cant_create_empty) {
    ASSERT_ANY_THROW(ArithmeticExpression(""));
}

TEST(ArithmeticExpression, throws_on_wrong_brackets) {
    EXPECT_ANY_THROW(ArithmeticExpression("(a+b"));
    EXPECT_ANY_THROW(ArithmeticExpression("a+b)"));
    EXPECT_ANY_THROW(ArithmeticExpression(")a("));
}

TEST(ArithmeticExpression, throws_on_wrong_operations) {
    EXPECT_ANY_THROW(ArithmeticExpression("+a"));
    EXPECT_ANY_THROW(ArithmeticExpression("a++b"));
    EXPECT_ANY_THROW(ArithmeticExpression("a+"));
}

TEST(ArithmeticExpression, throws_without_operations) {
    EXPECT_ANY_THROW(ArithmeticExpression("ab"));
    EXPECT_ANY_THROW(ArithmeticExpression("a(b)"));
}

TEST(ArithmeticExpression, throws_on_unknown_symbols) {
    EXPECT_ANY_THROW(ArithmeticExpression("1+a"));
    EXPECT_ANY_THROW(ArithmeticExpression("a$"));
}

TEST(ArithmeticExpression, postfix_simple) {
    EXPECT_EQ(ArithmeticExpression("a+b").GetPostfix(), "ab+");
}

TEST(ArithmeticExpression, postfix_mixed) {
    EXPECT_EQ(ArithmeticExpression("a*(b+c)/d").GetPostfix(), "abc+*d/");
}

TEST(ArithmeticExpression, postfix_complex) {
    EXPECT_EQ(
        ArithmeticExpression("a/b-(k-a)/(k+b)*s").GetPostfix(),
        "ab/ka-kb+/s*-");
}

TEST(ArithmeticExpression, compute_simple) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a+b").Compute({ {'a', 5.0}, {'b', 3.0} }), 8.0);
}

TEST(ArithmeticExpression, compute_mixed) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a*(b+c)/d").Compute(
            { {'a', 2.0}, {'b', 3.0}, {'c', 5.0}, {'d', 4.0} }),
        4.0);
}

TEST(ArithmeticExpression, cant_divide_by_zero) {
    ASSERT_ANY_THROW(
        ArithmeticExpression("a/b").Compute({ {'a', 5.0}, {'b', 0.0} }));
}