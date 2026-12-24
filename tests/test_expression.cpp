// Copyright 2026 SVEGAK/Novikov R

#include <gtest/gtest.h>
#define EXPRESSION_TESTS

#ifdef EXPRESSION_TESTS
#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "../lib_expression/expression.h"

namespace {

std::vector<Lexem> collect(const List<Lexem>& list) {
  std::vector<Lexem> result;
  for (auto it = list.begin(); it != list.end(); it++) {
    result.push_back(*it);
  }
  return result;
}

std::vector<std::string> rpn_names(const List<Lexem>& list) {
  std::vector<std::string> names;
  for (auto it = list.begin(); it != list.end(); it++) {
    names.push_back(it->name);
  }
  return names;
}

double identity(double x) { return x; }

}  // namespace

// Lexem

TEST(LexemTests, ConstructorWithRequiredArgs) {
  Lexem lexem("x", Variable);
  EXPECT_EQ(lexem.name, "x");
  EXPECT_EQ(lexem.type, Variable);
  EXPECT_EQ(lexem.value, std::numeric_limits<double>::max());
  EXPECT_EQ(lexem.priority, -1);
  EXPECT_EQ(lexem.function, nullptr);
}

TEST(LexemTests, ConstructorWithAllArgs) {
  Lexem lexem("sin", Function, 1.5, 5, identity);
  EXPECT_EQ(lexem.name, "sin");
  EXPECT_EQ(lexem.type, Function);
  EXPECT_DOUBLE_EQ(lexem.value, 1.5);
  EXPECT_EQ(lexem.priority, 5);
  ASSERT_NE(lexem.function, nullptr);
  EXPECT_DOUBLE_EQ(lexem.function(3.0), 3.0);
}

// Expression: constructor and getters

TEST(ExpressionTests, ConstructorStoresString) {
  Expression expression("x+1");
  EXPECT_EQ(expression.str(), "x+1");
  EXPECT_TRUE(expression.lexems().is_empty());
  EXPECT_EQ(expression.variables().size(), 0u);
}

TEST(ExpressionTests, LexemsGetter) {
  Expression expression("x+1");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 3u);
  EXPECT_EQ(lexems[0].name, "x");
  EXPECT_EQ(lexems[1].name, "+");
  EXPECT_EQ(lexems[2].name, "1");
}

TEST(ExpressionTests, VariablesNonConstGetter) {
  Expression expression("x");
  expression.variables().push_back(std::make_pair('x', 7.0));
  ASSERT_EQ(expression.variables().size(), 1u);
  EXPECT_EQ(expression.variables()[0].first, 'x');
  EXPECT_DOUBLE_EQ(expression.variables()[0].second, 7.0);
}

TEST(ExpressionTests, VariablesConstGetter) {
  Expression expression("x");
  expression.parse();
  expression.set_var("x = 7");
  const Expression& const_ref = expression;
  ASSERT_EQ(const_ref.variables().size(), 1u);
  EXPECT_EQ(const_ref.variables()[0].first, 'x');
  EXPECT_DOUBLE_EQ(const_ref.variables()[0].second, 7.0);
}

// Expression::parse

TEST(ExpressionParseTests, EmptyStringAllowed) {
  Expression expression("");
  EXPECT_NO_THROW(expression.parse());
  EXPECT_TRUE(expression.lexems().is_empty());
}

TEST(ExpressionParseTests, WhitespaceOnlyAllowed) {
  Expression expression("   \t ");
  EXPECT_NO_THROW(expression.parse());
  EXPECT_TRUE(expression.lexems().is_empty());
}

TEST(ExpressionParseTests, SkipsSpacesAndTabs) {
  Expression expression("  x \t + 1 ");
  expression.parse();
  EXPECT_EQ(expression.lexems().size(), 3u);
}

TEST(ExpressionParseTests, UnbalancedBracketsThrow) {
  Expression expression("((1+2)");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionParseTests, IntegerConstant) {
  Expression expression("42");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 1u);
  EXPECT_EQ(lexems[0].type, Constant);
  EXPECT_EQ(lexems[0].name, "42");
  EXPECT_DOUBLE_EQ(lexems[0].value, 42.0);
}

TEST(ExpressionParseTests, NumberStartingWithDot) {
  Expression expression(".5");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 1u);
  EXPECT_EQ(lexems[0].type, Constant);
  EXPECT_DOUBLE_EQ(lexems[0].value, 0.5);
}

