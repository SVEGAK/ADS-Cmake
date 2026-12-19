// Copyright 2026 SVEGAK/Novikov R

#include <gtest/gtest.h>
#define MULTISTACK_TESTS

#ifdef MULTISTACK_TESTS
#include <algorithm>
#include <stdexcept>
#include <utility>

#include "../lib_multistack/multistack.h"

TEST(MultistackTest, ConstructorThrowsWhenStacksCountIsZero) {
  EXPECT_THROW(Multistack<int>(0, 5), std::invalid_argument);
}

TEST(MultistackTest, ConstructorThrowsWhenCapacityIsZero) {
  EXPECT_THROW(Multistack<int>(2, 0), std::invalid_argument);
}

TEST(MultistackTest, ConstructorSplitsCapacityWithoutRemainder) {
  Multistack<int> ms(2, 4);
  EXPECT_TRUE(ms.is_stack_empty(0));
  EXPECT_TRUE(ms.is_stack_empty(1));
  EXPECT_FALSE(ms.is_stack_full(0));
  EXPECT_FALSE(ms.is_stack_full(1));

  ms.push(1, 0);
  ms.push(2, 0);
  EXPECT_TRUE(ms.is_stack_full(0));
  EXPECT_FALSE(ms.is_stack_full(1));

  ms.push(3, 1);
  ms.push(4, 1);
  EXPECT_TRUE(ms.is_stack_full(1));
}

TEST(MultistackTest, ConstructorSplitsCapacityWithRemainder) {
  Multistack<int> ms(3, 5);
  ms.push(1, 0);
  EXPECT_FALSE(ms.is_stack_full(0));
  ms.push(2, 0);
  EXPECT_TRUE(ms.is_stack_full(0));

  ms.push(3, 1);
  ms.push(4, 1);
  EXPECT_TRUE(ms.is_stack_full(1));

  ms.push(5, 2);
  EXPECT_TRUE(ms.is_stack_full(2));
}

TEST(MultistackTest, ConstructorCreatesZeroSizeStack) {
  Multistack<int> ms(3, 2);
  EXPECT_TRUE(ms.is_stack_empty(2));
  EXPECT_TRUE(ms.is_stack_full(2));
  EXPECT_EQ(ms.size(2), 0u);
  EXPECT_THROW(ms.top(2), std::logic_error);
}

TEST(MultistackTest, CopyConstructorCopiesDataAndBoundaries) {
  Multistack<int> src(2, 4);
  src.push(1, 0);
  src.push(2, 0);
  src.push(3, 1);

  Multistack<int> copy(src);
  EXPECT_EQ(copy.size(0), 2u);
  EXPECT_EQ(copy.size(1), 1u);
  EXPECT_EQ(copy.top(0), 2);
  EXPECT_EQ(copy.bottom(0), 1);
  EXPECT_EQ(copy.top(1), 3);

  copy.push(4, 1);
  EXPECT_EQ(copy.top(1), 4);
  EXPECT_EQ(src.size(1), 1u);
  EXPECT_EQ(src.top(1), 3);
}

TEST(MultistackTest, MoveConstructorTransfersData) {
  Multistack<int> src(2, 4);
  src.push(5, 0);
  src.push(6, 1);

  Multistack<int> moved(std::move(src));
  EXPECT_EQ(moved.size(0), 1u);
  EXPECT_EQ(moved.size(1), 1u);
  EXPECT_EQ(moved.top(0), 5);
  EXPECT_EQ(moved.top(1), 6);
  EXPECT_TRUE(src.is_empty());
  EXPECT_THROW(src.size(0), std::out_of_range);

  moved.push(7, 1);
  EXPECT_EQ(moved.top(1), 7);
}

TEST(MultistackTest, DestructorReleasesResources) {
  EXPECT_NO_THROW({
    Multistack<int> ms(2, 4);
    ms.push(1, 0);
    ms.push(2, 1);
  });
}

TEST(MultistackTest, CopyAssignmentCopiesDataDeeply) {
  Multistack<int> src(2, 4);
  src.push(1, 0);
  src.push(2, 1);

  Multistack<int> dst(2, 4);
  dst.push(9, 0);
  dst = src;
  EXPECT_EQ(dst.size(0), 1u);
  EXPECT_EQ(dst.size(1), 1u);
  EXPECT_EQ(dst.top(0), 1);
  EXPECT_EQ(dst.top(1), 2);

  dst.push(3, 0);
  EXPECT_EQ(dst.top(0), 3);
  EXPECT_EQ(src.size(0), 1u);
  EXPECT_EQ(src.top(0), 1);
}

