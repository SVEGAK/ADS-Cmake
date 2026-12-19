// Copyright 2026 SVEGAK/Novikov R

#include <gtest/gtest.h>

#define ALGORITHMS_TESTS

#ifdef ALGORITHMS_TESTS
#define EPSILON 0.000001

#include <string>
#include <iostream>
#include "../lib_algorithms/algorithms.cpp"  // NOLINT(build/include)

TEST(TestEasyExampleLib, can_div) {
  // Arrange
  int x = 10;
  int y = 2;

  // Act & Assert
  ASSERT_NO_THROW(division(x, y));
}

TEST(TestEasyExampleLib, can_div_correctly) {
  // Arrange
  int x = 6;
  int y = 2;

  // Act
  int actual_result = division(x, y);

  // Assert
  int expected_result = 3;
  EXPECT_EQ(expected_result, actual_result);
}

TEST(TestEasyExampleLib, can_div_correctly_with_remainder) {
  // Arrange
  int x = 5;
  int y = 4;

  // Act
  float actual_result = division(x, y);

  // Assert
  float expected_result = 1.25;
  EXPECT_NEAR(expected_result, actual_result, EPSILON);
}

TEST(TestEasyExampleLib, throw_when_try_div_by_zero) {
  // Arrange
  int x = 10;
  int y = 0;

  // Act & Assert
  ASSERT_ANY_THROW(division(x, y));
}

TEST(TestCheckBreckets, empty_string) {
  std::string input = "";
  EXPECT_THROW(check_breckets(input), std::invalid_argument);
}
TEST(TestCheckBreckets, correct_brekets) {
  std::string input = "( [ { } ] )";
  EXPECT_TRUE(check_breckets(input));
}
TEST(TestCheckBreckets, uncorrect_breket) {
  std::string input = "( [ { } ] ]";
  EXPECT_FALSE(check_breckets(input));
}
TEST(TestCheckBreckets, extra_closed_brekets) {
  std::string input = "( [ { } ] ) )";
  EXPECT_FALSE(check_breckets(input));
}
TEST(TestCheckBreckets, extra_opened_brekets) {
  std::string input = "( [ { } ] ) (";
  EXPECT_FALSE(check_breckets(input));
}
TEST(TestEratosthenes, ExampleN) {
  const size_t N = 22;
  const std::string expected = "{ 2, 3, 5, 7, 11, 13, 17, 19 }";

  std::ostringstream oss;
  oss << Eratosthenes(N);

  EXPECT_EQ(oss.str(), expected);
}
#endif  // ALGORITHMS_TESTS
