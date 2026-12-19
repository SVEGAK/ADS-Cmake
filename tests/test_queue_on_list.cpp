// Copyright 2026 SVEGAK/Novikov R
#include <gtest/gtest.h>
#define QUEUE_ON_LIST_TESTS

#ifdef QUEUE_ON_LIST_TESTS
#include <algorithm>
#include <stdexcept>

#include "../lib_queue_on_list/queue_on_list.h"

TEST(TQueueOnListTest, InitConstructor) {
  TQueueOnList<int> q;
  EXPECT_TRUE(q.is_empty());
  EXPECT_EQ(q.size(), 0u);
}

TEST(TQueueOnListTest, CopyConstructor) {
  TQueueOnList<int> q;
  q.enqueue(1);
  q.enqueue(2);
  q.enqueue(3);

  TQueueOnList<int> copy(q);
  EXPECT_EQ(copy.size(), q.size());
  EXPECT_EQ(copy.front(), q.front());
  EXPECT_EQ(copy.back(), q.back());
  EXPECT_FALSE(copy.is_empty());
}

TEST(TQueueOnListTest, Enqueue) {
  TQueueOnList<int> q;
  q.enqueue(1);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 1);

  q.enqueue(2);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 2);

  q.enqueue(3);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 3);
}

TEST(TQueueOnListTest, Dequeue) {
  TQueueOnList<int> q;
  q.enqueue(1);
  q.enqueue(2);

  EXPECT_EQ(q.dequeue(), 1);
  EXPECT_EQ(q.size(), 1u);
  EXPECT_EQ(q.front(), 2);

  EXPECT_EQ(q.dequeue(), 2);
  EXPECT_EQ(q.size(), 0u);
  EXPECT_TRUE(q.is_empty());
}

TEST(TQueueOnListTest, DequeueEmptyThrow) {
  TQueueOnList<int> q;
  EXPECT_THROW(q.dequeue(), std::logic_error);
}

TEST(TQueueOnListTest, Front) {
  TQueueOnList<int> q;
  q.enqueue(1);
  q.enqueue(2);

  EXPECT_EQ(q.front(), 1);
  const TQueueOnList<int>& cq = q;
  EXPECT_EQ(cq.front(), 1);
}

TEST(TQueueOnListTest, Back) {
  TQueueOnList<int> q;
  q.enqueue(1);
  q.enqueue(2);

  EXPECT_EQ(q.back(), 2);
  const TQueueOnList<int>& cq = q;
  EXPECT_EQ(cq.back(), 2);
}

// size и is_empty проверены в остальных тестах

#endif  // QUEUE_ON_LIST_TESTS
