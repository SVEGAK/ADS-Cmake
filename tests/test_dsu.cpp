// Copyright 2026 SVEGAK/Novikov R

#include <gtest/gtest.h>
#include <exception>

#include "../lib_disjoint_set_union/DSU.h"

#define DISJOINT_SET_UNION_TESTS_
#ifdef DISJOINT_SET_UNION_TESTS_

TEST(DSU, SizeConstructor) {
  DSU d(38);
  EXPECT_EQ(d.find(37), 37);
}

TEST(DSU, SizeZeroThrowConstructor) {
  EXPECT_THROW(DSU d(0), std::logic_error);
}

TEST(DSU, UnionSimplePassed) {  // Проверяются все 3 ветвления union_rank
  DSU d(10);
  d.union_rank(1, 3);
  EXPECT_EQ(d.find(1), 1);
  EXPECT_EQ(d.find(3), 1);
  EXPECT_EQ(d.find(5), 5);
  d.union_rank(1, 5);
  d.union_rank(1, 5);
  EXPECT_EQ(d.find(3), 1);
  d.union_rank(8, 9);
  d.union_rank(8, 7);
  d.union_rank(8, 6);
  d.union_rank(8, 4);
  d.union_rank(1, 8);
  EXPECT_EQ(d.find(1), 1);
}
TEST(DSU, FindThrowOutOfRange) {
  DSU d(3);
  EXPECT_THROW(d.find(7), std::out_of_range);
}
TEST(DSU, FindSelfParent) {
  DSU d(3);
  d.union_rank(1, 3);
  EXPECT_EQ(d.find(1), 1);
  EXPECT_EQ(d.find(3), 1);
}
#endif  // DISJOINT_SET_UNION_TESTS_
