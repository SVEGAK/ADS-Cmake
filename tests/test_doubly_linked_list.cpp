// Copyright 2026 SVEGAK/Novikov R

#include <gtest/gtest.h>

#define DOUBLY_LINKED_LIST_TESTS_
#ifdef DOUBLY_LINKED_LIST_TESTS_

#include <exception>
#include <stdexcept>
#include <utility>

#include "../lib_doubly_linked_list/doubly_linked_list.h"

TEST(DoubleLinkedListTest, NodeConstructor) {
  int value = 42;
  Node<int>* next = nullptr;
  Node<int>* prev = nullptr;
  Node<int> node(next, prev, value);
  EXPECT_EQ(node._data, 42);
  EXPECT_EQ(node._next, nullptr);
  EXPECT_EQ(node._prev, nullptr);
}

TEST(DoubleLinkedListTest, DefaultEmptyConstructor) {
  DoubleLinkedList<int> list;
  EXPECT_TRUE(list.is_empty());
}

TEST(DoubleLinkedListTest, CopyAndMove) {
  DoubleLinkedList<int> original{1, 2, 3};
  DoubleLinkedList<int> copied(original);
  int expected = 1;
  for (auto it = copied.begin(); it != copied.end(); ++it) {
    EXPECT_EQ(*it, expected);
    ++expected;
  }
  EXPECT_EQ(expected, 4);
  DoubleLinkedList<int> moved(std::move(original));
  EXPECT_TRUE(original.is_empty());
  expected = 1;
  for (auto it = moved.begin(); it != moved.end(); ++it) {
    EXPECT_EQ(*it, expected);
    ++expected;
  }
  EXPECT_EQ(expected, 4);
}

TEST(DoubleLinkedListTest, InitListConstructor) {
  DoubleLinkedList<int> list{10, 20, 30};
  int expected[] = {10, 20, 30};
  size_t i = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[i]);
    ++i;
  }
  EXPECT_EQ(i, 3);
}

TEST(DoubleLinkedListTest, SizeDataConstructorSuccess) {
  int data[] = {1, 2, 3};
  DoubleLinkedList<int> list(3, data);
  int expected = 1;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected);
    ++expected;
  }
  EXPECT_EQ(expected, 4);
}

TEST(DoubleLinkedListTest, SizeDataConstructorThrowInvalidArgument) {
  EXPECT_THROW(DoubleLinkedList<int>(3, nullptr), std::invalid_argument);
}

TEST(DoubleLinkedListTest, SizeDataConstructorZeroSizeNoThrow) {
  DoubleLinkedList<int> list(0, nullptr);
  EXPECT_TRUE(list.is_empty());
}

TEST(DoubleLinkedListTest, PushBackNonEmpty) {
  // Случай size = 0 уже проверялся в конструкторах
  DoubleLinkedList<int> list{1};
  list.push_back(2);
  int expected[] = {1, 2};
  size_t i = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[i]);
    ++i;
  }
  EXPECT_EQ(i, 2);
}

TEST(DoubleLinkedListTest, PushFrontNonEmpty) {
  // Случай size = 0 уже проверялся в конструкторах
  DoubleLinkedList<int> list{2};
  list.push_front(1);
  int expected[] = {1, 2};
  size_t i = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[i]);
    ++i;
  }
  EXPECT_EQ(i, 2);
}

TEST(DoubleLinkedListTest, InsertPosZeroNonEmpty) {
  DoubleLinkedList<int> list{2, 3};
  list.insert(1, 0);
  int expected[] = {1, 2, 3};
  size_t i = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[i]);
    ++i;
  }
  EXPECT_EQ(i, 3);
}

TEST(DoubleLinkedListTest, InsertEmptyPosGreaterThanZeroThrow) {
  DoubleLinkedList<int> list;
  EXPECT_THROW(list.insert(1, 1), std::out_of_range);
}

TEST(DoubleLinkedListTest, InsertPosEqualsSize) {
  DoubleLinkedList<int> list{1, 2};
  list.insert(3, 2);
  int expected[] = {1, 2, 3};
  size_t i = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[i]);
    ++i;
  }
  EXPECT_EQ(i, 3);
}

TEST(DoubleLinkedListTest, InsertPosGreaterThanSizeThrow) {
  DoubleLinkedList<int> list{1, 2};
  EXPECT_THROW(list.insert(3, 3), std::out_of_range);
}

TEST(DoubleLinkedListTest, InsertMiddle) {
  DoubleLinkedList<int> list{1, 3};
  list.insert(2, 1);
  int expected[] = {1, 2, 3};
  size_t i = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[i]);
    ++i;
  }
  EXPECT_EQ(i, 3);
}