TEST(MultistackTest, CopyAssignmentHandlesSelfAssignment) {
  Multistack<int> ms(2, 4);
  ms.push(1, 0);
  ms.push(2, 1);

  Multistack<int>& alias = ms;
  ms = alias;
  EXPECT_EQ(ms.size(0), 1u);
  EXPECT_EQ(ms.size(1), 1u);
  EXPECT_EQ(ms.top(0), 1);
  EXPECT_EQ(ms.top(1), 2);
}

TEST(MultistackTest, MoveAssignmentReplacesOldData) {
  Multistack<int> src(2, 4);
  src.push(1, 0);
  src.push(2, 1);

  Multistack<int> dst(2, 4);
  dst.push(9, 0);
  dst = std::move(src);
  EXPECT_EQ(dst.size(0), 1u);
  EXPECT_EQ(dst.size(1), 1u);
  EXPECT_EQ(dst.top(0), 1);
  EXPECT_EQ(dst.top(1), 2);
  EXPECT_TRUE(src.is_empty());

  dst.push(3, 1);
  EXPECT_EQ(dst.top(1), 3);
}

TEST(MultistackTest, MoveAssignmentHandlesSelfAssignment) {
  Multistack<int> ms(2, 4);
  ms.push(1, 0);
  ms.push(2, 1);

  Multistack<int>& alias = ms;
  ms = std::move(alias);
  EXPECT_EQ(ms.size(0), 1u);
  EXPECT_EQ(ms.size(1), 1u);
  EXPECT_EQ(ms.top(0), 1);
  EXPECT_EQ(ms.top(1), 2);
}

TEST(MultistackTest, PushToNotFullStack) {
  Multistack<int> ms(2, 4);
  ms.push(10, 0);
  ms.push(20, 0);
  ms.push(30, 1);

  EXPECT_EQ(ms.size(0), 2u);
  EXPECT_EQ(ms.top(0), 20);
  EXPECT_EQ(ms.bottom(0), 10);
  EXPECT_EQ(ms.size(1), 1u);
  EXPECT_EQ(ms.top(1), 30);
}

TEST(MultistackTest, PushThrowsOnInvalidStackIndex) {
  Multistack<int> ms(2, 4);
  EXPECT_THROW(ms.push(1, 2), std::out_of_range);
  EXPECT_THROW(ms.push(1, 100), std::out_of_range);
}

TEST(MultistackTest, PushThrowsOverflowWhenFull) {
  Multistack<int> ms(2, 2);
  ms.push(1, 0);
  ms.push(2, 1);
  EXPECT_THROW(ms.push(3, 0), std::overflow_error);
}

TEST(MultistackTest, PushRepacksFreeCellFromRight) {
  Multistack<int> ms(3, 9);
  ms.push(1, 0);
  ms.push(2, 0);
  ms.push(3, 0);
  ms.push(4, 1);
  ms.push(5, 1);
  ms.push(6, 1);
  ms.push(7, 2);
  ms.push(8, 2);
  ms.push(9, 0);

  EXPECT_EQ(ms.size(0), 4u);
  EXPECT_EQ(ms.size(1), 3u);
  EXPECT_EQ(ms.size(2), 2u);
  EXPECT_EQ(ms.top(0), 9);
  EXPECT_EQ(ms.top(1), 6);
  EXPECT_EQ(ms.bottom(1), 4);
  EXPECT_EQ(ms.top(2), 8);
  EXPECT_EQ(ms.bottom(2), 7);
}

TEST(MultistackTest, PushRepacksFreeCellFromLeft) {
  Multistack<int> ms(3, 9);
  ms.push(1, 0);
  ms.push(2, 0);
  ms.push(3, 1);
  ms.push(4, 1);
  ms.push(5, 1);
  ms.push(6, 2);
  ms.push(7, 2);
  ms.push(8, 2);
  ms.push(9, 2);

  EXPECT_EQ(ms.size(0), 2u);
  EXPECT_EQ(ms.size(1), 3u);
  EXPECT_EQ(ms.size(2), 4u);
  EXPECT_EQ(ms.top(0), 2);
  EXPECT_EQ(ms.top(1), 5);
  EXPECT_EQ(ms.bottom(1), 3);
  EXPECT_EQ(ms.top(2), 9);
  EXPECT_EQ(ms.bottom(2), 6);
}

TEST(MultistackTest, PushRepacksManyFreeCellsLeft) {
  Multistack<int> ms(3, 14);
  ms.push(3, 0);
  ms.push(4, 0);
  ms.push(4, 2);
  ms.push(9, 2);
  ms.push(8, 2);
  ms.push(4, 2);
  ms.push(5, 2);

  EXPECT_EQ(ms.size(0), 2u);
  EXPECT_EQ(ms.size(1), 0u);
  EXPECT_EQ(ms.size(2), 5u);
  EXPECT_TRUE(ms.is_stack_empty(1));
  EXPECT_EQ(ms.top(0), 4);
  EXPECT_EQ(ms.bottom(0), 3);
  EXPECT_EQ(ms.top(2), 5);
  EXPECT_EQ(ms.bottom(2), 4);
  EXPECT_EQ(ms.pop(2), 5);
  EXPECT_EQ(ms.pop(2), 4);
  EXPECT_EQ(ms.pop(2), 8);
  EXPECT_EQ(ms.pop(2), 9);
  EXPECT_EQ(ms.pop(2), 4);
}

