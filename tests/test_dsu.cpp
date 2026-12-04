// Copyright 2026 SVEGAK/Novikov R

#include <gtest/gtest.h>
#include <exception>

#include "../lib_disjoint_set_union/DSU.h"

#define DISJOINT_SET_UNION_TESTS_
#ifdef DISJOINT_SET_UNION_TESTS_

TEST(DSU, SizeConstructor) {
  DSU d(38);
  EXPECT_EQ(d.find(38), 37);
}

TEST(DSU, SizeZeroThrowConstructor) {

  EXPECT_THROW(DSU d(0), std::logic_error);
}

TEST(DSU, UnionSimplePassed) {
  DSU d(10);
  d.union_rank(1, 3);
  EXPECT_EQ(d.find(1), 0);
  EXPECT_EQ(d.find(3), 0);
  EXPECT_EQ(d.find(5), 4);
  d.union_rank(1, 5);
  EXPECT_EQ(d.find(3), 0);
  d.union_rank(8, 9);
  d.union_rank(8, 7);
  d.union_rank(8, 6);
  d.union_rank(8, 4);
  d.union_rank(8, 1);
  EXPECT_EQ(d.find(1), 0);
}

#endif  // DISJOINT_SET_UNION_TESTS_