// Copyright 2026 SVEGAK/Novikov R

#include <gtest/gtest.h>
#define EXPRESSION_TESTS

#ifdef EXPRESSION_TESTS
#include <stdexcept>
#include <string>
#include <vector>

#include "../lib_expression/expression.h"

namespace {

std::vector<Lexem> collect(const List<Lexem>& list) {
  std::vector<Lexem> result;
  for (auto it = list.begin(); it != list.end(); ++it) {
    result.push_back(*it);
  }
  return result;
}

}  // namespace

TEST(ExpressionTests, ParseSimpleExpression) {
  Expression expression("x*3+2");
  expression.parse();

  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 5u);

  EXPECT_EQ(lexems[0].type, Variable);
  EXPECT_EQ(lexems[0].name, "x");

  EXPECT_EQ(lexems[1].type, Operator);
  EXPECT_EQ(lexems[1].name, "*");
  EXPECT_EQ(lexems[1].priority, 2);

  EXPECT_EQ(lexems[2].type, Constant);
  EXPECT_DOUBLE_EQ(lexems[2].value, 3.0);

  EXPECT_EQ(lexems[3].type, Operator);
  EXPECT_EQ(lexems[3].priority, 1);

  EXPECT_EQ(lexems[4].type, Constant);
  EXPECT_DOUBLE_EQ(lexems[4].value, 2.0);
}

TEST(ExpressionTests, UnaryMinusAtStart) {
  Expression expression("-x");
  expression.parse();

  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 2u);
  EXPECT_EQ(lexems[0].type, UnOperator);
  EXPECT_EQ(lexems[0].name, "-");
  EXPECT_EQ(lexems[1].type, Variable);
}

TEST(ExpressionTests, UnaryMinusAfterOperator) {
  Expression expression("2*-3");
  expression.parse();

  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 4u);
  EXPECT_EQ(lexems[0].type, Constant);
  EXPECT_EQ(lexems[1].type, Operator);
  EXPECT_EQ(lexems[2].type, UnOperator);
  EXPECT_EQ(lexems[3].type, Constant);
}

TEST(ExpressionTests, FunctionLexem) {
  Expression expression("sin(x)");
  expression.parse();

  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 4u);
  EXPECT_EQ(lexems[0].type, Function);
  EXPECT_EQ(lexems[0].name, "sin");
  EXPECT_NE(lexems[0].function, nullptr);
  EXPECT_EQ(lexems[1].type, OpenBrecket);
  EXPECT_EQ(lexems[2].type, Variable);
  EXPECT_EQ(lexems[3].type, ClosedBrecket);
}

TEST(ExpressionTests, CommaAsDecimalSeparator) {
  Expression expression("15,86");
  expression.parse();

  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 1u);
  EXPECT_EQ(lexems[0].type, Constant);
  EXPECT_DOUBLE_EQ(lexems[0].value, 15.86);
}

TEST(ExpressionTests, UnknownNameThrows) {
  Expression expression("foo(1)");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionTests, UnbalancedBracketsThrow) {
  Expression expression("((1+2)");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionTests, EmptyStringDoesNotThrow) {
  Expression expression("");
  EXPECT_NO_THROW(expression.parse());
  EXPECT_TRUE(expression.lexems().is_empty());
}

TEST(ExpressionTests, DoubleDotThrows) {
  Expression expression("1.2.3");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionTests, VariablesGetter) {
  Expression expression("x");
  expression.variables().push_back(std::make_pair('x', 7.0));

  const Expression& const_ref = expression;
  ASSERT_EQ(const_ref.variables().size(), 1u);
  EXPECT_EQ(const_ref.variables().front().first, 'x');
  EXPECT_DOUBLE_EQ(const_ref.variables().front().second, 7.0);
}

TEST(ExpressionTests, UnaryPlusSkipped) {
  Expression expression("+x");
  expression.parse();

  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 1u);
  EXPECT_EQ(lexems[0].type, Variable);
}

TEST(ExpressionTests, UnaryPlusAfterOperatorSkipped) {
  Expression expression("2*+3");
  expression.parse();

  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 3u);
  EXPECT_EQ(lexems[0].type, Constant);
  EXPECT_EQ(lexems[1].type, Operator);
  EXPECT_EQ(lexems[1].name, "*");
  EXPECT_EQ(lexems[2].type, Constant);
}

TEST(ExpressionTests, PowerAndUnaryMinusPriorities) {
  Expression expression("-x^2");
  expression.parse();

  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 4u);
  EXPECT_EQ(lexems[0].type, UnOperator);
  EXPECT_EQ(lexems[0].priority, 3);
  EXPECT_EQ(lexems[2].type, Operator);
  EXPECT_EQ(lexems[2].name, "^");
  EXPECT_EQ(lexems[2].priority, 4);
}

#endif  // EXPRESSION_TESTS