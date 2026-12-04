// Copyright 2026 SVEGAK/Novikov R
#include "../lib_set/set.h"

#ifndef LIB_SET_SET_CPP_
#define LIB_SET_SET_CPP_

void Set::insert(size_t elem) {
  if (elem >= power()) {
    size_t new_size = std::max(elem + 1, power() * 2);
    _bf.extend(new_size);
  }
  _bf.set_bit(elem);
}

void Set::erase(size_t pos) {
  if (pos >= power()) {
    throw std::out_of_range("Erase pos out of set range.");
  }
  _bf.reset_bit(pos);
}

bool Set::is_member(size_t elem) const { 
  if (elem >= power()) {
    return false;
  }
  return _bf.get_bit(elem);
}

Set& Set::operator+=(size_t elem) {
  insert(elem);
  return *this;
}
inline Set& Set::operator-=(size_t elem) {
  erase(elem);
  return *this;
}
inline Set Set::operator+(size_t elem) const {
  Set copy(*this);
  copy += elem;
  return copy;
}
inline Set Set::operator-(size_t elem) const {
  Set copy(*this);
  copy -= elem;
  return copy;
}
inline Set& Set::operator+=(const Set& other) {
  (*this)._bf |= other._bf;
  return (*this);
}
inline Set& Set::operator-=(const Set& other) {
  BitField intersection((*this)._bf & other._bf);
  (*this)._bf &= ~intersection;
  return (*this);
}
inline Set& Set::operator*=(const Set& other) {
  (*this)._bf &= other._bf;
  return (*this);
}

inline Set Set::operator+(const Set& other) const {
  Set copy(*this);
  copy += other;
  return copy;
}
inline Set Set::operator-(const Set& other) const {
  Set copy(*this);
  copy -= other;
  return copy;
}
inline Set Set::operator*(const Set& other) const {
  Set copy(*this);
  copy *= other;
  return copy;
}

inline Set Set::operator-() const noexcept {
  Set copy(*this);
  copy._bf = ~copy._bf;
  return copy;
}


std::ostream& operator<<(std::ostream& os, const Set& s) {
  os << '{';

  bool first = true;

  for (size_t i = 0; i < s.power(); ++i) {
    if (s._bf.get_bit(i)) {
      if (first) {
        os << ' ';
        first = false;
      } else {
        os << ", ";
      }

      os << i;
    }
  }

  os << ' ';
  os << '}';

  return os;
}

std::istream& operator>>(std::istream& is, Set& s) {
  char ch{};

  if (!(is >> ch)) {
    return is;
  }

  if (ch != '{') {
    is.setstate(std::ios::failbit);
    return is;
  }

  BitField tmp(s.power());

  if (!(is >> ch)) {
    is.setstate(std::ios::failbit);
    return is;
  }

  // Пустое множество: { }
  if (ch == '}') {
    s._bf = tmp;
    return is;
  }

  is.unget();

  while (true) {
    int64_t value{};

    if (!(is >> value)) {
      is.setstate(std::ios::failbit);
      return is;
    }

    if (value < 0 ||
        static_cast<uint64_t>(value) >= static_cast<uint64_t>(s.power())) {
      is.setstate(std::ios::failbit);
      return is;
    }

    tmp.set_bit(static_cast<size_t>(value));

    if (!(is >> ch)) {
      is.setstate(std::ios::failbit);
      return is;
    }

    if (ch == '}') {
      break;
    }

    if (ch != ',') {
      is.setstate(std::ios::failbit);
      return is;
    }

    if (!(is >> ch)) {
      is.setstate(std::ios::failbit);
      return is;
    }

    if (ch == '}') {
      break;
    }

    is.unget();
  }

  s._bf = tmp;
  return is;
}

#endif  // LIB_SET_CPP_