TEST(MultistackTest, PushRepacksManyFreeCellsLeftStopsAtNeighbor) {
  Multistack<int> ms(3, 9);
  ms.push(1, 0);
  ms.push(2, 0);
  ms.push(3, 1);
  ms.push(4, 2);
  ms.push(5, 2);
  ms.push(6, 2);
  ms.push(7, 2);

  EXPECT_EQ(ms.size(0), 2u);
  EXPECT_EQ(ms.size(1), 1u);
  EXPECT_EQ(ms.size(2), 4u);
  EXPECT_EQ(ms.top(0), 2);
  EXPECT_EQ(ms.top(1), 3);
  EXPECT_EQ(ms.top(2), 7);
  EXPECT_EQ(ms.bottom(2), 4);
}

TEST(MultistackTest, PushRepacksManyFreeCellsRightAbsorbs) {
  Multistack<int> ms(3, 12);
  ms.push(1, 0);
  ms.push(2, 0);
  ms.push(3, 0);
  ms.push(4, 0);
  ms.push(5, 1);
  ms.push(6, 1);
  ms.push(7, 2);
  ms.push(8, 2);
  ms.push(9, 2);
  ms.push(10, 2);
  ms.push(11, 0);

  EXPECT_EQ(ms.size(0), 5u);
  EXPECT_EQ(ms.size(1), 2u);
  EXPECT_EQ(ms.size(2), 4u);
  EXPECT_EQ(ms.top(0), 11);
  EXPECT_EQ(ms.bottom(0), 1);
  EXPECT_EQ(ms.top(1), 6);
  EXPECT_EQ(ms.bottom(1), 5);
  EXPECT_EQ(ms.top(2), 10);
}

TEST(MultistackTest, PushRepacksManyFreeCellsRightCascades) {
  Multistack<int> ms(3, 9);
  ms.push(1, 0);
  ms.push(2, 0);
  ms.push(3, 0);
  ms.push(4, 1);
  ms.push(5, 1);
  ms.push(6, 1);
  ms.push(7, 2);
  ms.push(8, 0);

  EXPECT_EQ(ms.size(0), 4u);
  EXPECT_EQ(ms.size(1), 3u);
  EXPECT_EQ(ms.size(2), 1u);
  EXPECT_EQ(ms.top(0), 8);
  EXPECT_EQ(ms.bottom(0), 1);
  EXPECT_EQ(ms.top(1), 6);
  EXPECT_EQ(ms.bottom(1), 4);
  EXPECT_EQ(ms.top(2), 7);
}

TEST(MultistackTest, PushRepacksManyFreeCellsRightThroughZeroStack) {
  Multistack<int> ms(4, 5);
  ms.push(1, 0);
  ms.push(2, 0);
  ms.push(3, 0);
  ms.push(4, 0);

  EXPECT_EQ(ms.size(0), 4u);
  EXPECT_EQ(ms.top(0), 4);
  EXPECT_EQ(ms.bottom(0), 1);
  EXPECT_EQ(ms.size(1), 0u);
  EXPECT_EQ(ms.size(2), 0u);
  EXPECT_EQ(ms.size(3), 0u);
}

TEST(MultistackTest, PushRepacksManyFreeCellsLeftFallback) {
  Multistack<int> ms(3, 3);
  ms.push(1, 2);
  ms.push(2, 2);

  EXPECT_EQ(ms.size(0), 0u);
  EXPECT_EQ(ms.size(1), 0u);
  EXPECT_EQ(ms.size(2), 2u);
  EXPECT_EQ(ms.top(2), 2);
  EXPECT_EQ(ms.bottom(2), 1);
}

TEST(MultistackTest, PopThrowsOnInvalidStackIndex) {
  Multistack<int> ms(2, 4);
  EXPECT_THROW(ms.pop(2), std::out_of_range);
}

TEST(MultistackTest, PopThrowsOnEmptyStack) {
  Multistack<int> ms(2, 4);
  EXPECT_THROW(ms.pop(0), std::logic_error);
}

TEST(MultistackTest, PopReturnsElementsInOrder) {
  Multistack<int> ms(2, 4);
  ms.push(1, 0);
  ms.push(2, 0);
  ms.push(3, 1);

  EXPECT_EQ(ms.pop(0), 2);
  EXPECT_EQ(ms.size(0), 1u);
  EXPECT_EQ(ms.top(0), 1);
  EXPECT_EQ(ms.pop(1), 3);
  EXPECT_TRUE(ms.is_stack_empty(1));
  EXPECT_EQ(ms.pop(0), 1);
  EXPECT_TRUE(ms.is_stack_empty(0));
}

