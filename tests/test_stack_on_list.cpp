// Copyright 2026 SVEGAK/Novikov R

#include <gtest/gtest.h>
#define STACK_ON_LIST_TESTS

#ifdef STACK_ON_LIST_TESTS

#include <algorithm>
#include <string>

#include "../lib_stack_on_list/stack_on_list.h"

TEST(TStackOnListTests, InitialState) {
  TStackOnList<int> s;
  EXPECT_TRUE(s.is_empty());
}

TEST(TStackOnListTests, CopyConstructor) {
  TStackOnList<int> s;
  s.push(1);
  s.push(2);
  s.push(3);
  EXPECT_FALSE(s.is_empty());
  TStackOnList<int> copy(s);
  EXPECT_FALSE(copy.is_empty());
}

TEST(TStackOnListTests, Push) {
  TStackOnList<int> s;
  s.push(10);
  EXPECT_FALSE(s.is_empty());
  EXPECT_EQ(s.top(), 10);
  EXPECT_EQ(s.size(), 1);
}

TEST(TStackOnListTests, PushUntilNotEmpty) {
  TStackOnList<int> s;
  s.push(1);
  s.push(2);
  s.push(3);
  EXPECT_FALSE(s.is_empty());
}

TEST(TStackOnListTests, PopFromEmptyThrows) {
  TStackOnList<int> s;
  EXPECT_THROW(s.pop(), std::logic_error);
}

TEST(TStackOnListTests, PopAfterPartialPush) {
  TStackOnList<int> s;
  s.push(1);
  s.push(2);
  EXPECT_EQ(s.pop(), 2);
  EXPECT_EQ(s.top(), 1);
  s.push(3);
  EXPECT_EQ(s.top(), 3);
}

TEST(TStackOnListTests, TopOnEmptyThrows) {
  TStackOnList<int> s;
  EXPECT_THROW(s.top(), std::logic_error);
}

TEST(TStackOnListTests, TopReturnsReference) {
  TStackOnList<int> s;
  s.push(5);
  s.top() = 7;
  EXPECT_EQ(s.top(), 7);
  EXPECT_EQ(s.pop(), 7);
}
#endif  // STACK_ON_LIST_TESTS
