// Copyright 2026 SVEGAK/Novikov R

#include <gtest/gtest.h>
#define STACK_ON_MASS_TESTS

#ifdef STACK_ON_MASS_TESTS
#include <algorithm>
#include <string>

#include "../lib_stack_on_mass/stack_on_mass.h"
TEST(TStackOnMassTests, ZeroSizeThrows) {
  EXPECT_THROW(TStackOnMass<int>(0), std::invalid_argument);
}

TEST(TStackOnMassTests, InitialState) {
  TStackOnMass<int> s(5);
  EXPECT_TRUE(s.is_empty());
  EXPECT_FALSE(s.is_full());
}

TEST(TStackOnMassTests, CopyConstructor) {
  TStackOnMass<int> s(3);
  s.push(1);
  s.push(2);
  s.push(3);
  EXPECT_TRUE(s.is_full());
  EXPECT_FALSE(s.is_empty());
  TStackOnMass<int> copy(s);
  EXPECT_TRUE(copy.is_full());
  EXPECT_FALSE(copy.is_empty());
}

TEST(TStackOnMassTests, Push) {
  TStackOnMass<int> s(5);
  s.push(10);
  EXPECT_FALSE(s.is_empty());
  EXPECT_FALSE(s.is_full());
  EXPECT_EQ(s.top(), 10);
  EXPECT_EQ(s.size(), 1);
}

TEST(TStackOnMassTests, PushUntilFull) {
  TStackOnMass<int> s(3);
  s.push(1);
  s.push(2);
  s.push(3);
  EXPECT_TRUE(s.is_full());
  EXPECT_FALSE(s.is_empty());
}

TEST(TStackOnMassTests, PushOnFullThrows) {
  TStackOnMass<int> s(1);
  s.push(1);
  EXPECT_THROW(s.push(2), std::logic_error);
}

TEST(TStackOnMassTests, PopFromEmptyThrows) {
  TStackOnMass<int> s(3);
  EXPECT_THROW(s.pop(), std::logic_error);
}

TEST(TStackOnMassTests, PopAfterPartialPush) {
  TStackOnMass<int> s(4);
  s.push(1);
  s.push(2);
  EXPECT_EQ(s.pop(), 2);
  EXPECT_EQ(s.top(), 1);
  s.push(3);
  EXPECT_EQ(s.top(), 3);
  EXPECT_FALSE(s.is_full());
}

TEST(TStackOnMassTests, TopOnEmptyThrows) {
  TStackOnMass<int> s(3);
  EXPECT_THROW(s.top(), std::logic_error);
}

TEST(TStackOnMassTests, TopReturnsReference) {
  TStackOnMass<int> s(3);
  s.push(5);
  s.top() = 7;
  EXPECT_EQ(s.top(), 7);
  EXPECT_EQ(s.pop(), 7);
}

TEST(TStackOnMassTests, SingleElement) {
  TStackOnMass<int> s(3);
  s.push(42);
  EXPECT_EQ(s.bottom(), 42);
  EXPECT_EQ(s.top(), 42);
}

TEST(TStackOnMassTests, ReturnsOldestNotTop) {
  TStackOnMass<int> s(5);
  s.push(1);
  s.push(2);
  s.push(3);
  EXPECT_EQ(s.bottom(), 1);  // самый старый
  EXPECT_EQ(s.top(), 3);     // самый новый
}

TEST(TStackOnMassTests, EmptyThrows) {
  TStackOnMass<int> s(3);
  EXPECT_THROW(s.bottom(), std::logic_error);
}

#endif  // STACK_ON_MASS_TESTS