TEST(ExpressionParseTests, NumberWithComma) {
  Expression expression("15,86");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 1u);
  EXPECT_EQ(lexems[0].type, Constant);
  EXPECT_DOUBLE_EQ(lexems[0].value, 15.86);
}

TEST(ExpressionParseTests, NumberWithSecondDotThrows) {
  Expression expression("1.2.3");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionParseTests, NumberOnlyDotThrows) {
  Expression expression(".");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionParseTests, NumberOverflowThrows) {
  Expression expression(std::string(400, '9'));
  EXPECT_THROW(expression.parse(), ParseError);
}

TEST(ExpressionParseTests, ParseErrorContainsPositionAndMessage) {
  Expression expression("1 2");
  try {
    expression.parse();
    FAIL() << "ParseError expected";
  } catch (const ParseError& err) {
    EXPECT_EQ(err.position(), 2u);
    std::string message = err.what();
    EXPECT_NE(message.find("Ошибка в позиции 3"), std::string::npos);
    EXPECT_NE(message.find("Ожидается оператор"), std::string::npos);
  }
}

TEST(ExpressionParseTests, BracketErrorPosition) {
  Expression unclosed("((1+2)");
  try {
    unclosed.parse();
    FAIL() << "ParseError expected";
  } catch (const ParseError& err) {
    EXPECT_EQ(err.position(), 0u);
  }

  Expression mismatched("(]");
  try {
    mismatched.parse();
    FAIL() << "ParseError expected";
  } catch (const ParseError& err) {
    EXPECT_EQ(err.position(), 1u);
  }
}

TEST(ExpressionParseTests, UnknownWordErrorPosition) {
  Expression expression("1+foo");
  try {
    expression.parse();
    FAIL() << "ParseError expected";
  } catch (const ParseError& err) {
    EXPECT_EQ(err.position(), 2u);
  }
}

TEST(ExpressionParseTests, NumberSecondDotErrorPosition) {
  Expression expression("1.2.3");
  try {
    expression.parse();
    FAIL() << "ParseError expected";
  } catch (const ParseError& err) {
    EXPECT_EQ(err.position(), 3u);
  }
}

TEST(ExpressionParseTests, FunctionMissingBracketErrorPosition) {
  Expression expression("sin x");
  try {
    expression.parse();
    FAIL() << "ParseError expected";
  } catch (const ParseError& err) {
    EXPECT_EQ(err.position(), 4u);
  }
}

TEST(ExpressionParseTests, EndOfExpressionErrorPosition) {
  Expression expression("x^2 - 42 + 39 +- 8 *");
  try {
    expression.parse();
    FAIL() << "ParseError expected";
  } catch (const ParseError& err) {
    EXPECT_EQ(err.position(), 19u);
  }
}

TEST(ExpressionParseTests, SingleLetterVariable) {
  Expression expression("x");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 1u);
  EXPECT_EQ(lexems[0].type, Variable);
  EXPECT_EQ(lexems[0].name, "x");
}

TEST(ExpressionParseTests, KnownFunction) {
  Expression expression("sin(x)");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 4u);
  EXPECT_EQ(lexems[0].type, Function);
  EXPECT_EQ(lexems[0].name, "sin");
  EXPECT_EQ(lexems[0].priority, 5);
  EXPECT_NE(lexems[0].function, nullptr);
}

TEST(ExpressionParseTests, UnknownFunctionThrows) {
  Expression expression("foo(1)");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}
TEST(ExpressionParseTests, IncorrectSinFunctionThrows) {
  Expression expression("sin x )");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}
TEST(ExpressionParseTests, OpenBracket) {
  Expression expression("(x+1)");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 5u);
  EXPECT_EQ(lexems[0].type, OpenBrecket);
}

TEST(ExpressionParseTests, UnaryMinusAtStart) {
  Expression expression("-x");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 2u);
  EXPECT_EQ(lexems[0].type, UnOperator);
  EXPECT_EQ(lexems[0].priority, 3);
}

TEST(ExpressionParseTests, UnaryPlusAtStartSkipped) {
  Expression expression("+x");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 1u);
  EXPECT_EQ(lexems[0].type, Variable);
}

TEST(ExpressionParseTests, UnaryMinusAfterOperator) {
  Expression expression("2*-3");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 4u);
  EXPECT_EQ(lexems[2].type, UnOperator);
}

