// Copyright 2026 SVEGAK/Novikov R
#include <gtest/gtest.h>
#define QUEUE_TESTS

#ifdef QUEUE_TESTS
#include <algorithm>
#include <stdexcept>

#include "../lib_queue/queue.h"

TEST(TQueueOnStacksTest, ConstructorWithSize) {
  TQueueOnStacks<int> q(2);
  EXPECT_TRUE(q.is_empty());
  EXPECT_EQ(q.size(), 0u);
}

TEST(TQueueOnStacksTest, CopyConstructor) {
  TQueueOnStacks<int> q(2);
  q.enqueue(1);
  q.enqueue(2);
  q.enqueue(3);  // transfer: _out = {1, 2}, _in = {3}

  TQueueOnStacks<int> copy(q);
  EXPECT_EQ(copy.size(), q.size());
  EXPECT_EQ(copy.front(), q.front());
  EXPECT_EQ(copy.back(), q.back());
  EXPECT_FALSE(copy.is_empty());
}

// _in заполнен, _out пуст -> transfer, затем push
TEST(TQueueOnStacksTest, EnqueueWhenInFullOutEmpty) {
  TQueueOnStacks<int> q(2);
  q.enqueue(1);
  q.enqueue(2);
  EXPECT_EQ(q.size(), 2u);
  EXPECT_FALSE(q.is_full());  // _out пуст

  q.enqueue(3);  // transfer + push
  EXPECT_EQ(q.size(), 3u);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 3);
}

// _in заполнен, _out не пуст -> transfer ничего не делает -> исключение
TEST(TQueueOnStacksTest, EnqueueWhenFullEvenAfterTransfer) {
  TQueueOnStacks<int> q(2);
  q.enqueue(1);
  q.enqueue(2);
  q.enqueue(3);  // transfer: _out = {1, 2}, _in = {3}
  q.enqueue(4);  // _in заполнен, _out не пуст => is_full() == true

  EXPECT_TRUE(q.is_full());
  EXPECT_THROW(q.enqueue(5), std::logic_error);
}

// _in не заполнен -> обычный push
TEST(TQueueOnStacksTest, EnqueueWhenInNotFull) {
  TQueueOnStacks<int> q(2);
  q.enqueue(1);
  EXPECT_EQ(q.size(), 1u);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 1);
}

// _out не пуст -> pop из _out
TEST(TQueueOnStacksTest, DequeueFromOut) {
  TQueueOnStacks<int> q(2);
  q.enqueue(1);
  q.enqueue(2);
  q.enqueue(3);  // _out = {1, 2}, _in = {3}

  EXPECT_EQ(q.dequeue(), 1);
  EXPECT_EQ(q.size(), 2u);
  EXPECT_EQ(q.front(), 2);
}

// _out пуст, _in не пуст -> transfer + pop
TEST(TQueueOnStacksTest, DequeueTransferFromIn) {
  TQueueOnStacks<int> q(2);
  q.enqueue(1);
  q.enqueue(2);

  EXPECT_EQ(q.dequeue(), 1);
  EXPECT_EQ(q.size(), 1u);
  EXPECT_EQ(q.front(), 2);
}

// _out и _in пусты -> исключение
TEST(TQueueOnStacksTest, DequeueEmpty) {
  TQueueOnStacks<int> q(2);
  EXPECT_THROW(q.dequeue(), std::logic_error);
}

// _out не пуст
TEST(TQueueOnStacksTest, FrontFromOut) {
  TQueueOnStacks<int> q(2);
  q.enqueue(1);
  q.enqueue(2);
  q.enqueue(3);  // _out = {1, 2}, _in = {3}

  EXPECT_EQ(q.front(), 1);
  const TQueueOnStacks<int>& cq = q;
  EXPECT_EQ(cq.front(), 1);
}

// _out пуст, _in не пуст -> _in.bottom()
TEST(TQueueOnStacksTest, FrontFromInBottom) {
  TQueueOnStacks<int> q(2);
  q.enqueue(1);
  q.enqueue(2);

  EXPECT_EQ(q.front(), 1);
  const TQueueOnStacks<int>& cq = q;
  EXPECT_EQ(cq.front(), 1);
}

// очередь пуста исключение
TEST(TQueueOnStacksTest, FrontEmpty) {
  TQueueOnStacks<int> q(2);
  EXPECT_THROW(q.front(), std::logic_error);

  const TQueueOnStacks<int>& cq = q;
  EXPECT_THROW(cq.front(), std::logic_error);
}

// _in не пуст _in.top()
TEST(TQueueOnStacksTest, BackFromInTop) {
  TQueueOnStacks<int> q(2);
  q.enqueue(1);
  q.enqueue(2);

  EXPECT_EQ(q.back(), 2);
  const TQueueOnStacks<int>& cq = q;
  EXPECT_EQ(cq.back(), 2);
}

// _in пуст, _out не пуст _out.bottom()
TEST(TQueueOnStacksTest, BackFromOutBottom) {
  TQueueOnStacks<int> q(2);
  q.enqueue(1);
  q.enqueue(2);
  q.enqueue(3);  // _out = {1, 2}, _in = {3}
  q.enqueue(4);  // _in = {3, 4}

  q.dequeue();  // 1
  q.dequeue();  // 2, transfer _in -> _out, pop 3 => _out = {4}, _in пуст

  EXPECT_FALSE(q.is_empty());
  EXPECT_EQ(q.back(), 4);
  const TQueueOnStacks<int>& cq = q;
  EXPECT_EQ(cq.back(), 4);
}

// очередь пуста -> исключение
TEST(TQueueOnStacksTest, BackEmpty) {
  TQueueOnStacks<int> q(2);
  EXPECT_THROW(q.back(), std::logic_error);

  const TQueueOnStacks<int>& cq = q;
  EXPECT_THROW(cq.back(), std::logic_error);
}

TEST(TQueueOnStacksTest, Size) {
  TQueueOnStacks<int> q(2);
  EXPECT_EQ(q.size(), 0u);

  q.enqueue(1);
  EXPECT_EQ(q.size(), 1u);

  q.enqueue(2);
  EXPECT_EQ(q.size(), 2u);

  q.enqueue(3);  // transfer
  EXPECT_EQ(q.size(), 3u);

  q.dequeue();
  EXPECT_EQ(q.size(), 2u);
}

TEST(TQueueOnStacksTest, IsEmptyTrue) {
  TQueueOnStacks<int> q(2);
  EXPECT_TRUE(q.is_empty());
}

TEST(TQueueOnStacksTest, IsEmptyFalse) {
  TQueueOnStacks<int> q(2);
  q.enqueue(1);
  EXPECT_FALSE(q.is_empty());
}

TEST(TQueueOnStacksTest, IsFullTrue) {
  TQueueOnStacks<int> q(2);
  q.enqueue(1);
  q.enqueue(2);
  q.enqueue(3);  // _out = {1, 2}, _in = {3}
  q.enqueue(4);  // _in заполнен, _out не пуст

  EXPECT_TRUE(q.is_full());
}

TEST(TQueueOnStacksTest, IsFullFalse) {
  TQueueOnStacks<int> q(2);
  EXPECT_FALSE(q.is_full());  // пустая очередь

  q.enqueue(1);
  q.enqueue(2);  // _in заполнен, но _out пуст
  EXPECT_FALSE(q.is_full());
}

#endif  // QUEUE_TESTS
