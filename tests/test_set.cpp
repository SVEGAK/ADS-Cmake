// Copyright 2026 SVEGAK/Novikov R

#include <gtest/gtest.h>
#define SET_TESTS

#ifdef SET_TESTS
#include <sstream>

#include "../lib_bitfield/bitfield.h"
#include "../lib_set/set.cpp"
#include "../lib_set/set.h"

TEST(SetConstructorTest, BySize) {
  Set s(5);
  EXPECT_EQ(s.power(), 5u);
  for (size_t i = 0; i < 5; ++i) {
    EXPECT_FALSE(s.is_member(i));
  }
}

TEST(SetConstructorTest, ByBitField) {
  BitField bf(4);
  bf.set_bit(1);
  bf.set_bit(3);
  Set s(bf);
  EXPECT_EQ(s.power(), 4u);
  EXPECT_TRUE(s.is_member(1));
  EXPECT_TRUE(s.is_member(3));
  EXPECT_FALSE(s.is_member(0));
  EXPECT_FALSE(s.is_member(2));
}

TEST(SetInsertTest, InRange) {
  Set s(5);
  s.insert(2);
  EXPECT_TRUE(s.is_member(2));
  EXPECT_EQ(s.power(), 5u);
}

TEST(SetInsertTest, OutOfRange) {
  Set s(3);
  EXPECT_NO_THROW(s.insert(10));
  EXPECT_TRUE(s.is_member(10));
  EXPECT_GE(s.power(), 11u);
}

TEST(SetEraseTest, InRange) {
  Set s(5);
  s.insert(2);
  s.erase(2);
  EXPECT_FALSE(s.is_member(2));
}

TEST(SetEraseTest, OutOfRange) {
  Set s(3);
  EXPECT_THROW(s.erase(10), std::logic_error);
}

TEST(SetIsMemberTest, InRange) {
  Set s(5);
  EXPECT_FALSE(s.is_member(2));
  s.insert(2);
  EXPECT_TRUE(s.is_member(2));
}

TEST(SetIsMemberTest, OutOfRange) {
  Set s(3);
  EXPECT_FALSE(s.is_member(10));
}

TEST(SetPowerTest, Basic) {
  Set s(7);
  EXPECT_EQ(s.power(), 7u);
}

TEST(SetOperatorPlusTest, ElementAndSet) {
  Set s(5);
  Set s2 = s + 2;
  EXPECT_TRUE(s2.is_member(2));
  EXPECT_FALSE(s.is_member(2));

  s += 3;
  EXPECT_TRUE(s.is_member(3));

  Set a(5), b(5);
  a.insert(1);
  b.insert(2);
  Set c = a + b;
  EXPECT_TRUE(c.is_member(1));
  EXPECT_TRUE(c.is_member(2));

  a += b;
  EXPECT_TRUE(a.is_member(1));
  EXPECT_TRUE(a.is_member(2));
}

TEST(SetOperatorMinusTest, ElementAndSet) {
  Set s(5);
  s.insert(2);
  s.insert(3);

  Set s2 = s - 2;
  EXPECT_FALSE(s2.is_member(2));
  EXPECT_TRUE(s2.is_member(3));
  EXPECT_TRUE(s.is_member(2));

  s -= 3;
  EXPECT_FALSE(s.is_member(3));
  EXPECT_TRUE(s.is_member(2));

  Set a(5), b(5);
  a.insert(1);
  a.insert(2);
  b.insert(2);
  Set c = a - b;
  EXPECT_TRUE(c.is_member(1));
  EXPECT_FALSE(c.is_member(2));

  a -= b;
  EXPECT_TRUE(a.is_member(1));
  EXPECT_FALSE(a.is_member(2));
}

TEST(SetOperatorMulTest, Set) {
  Set a(5), b(5);
  a.insert(1);
  a.insert(2);
  a.insert(3);
  b.insert(2);
  b.insert(3);
  b.insert(4);

  Set c = a * b;
  EXPECT_FALSE(c.is_member(1));
  EXPECT_TRUE(c.is_member(2));
  EXPECT_TRUE(c.is_member(3));
  EXPECT_FALSE(c.is_member(4));

  a *= b;
  EXPECT_FALSE(a.is_member(1));
  EXPECT_TRUE(a.is_member(2));
  EXPECT_TRUE(a.is_member(3));
  EXPECT_FALSE(a.is_member(4));
}

TEST(SetUnaryMinusTest, Complement) {
  Set s(5);
  s.insert(1);
  s.insert(3);

  Set inv = -s;
  EXPECT_FALSE(inv.is_member(1));
  EXPECT_FALSE(inv.is_member(3));
  EXPECT_TRUE(inv.is_member(0));
  EXPECT_TRUE(inv.is_member(2));
  EXPECT_TRUE(inv.is_member(4));

  Set back = -inv;
  EXPECT_TRUE(back.is_member(1));
  EXPECT_TRUE(back.is_member(3));
  EXPECT_FALSE(back.is_member(0));
  EXPECT_FALSE(back.is_member(2));
  EXPECT_FALSE(back.is_member(4));
}

TEST(SetOutputTest, Basic) {
  Set s(5);
  s.insert(1);
  s.insert(3);

  std::ostringstream oss;
  oss << s;
  std::string out = oss.str();

  EXPECT_FALSE(out.empty());
  EXPECT_NE(out.find('1'), std::string::npos);
  EXPECT_NE(out.find('3'), std::string::npos);
  EXPECT_EQ(out.find('2'), std::string::npos);
  EXPECT_EQ(out.find('4'), std::string::npos);
}

TEST(SetInputTest, Basic) {
  std::istringstream iss("{1, 3}");
  Set s(5);
  iss >> s;

  EXPECT_FALSE(iss.fail());
  EXPECT_TRUE(s.is_member(1));
  EXPECT_TRUE(s.is_member(3));
  EXPECT_FALSE(s.is_member(0));
  EXPECT_FALSE(s.is_member(2));
  EXPECT_FALSE(s.is_member(4));
}
TEST(SetCastTest, ToBitField) {
  BitField bf(4);
  bf.set_bit(1);
  bf.set_bit(3);
  Set s(bf);

  BitField back = s;  // operator BitField()
  EXPECT_EQ(back.size(), 4u);
  EXPECT_TRUE(back.get_bit(1));
  EXPECT_TRUE(back.get_bit(3));
  EXPECT_FALSE(back.get_bit(0));
  EXPECT_FALSE(back.get_bit(2));

  // и обратно: BitField → Set через конструктор
  Set s2(back);
  EXPECT_TRUE(s2.is_member(1));
  EXPECT_TRUE(s2.is_member(3));
}
#endif  // SET_TESTS