TEST(ExpressionParseTests, UnaryMinusAfterOpenBracket) {
  Expression expression("(-x)");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 4u);
  EXPECT_EQ(lexems[1].type, UnOperator);
}

TEST(ExpressionParseTests, DoubleUnaryMinus) {
  Expression expression("--x");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 3u);
  EXPECT_EQ(lexems[0].type, UnOperator);
  EXPECT_EQ(lexems[1].type, UnOperator);
}

TEST(ExpressionParseTests, UnaryPlusAfterOperatorSkipped) {
  Expression expression("2*+3");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 3u);
  EXPECT_EQ(lexems[1].type, Operator);
  EXPECT_EQ(lexems[2].type, Constant);
}

TEST(ExpressionParseTests, UnexpectedSymbolInExpectOperandThrows) {
  Expression expression("*2");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionParseTests, BinaryPlus) {
  Expression expression("1+2");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 3u);
  EXPECT_EQ(lexems[1].type, Operator);
  EXPECT_EQ(lexems[1].name, "+");
  EXPECT_EQ(lexems[1].priority, 1);
}

TEST(ExpressionParseTests, BinaryMinus) {
  Expression expression("1-2");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 3u);
  EXPECT_EQ(lexems[1].type, Operator);
  EXPECT_EQ(lexems[1].name, "-");
  EXPECT_EQ(lexems[1].priority, 1);
}

TEST(ExpressionParseTests, BinaryMultiply) {
  Expression expression("1*2");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 3u);
  EXPECT_EQ(lexems[1].type, Operator);
  EXPECT_EQ(lexems[1].name, "*");
  EXPECT_EQ(lexems[1].priority, 2);
}

TEST(ExpressionParseTests, BinaryDivide) {
  Expression expression("1/2");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 3u);
  EXPECT_EQ(lexems[1].type, Operator);
  EXPECT_EQ(lexems[1].name, "/");
  EXPECT_EQ(lexems[1].priority, 2);
}

TEST(ExpressionParseTests, BinaryPower) {
  Expression expression("1^2");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 3u);
  EXPECT_EQ(lexems[1].type, Operator);
  EXPECT_EQ(lexems[1].name, "^");
  EXPECT_EQ(lexems[1].priority, 4);
}

TEST(ExpressionParseTests, ClosingBracket) {
  Expression expression("(x)");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 3u);
  EXPECT_EQ(lexems[2].type, ClosedBrecket);
}

TEST(ExpressionParseTests, TwoNumbersInARowThrow) {
  Expression expression("2 3");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionParseTests, TwoVariablesInARowThrow) {
  Expression expression("x y");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionParseTests, OperandFollowedByOpenBracketThrows) {
  Expression expression("2(3)");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionParseTests, OperandFollowedByDotThrows) {
  Expression expression("x.5");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionParseTests, UnknownSymbolAfterOperandThrows) {
  Expression expression("2#");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionParseTests, FunctionFollowedByOpenBracket) {
  Expression expression("sin(x)");
  expression.parse();
  std::vector<Lexem> lexems = collect(expression.lexems());
  ASSERT_EQ(lexems.size(), 4u);
  EXPECT_EQ(lexems[0].type, Function);
  EXPECT_EQ(lexems[1].type, OpenBrecket);
}