TEST(MultistackTest, TopThrowsOnInvalidStackIndex) {
  Multistack<int> ms(2, 4);
  EXPECT_THROW(ms.top(2), std::out_of_range);
}

TEST(MultistackTest, TopThrowsOnEmptyStack) {
  Multistack<int> ms(2, 4);
  EXPECT_THROW(ms.top(0), std::logic_error);
}

TEST(MultistackTest, TopReturnsReference) {
  Multistack<int> ms(2, 4);
  ms.push(5, 0);
  ms.top(0) = 7;
  EXPECT_EQ(ms.top(0), 7);
  EXPECT_EQ(ms.pop(0), 7);
}

TEST(MultistackTest, BottomThrowsOnInvalidStackIndex) {
  Multistack<int> ms(2, 4);
  EXPECT_THROW(ms.bottom(2), std::out_of_range);
}

TEST(MultistackTest, BottomThrowsOnEmptyStack) {
  Multistack<int> ms(2, 4);
  EXPECT_THROW(ms.bottom(0), std::logic_error);
}

TEST(MultistackTest, BottomReturnsReference) {
  Multistack<int> ms(2, 4);
  ms.push(1, 0);
  ms.push(2, 0);
  ms.push(3, 0);
  ms.push(4, 0);
  ms.bottom(0) = 10;
  EXPECT_EQ(ms.bottom(0), 10);
  EXPECT_EQ(ms.top(0), 4);
  EXPECT_EQ(ms.pop(0), 4);
  EXPECT_EQ(ms.pop(0), 3);
  EXPECT_EQ(ms.pop(0), 2);
  EXPECT_EQ(ms.pop(0), 10);
}

TEST(MultistackTest, SizeThrowsOnInvalidStackIndex) {
  Multistack<int> ms(2, 4);
  EXPECT_THROW(ms.size(2), std::out_of_range);
}

TEST(MultistackTest, SizeReturnsElementCount) {
  Multistack<int> ms(2, 4);
  EXPECT_EQ(ms.size(0), 0u);
  ms.push(1, 0);
  ms.push(2, 0);
  EXPECT_EQ(ms.size(0), 2u);
  ms.pop(0);
  EXPECT_EQ(ms.size(0), 1u);
}

TEST(MultistackTest, ConstTopThrowsOnInvalidStackIndex) {
  const Multistack<int> ms(2, 4);
  EXPECT_THROW(ms.top(2), std::out_of_range);
}

TEST(MultistackTest, ConstTopThrowsOnEmptyStack) {
  const Multistack<int> ms(2, 4);
  EXPECT_THROW(ms.top(0), std::logic_error);
}

TEST(MultistackTest, ConstTopReturnsConstReference) {
  Multistack<int> ms(2, 4);
  ms.push(8, 0);
  const Multistack<int>& cms = ms;
  const int& value = cms.top(0);
  EXPECT_EQ(value, 8);
}

TEST(MultistackTest, IsEmptyChecksAllStacks) {
  Multistack<int> ms(2, 4);
  EXPECT_TRUE(ms.is_empty());
  ms.push(1, 1);
  EXPECT_FALSE(ms.is_empty());
  ms.pop(1);
  EXPECT_TRUE(ms.is_empty());
  ms.push(2, 0);
  EXPECT_FALSE(ms.is_empty());
}

TEST(MultistackTest, IsStackEmptyChecksStack) {
  Multistack<int> ms(2, 4);
  EXPECT_TRUE(ms.is_stack_empty(0));
  ms.push(1, 0);
  EXPECT_FALSE(ms.is_stack_empty(0));
  EXPECT_TRUE(ms.is_stack_empty(1));
  ms.pop(0);
  EXPECT_TRUE(ms.is_stack_empty(0));
}

TEST(MultistackTest, IsFullChecksAllStacks) {
  Multistack<int> ms(2, 4);
  EXPECT_FALSE(ms.is_full());
  ms.push(1, 0);
  ms.push(2, 0);
  EXPECT_FALSE(ms.is_full());
  ms.push(3, 1);
  ms.push(4, 1);
  EXPECT_TRUE(ms.is_full());
}

TEST(MultistackTest, IsStackFullChecksStack) {
  Multistack<int> ms(2, 4);
  EXPECT_FALSE(ms.is_stack_full(0));
  ms.push(1, 0);
  EXPECT_FALSE(ms.is_stack_full(0));
  ms.push(2, 0);
  EXPECT_TRUE(ms.is_stack_full(0));
  EXPECT_FALSE(ms.is_stack_full(1));
}

#endif  // MULTISTACK_TESTS
