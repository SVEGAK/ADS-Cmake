// Copyright 2026 SVEGAK/Novikov R

#ifndef LIB_SET_SET_H_
#define LIB_SET_SET_H_

#include <iostream>

#include "../lib_bitfield/bitfield.h"

// Класс множества.
// Реализуется как композиция с классом BitField.
//
// TODO(roman):
//   - поле (объект BitField);
//   - конструкторы (в т.ч. по битовому полю, копирования и перемещения);
//   - деструктор;
//   - операции над элементами: insert, erase, is_member;
//   - перегрузки операторов для работы с одним элементом и с другим множеством
//     (+, -, * и версии с присваиванием);
//   - унарный минус (-) как операция построения противоположного множества;
//   - перегрузку оператора приведения типа (к BitField);
//   - перегрузки оператора присваивания (=) и ввода-вывода (<<, >>).

class Set {
  BitField _bf;

 public:
  explicit Set(size_t size) : _bf(size) {}
  explicit Set(const BitField& other) : _bf(other) {}
  Set(const Set& other) = default;
  Set(Set&& other) noexcept = default;
  ~Set() = default;

  Set::operator BitField() const { return _bf; }

  void insert(size_t elem);
  void erase(size_t pos);
  bool is_member(size_t elem) const;

  size_t power() const noexcept { return _bf.size(); }

  Set& operator=(const Set&) = default;
  Set& operator=(Set&&) = default;

  Set& operator+=(size_t elem);
  Set& operator-=(size_t elem);

  Set operator+(size_t elem) const;
  Set operator-(size_t elem) const;

  Set& operator+=(const Set& other);
  Set& operator-=(const Set& other);
  Set& operator*=(const Set& other);
  Set operator+(const Set& other) const;
  Set operator-(const Set& other) const;
  Set operator*(const Set& other) const;

  Set operator-() const noexcept;

  friend std::ostream& operator<<(std::ostream& os, const Set& s);
  friend std::istream& operator>>(std::istream& is, Set& s);
};

#endif  // LIB_SET_SET_H_