TEST(ExpressionParseTests, FunctionFollowedByNonBracketThrows) {
  Expression expression("sin x");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionParseTests, FunctionAtEndThrows) {
  Expression expression("sin");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionParseTests, ExpressionEndingWithOperatorThrows) {
  Expression expression("2+");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionParseTests, OnlyUnaryPlusThrows) {
  Expression expression("+");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionParseTests, OnlyUnaryMinusThrows) {
  Expression expression("-");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

TEST(ExpressionParseTests, EmptyBracketsThrow) {
  Expression expression("()");
  EXPECT_THROW(expression.parse(), std::invalid_argument);
}

// Expression::set_var

TEST(ExpressionSetVarTests, AddsNewVariable) {
  Expression expression("x");
  expression.parse();
  expression.set_var("x = 7");
  ASSERT_EQ(expression.variables().size(), 1u);
  EXPECT_EQ(expression.variables()[0].first, 'x');
  EXPECT_DOUBLE_EQ(expression.variables()[0].second, 7.0);
}

TEST(ExpressionSetVarTests, UpdatesExistingVariable) {
  Expression expression("x");
  expression.parse();
  expression.set_var("x = 3");
  expression.set_var("x = 10");
  ASSERT_EQ(expression.variables().size(), 1u);
  EXPECT_DOUBLE_EQ(expression.variables()[0].second, 10.0);
}

TEST(ExpressionSetVarTests, LeadingSpacesAllowed) {
  Expression expression("x");
  expression.parse();
  expression.set_var("  x=7");
  EXPECT_DOUBLE_EQ(expression.variables()[0].second, 7.0);
}

TEST(ExpressionSetVarTests, SpacesAroundEqualsAllowed) {
  Expression expression("x");
  expression.parse();
  expression.set_var("x   =   7");
  EXPECT_DOUBLE_EQ(expression.variables()[0].second, 7.0);
}

TEST(ExpressionSetVarTests, PositiveSign) {
  Expression expression("x");
  expression.parse();
  expression.set_var("x = +5");
  EXPECT_DOUBLE_EQ(expression.variables()[0].second, 5.0);
}

TEST(ExpressionSetVarTests, NegativeSign) {
  Expression expression("x");
  expression.parse();
  expression.set_var("x = -5.5");
  EXPECT_DOUBLE_EQ(expression.variables()[0].second, -5.5);
}

TEST(ExpressionSetVarTests, CommaDecimal) {
  Expression expression("x");
  expression.parse();
  expression.set_var("x = 15,86");
  EXPECT_DOUBLE_EQ(expression.variables()[0].second, 15.86);
}

TEST(ExpressionSetVarTests, TrailingSpacesAllowed) {
  Expression expression("x");
  expression.parse();
  expression.set_var("x=7   ");
  EXPECT_DOUBLE_EQ(expression.variables()[0].second, 7.0);
}

TEST(ExpressionSetVarTests, EmptyInputThrows) {
  Expression expression("x");
  expression.parse();
  EXPECT_THROW(expression.set_var(""), std::invalid_argument);
}

TEST(ExpressionSetVarTests, NonExistingVariableThrows) {
  Expression expression("x");
  expression.parse();
  EXPECT_THROW(expression.set_var("y = 5"), std::invalid_argument);
  EXPECT_TRUE(expression.variables().is_empty());
}

TEST(ExpressionSetVarTests, SetVarBeforeParseThrows) {
  Expression expression("x");
  EXPECT_THROW(expression.set_var("x = 7"), std::invalid_argument);
  EXPECT_TRUE(expression.variables().is_empty());
}

TEST(ExpressionSetVarTests, NonLetterNameThrows) {
  Expression expression("x");
  expression.parse();
  EXPECT_THROW(expression.set_var("7 = 5"), std::invalid_argument);
}

TEST(ExpressionSetVarTests, MissingEqualsThrows) {
  Expression expression("x");
  expression.parse();
  EXPECT_THROW(expression.set_var("x 7"), std::invalid_argument);
}

TEST(ExpressionSetVarTests, MultiLetterNameThrows) {
  Expression expression("x");
  expression.parse();
  EXPECT_THROW(expression.set_var("xb = 5"), std::invalid_argument);
}

TEST(ExpressionSetVarTests, MissingValueThrows) {
  Expression expression("x");
  expression.parse();
  EXPECT_THROW(expression.set_var("x ="), std::invalid_argument);
}

TEST(ExpressionSetVarTests, InvalidValueThrows) {
  Expression expression("x");
  expression.parse();
  EXPECT_THROW(expression.set_var("x = abc"), std::invalid_argument);
}

TEST(ExpressionSetVarTests, SignOnlyValueThrows) {
  Expression expression("x");
  expression.parse();
  EXPECT_THROW(expression.set_var("x = -"), std::invalid_argument);
}

TEST(ExpressionSetVarTests, TrailingGarbageThrows) {
  Expression expression("x");
  expression.parse();
  EXPECT_THROW(expression.set_var("x = 5 extra"), std::invalid_argument);
}

TEST(ExpressionSetVarTests, OverflowThrows) {
  Expression expression("x");
  expression.parse();
  EXPECT_THROW(expression.set_var("x = " + std::string(400, '9')),
               std::out_of_range);
}

// Expression::reverse_polish_rec

TEST(ExpressionRpnTests, OperandsGoToOutput) {
  Expression expression("x+2");
  expression.parse();
  std::vector<std::string> expected = {"x", "2", "+"};
  EXPECT_EQ(rpn_names(expression.reverse_polish_rec()), expected);
}

TEST(ExpressionRpnTests, BracketExpression) {
  Expression expression("(x+5)*2");
  expression.parse();
  std::vector<std::string> expected = {"x", "5", "+", "2", "*"};
  EXPECT_EQ(rpn_names(expression.reverse_polish_rec()), expected);
}

TEST(ExpressionRpnTests, FunctionAfterClosingBracket) {
  Expression expression("sin(x)");
  expression.parse();
  std::vector<std::string> expected = {"x", "sin"};
  EXPECT_EQ(rpn_names(expression.reverse_polish_rec()), expected);
}

TEST(ExpressionRpnTests, NestedFunctions) {
  Expression expression("sin(cos(x))");
  expression.parse();
  std::vector<std::string> expected = {"x", "cos", "sin"};
  EXPECT_EQ(rpn_names(expression.reverse_polish_rec()), expected);
}

TEST(ExpressionRpnTests, UnaryMinus) {
  Expression expression("-x^2");
  expression.parse();
  std::vector<std::string> expected = {"x", "2", "^", "-"};
  EXPECT_EQ(rpn_names(expression.reverse_polish_rec()), expected);
}

TEST(ExpressionRpnTests, PowerRightAssociative) {
  Expression expression("2^3^2");
  expression.parse();
  std::vector<std::string> expected = {"2", "3", "2", "^", "^"};
  EXPECT_EQ(rpn_names(expression.reverse_polish_rec()), expected);
}

TEST(ExpressionRpnTests, LeftAssociativeEqualPriority) {
  Expression expression("1-2-3");
  expression.parse();
  std::vector<std::string> expected = {"1", "2", "-", "3", "-"};
  EXPECT_EQ(rpn_names(expression.reverse_polish_rec()), expected);
}

TEST(ExpressionRpnTests, DoesNotPopLowerPriority) {
  Expression expression("1+2*3");
  expression.parse();
  std::vector<std::string> expected = {"1", "2", "3", "*", "+"};
  EXPECT_EQ(rpn_names(expression.reverse_polish_rec()), expected);
}

// Expression::calculate

TEST(ExpressionCalculateTests, EmptyExpressionThrows) {
  Expression expression("");
  expression.parse();
  EXPECT_THROW(expression.calculate(), std::invalid_argument);
}

TEST(ExpressionCalculateTests, Constant) {
  Expression expression("42");
  expression.parse();
  EXPECT_DOUBLE_EQ(expression.calculate(), 42.0);
}

TEST(ExpressionCalculateTests, Variable) {
  Expression expression("x");
  expression.parse();
  expression.set_var("x = 7");
  EXPECT_DOUBLE_EQ(expression.calculate(), 7.0);
}

TEST(ExpressionCalculateTests, UnknownVariableThrows) {
  Expression expression("x+1");
  expression.parse();
  EXPECT_THROW(expression.calculate(), std::invalid_argument);
}

TEST(ExpressionCalculateTests, Plus) {
  Expression expression("2+3");
  expression.parse();
  EXPECT_DOUBLE_EQ(expression.calculate(), 5.0);
}

TEST(ExpressionCalculateTests, Minus) {
  Expression expression("5-2");
  expression.parse();
  EXPECT_DOUBLE_EQ(expression.calculate(), 3.0);
}

TEST(ExpressionCalculateTests, Multiply) {
  Expression expression("2*3");
  expression.parse();
  EXPECT_DOUBLE_EQ(expression.calculate(), 6.0);
}

TEST(ExpressionCalculateTests, Divide) {
  Expression expression("6/3");
  expression.parse();
  EXPECT_DOUBLE_EQ(expression.calculate(), 2.0);
}

TEST(ExpressionCalculateTests, Power) {
  Expression expression("2^3");
  expression.parse();
  EXPECT_DOUBLE_EQ(expression.calculate(), 8.0);
}

TEST(ExpressionCalculateTests, DivisionByZeroThrows) {
  Expression expression("1/0");
  expression.parse();
  EXPECT_THROW(expression.calculate(), std::invalid_argument);
}

TEST(ExpressionCalculateTests, UnaryMinus) {
  Expression expression("-5");
  expression.parse();
  EXPECT_DOUBLE_EQ(expression.calculate(), -5.0);
}

TEST(ExpressionCalculateTests, Function) {
  Expression expression("sin(0)");
  expression.parse();
  EXPECT_DOUBLE_EQ(expression.calculate(), 0.0);
}

TEST(ExpressionCalculateTests, RecalculateAfterVariableChange) {
  Expression expression("x*2");
  expression.parse();
  expression.set_var("x = 3");
  EXPECT_DOUBLE_EQ(expression.calculate(), 6.0);
  expression.set_var("x = 10");
  EXPECT_DOUBLE_EQ(expression.calculate(), 20.0);
}

// Taylor series functions

TEST(ExpressionTaylorTests, SinNormalRange) {
  Expression expression("sin(0.5)");
  expression.parse();
  EXPECT_NEAR(expression.calculate(), std::sin(0.5), 1e-12);
}

TEST(ExpressionTaylorTests, SinAboveHalfPi) {
  Expression expression("sin(2)");
  expression.parse();
  EXPECT_NEAR(expression.calculate(), std::sin(2.0), 1e-12);
}

TEST(ExpressionTaylorTests, SinBelowMinusHalfPi) {
  Expression expression("sin(-2)");
  expression.parse();
  EXPECT_NEAR(expression.calculate(), std::sin(-2.0), 1e-12);
}

TEST(ExpressionTaylorTests, SinPeriodicReduction) {
  Expression expression("sin(7)");
  expression.parse();
  EXPECT_NEAR(expression.calculate(), std::sin(7.0), 1e-12);
}

TEST(ExpressionTaylorTests, CosNormalRange) {
  Expression expression("cos(0.5)");
  expression.parse();
  EXPECT_NEAR(expression.calculate(), std::cos(0.5), 1e-12);
}

TEST(ExpressionTaylorTests, CosNegativeArgument) {
  Expression expression("cos(-1)");
  expression.parse();
  EXPECT_NEAR(expression.calculate(), std::cos(-1.0), 1e-12);
}

TEST(ExpressionTaylorTests, CosAboveHalfPi) {
  Expression expression("cos(2)");
  expression.parse();
  EXPECT_NEAR(expression.calculate(), std::cos(2.0), 1e-12);
}

TEST(ExpressionTaylorTests, TgPositive) {
  Expression expression("tg(0.5)");
  expression.parse();
  EXPECT_NEAR(expression.calculate(), std::tan(0.5), 1e-12);
}

TEST(ExpressionTaylorTests, TgPoleThrows) {
  Expression expression("tg(1.5707963267948966)");
  expression.parse();
  EXPECT_THROW(expression.calculate(), std::invalid_argument);
}

TEST(ExpressionTaylorTests, CtgPositive) {
  Expression expression("ctg(0.5)");
  expression.parse();
  EXPECT_NEAR(expression.calculate(), 1.0 / std::tan(0.5), 1e-12);
}

TEST(ExpressionTaylorTests, CtgPoleThrows) {
  Expression expression("ctg(0)");
  expression.parse();
  EXPECT_THROW(expression.calculate(), std::invalid_argument);
}

TEST(ExpressionTaylorTests, AbsNegative) {
  Expression expression("abs(-3)");
  expression.parse();
  EXPECT_DOUBLE_EQ(expression.calculate(), 3.0);
}

TEST(ExpressionTaylorTests, AbsNonNegative) {
  Expression expression("abs(3)");
  expression.parse();
  EXPECT_DOUBLE_EQ(expression.calculate(), 3.0);
}

TEST(ExpressionTaylorTests, LnPositive) {
  Expression expression("ln(7)");
  expression.parse();
  EXPECT_NEAR(expression.calculate(), std::log(7.0), 1e-12);
}

TEST(ExpressionTaylorTests, LnOne) {
  Expression expression("ln(1)");
  expression.parse();
  EXPECT_DOUBLE_EQ(expression.calculate(), 0.0);
}

TEST(ExpressionTaylorTests, LnNonPositiveThrows) {
  Expression expression("ln(0)");
  expression.parse();
  EXPECT_THROW(expression.calculate(), std::invalid_argument);
}

TEST(ExpressionTaylorTests, LogPositive) {
  Expression expression("log(100)");
  expression.parse();
  EXPECT_NEAR(expression.calculate(), 2.0, 1e-12);
}

TEST(ExpressionTaylorTests, LogNonPositiveThrows) {
  Expression expression("log(-1)");
  expression.parse();
  EXPECT_THROW(expression.calculate(), std::invalid_argument);
}

#endif  // EXPRESSION_TESTS