TEST(DoubleLinkedListTest, MoveAssignment) {
  DoubleLinkedList<int> source{1, 2, 3};
  DoubleLinkedList<int> target;
  target = std::move(source);
  EXPECT_TRUE(source.is_empty());
  int expected = 1;
  for (auto it = target.begin(); it != target.end(); ++it) {
    EXPECT_EQ(*it, expected);
    ++expected;
  }
  EXPECT_EQ(expected, 4);
}

TEST(DoubleLinkedListTest, CopyAssignment) {
  DoubleLinkedList<int> source{1, 2, 3};
  DoubleLinkedList<int> target;
  target = source;
  int expected = 1;
  for (auto it = target.begin(); it != target.end(); ++it) {
    EXPECT_EQ(*it, expected);
    ++expected;
  }
  EXPECT_EQ(expected, 4);
  expected = 1;
  for (auto it = source.begin(); it != source.end(); ++it) {
    EXPECT_EQ(*it, expected);
    ++expected;
  }
  EXPECT_EQ(expected, 4);
}

TEST(DoubleLinkedListTest, EraseBackEmptyThrow) {
  DoubleLinkedList<int> list;
  EXPECT_THROW(list.erase_back(), std::logic_error);
}

TEST(DoubleLinkedListTest, EraseBackSizeOne) {
  DoubleLinkedList<int> list{1};
  list.erase_back();
  EXPECT_TRUE(list.is_empty());
  list.push_back(2);
  auto it = list.begin();
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(it, list.end());
}

TEST(DoubleLinkedListTest, EraseBackSizeGreaterThanOne) {
  DoubleLinkedList<int> list{1, 2, 3};
  list.erase_back();
  int expected[] = {1, 2};
  size_t i = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[i]);
    ++i;
  }
  EXPECT_EQ(i, 2);
  list.push_back(4);
  int expected2[] = {1, 2, 4};
  i = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected2[i]);
    ++i;
  }
  EXPECT_EQ(i, 3);
}

TEST(DoubleLinkedListTest, EraseFrontEmptyThrow) {
  DoubleLinkedList<int> list;
  EXPECT_THROW(list.erase_front(), std::logic_error);
}

TEST(DoubleLinkedListTest, EraseFrontSizeOne) {
  DoubleLinkedList<int> list{1};
  list.erase_front();
  EXPECT_TRUE(list.is_empty());
  list.push_back(2);
  auto it = list.begin();
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(it, list.end());
}

TEST(DoubleLinkedListTest, EraseFrontSizeGreaterThanOne) {
  DoubleLinkedList<int> list{1, 2, 3};
  list.erase_front();
  int expected[] = {2, 3};
  size_t i = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[i]);
    ++i;
  }
  EXPECT_EQ(i, 2);
}

TEST(DoubleLinkedListTest, EraseElemEmptyPosZeroThrow) {
  DoubleLinkedList<int> list;
  EXPECT_THROW(list.erase_elem(0), std::logic_error);
  EXPECT_THROW(list.erase_elem(1), std::out_of_range);
}

TEST(DoubleLinkedListTest, EraseElemPosZero) {
  DoubleLinkedList<int> list{1, 2, 3};
  list.erase_elem(0);
  int expected[] = {2, 3};
  size_t i = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[i]);
    ++i;
  }
  EXPECT_EQ(i, 2);
}

TEST(DoubleLinkedListTest, EraseElemPosLast) {
  DoubleLinkedList<int> list{1, 2, 3};
  list.erase_elem(2);
  int expected[] = {1, 2};
  size_t i = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[i]);
    ++i;
  }
  EXPECT_EQ(i, 2);
  list.push_back(4);
  int expected2[] = {1, 2, 4};
  i = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected2[i]);
    ++i;
  }
  EXPECT_EQ(i, 3);
}

TEST(DoubleLinkedListTest, EraseElemMiddle) {
  DoubleLinkedList<int> list{1, 2, 3};
  list.erase_elem(1);
  int expected[] = {1, 3};
  size_t i = 0;
  for (auto it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[i]);
    ++i;
  }
  EXPECT_EQ(i, 2);
}


TEST(DoubleLinkedListTest, RbeginIteratesBackwards) {
  DoubleLinkedList<int> list{1, 2, 3};
  int expected[] = {3, 2, 1};
  size_t i = 0;
  for (auto it = list.rbegin(); it != list.rend(); it++) {
    EXPECT_EQ(*it, expected[i]);
    i++;
  }
}

TEST(DoubleLinkedListTest, RendIsDecrementable) {
  DoubleLinkedList<int> list{1, 2, 3};
  auto it = list.rbegin();
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(it, list.rend());
  auto back = list.rend();
  --back;
  EXPECT_EQ(*back, 1);
  EXPECT_EQ(list.rend(), list.rend());
}
#endif  // DOUBLY_LINKED_LIST_TESTS_
