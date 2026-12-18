// Copyright 2026 SVEGAK/Novikov R

#ifndef LIB_MULTISTACK_H_
#define LIB_MULTISTACK_H_

#include <cstddef>
#include <exception>
#include <stdexcept>
#include <algorithm>
#include <string>

template <typename T>
class Multistack {
  T* _data;
  size_t _stacks_count;
  size_t _capacity;
  size_t* _right_bottoms;
  size_t* _left_bottoms;
  int* _tops;

  void repack();
  void clear() {
    delete[] _data;
    delete[] _left_bottoms;
    delete[] _right_bottoms;
    delete[] _tops;
    _data = nullptr;
    _left_bottoms = nullptr;
    _right_bottoms = nullptr;
    _tops = nullptr;
  }

 public:
  explicit Multistack(size_t stacks_count, size_t capacity);
  Multistack(const Multistack& other);
  Multistack(Multistack&& other) noexcept;
  ~Multistack() { clear(); }

  Multistack& operator=(const Multistack& other);
  Multistack& operator=(Multistack&& other) noexcept;

  void push(const T&, size_t stack_num);
  T pop(size_t stack_num);
  T& top(size_t stack_num);
  T& bottom(size_t stack_num);
  size_t size(size_t stack_num) const;
  const T& top(size_t stack_num) const;
  inline bool is_empty() const noexcept;
  inline bool is_stack_empty(size_t n) const noexcept;
  inline bool is_full() const noexcept;
  inline bool is_stack_full(size_t n) const noexcept;
};

template <typename T>
Multistack<T>::Multistack(size_t stacks_count, size_t capacity)
    : _data(nullptr),
      _stacks_count(stacks_count),
      _capacity(capacity),
      _right_bottoms(nullptr),
      _left_bottoms(nullptr),
      _tops(nullptr) {
  if (_stacks_count == 0) {
    throw std::invalid_argument("Number of stacks must be > 0");
  }
  if (_capacity == 0) {
    throw std::invalid_argument("Capacity must be > 0");
  }

  _data = new T[_capacity];
  _left_bottoms = new size_t[_stacks_count];
  _right_bottoms = new size_t[_stacks_count];
  _tops = new int[_stacks_count];

  const size_t base_size =
      _capacity / _stacks_count;  // Каждому стеку выдаем F/N ячеек
  const size_t remainder =
      _capacity % _stacks_count;  // Оставшиеся ячейки распределим между первыми
                                  // кол-ва remainder стеками

  size_t left = 0;
  for (size_t i = 0; i < _stacks_count; i++) {
    const size_t stack_size = base_size + (i < remainder ? 1 : 0);
    _left_bottoms[i] = left;

    if (stack_size == 0) {
      _right_bottoms[i] = left - 1;
      _tops[i] = left - 1;
    } else {
      _right_bottoms[i] = left + stack_size - 1;
      _tops[i] = _left_bottoms[i] - 1;
      left = _right_bottoms[i] + 1;
    }
  }
}

template <typename T>
Multistack<T>::Multistack(const Multistack& other)
    : _data(nullptr),
      _stacks_count(other._stacks_count),
      _capacity(other._capacity),
      _right_bottoms(nullptr),
      _left_bottoms(nullptr),
      _tops(nullptr) {
  _data = new T[_capacity];
  _left_bottoms = new size_t[_stacks_count];
  _right_bottoms = new size_t[_stacks_count];
  _tops = new size_t[_stacks_count];

  std::copy(other._data, other._data + _capacity, _data);
  std::copy(other._left_bottoms, other._left_bottoms + _stacks_count,
            _left_bottoms);
  std::copy(other._right_bottoms, other._right_bottoms + _stacks_count,
            _right_bottoms);
  std::copy(other._tops, other._tops + _stacks_count, _tops);
}

template <typename T>
Multistack<T>::Multistack(Multistack&& other) noexcept
    : _data(other._data),
      _stacks_count(other._stacks_count),
      _capacity(other._capacity),
      _right_bottoms(other._right_bottoms),
      _left_bottoms(other._left_bottoms),
      _tops(other._tops) {
  other._data = nullptr;
  other._left_bottoms = nullptr;
  other._right_bottoms = nullptr;
  other._tops = nullptr;
  other._stacks_count = 0;
  other._capacity = 0;
}

template <typename T>
Multistack<T>& Multistack<T>::operator=(const Multistack& other) {
  if (this == &other) {
    return *this;
  }
  T* new_data = new T[other._capacity];
  size_t* new_left = new size_t[other._stacks_count];
  size_t* new_right = new size_t[other._stacks_count];
  size_t* new_tops = new size_t[other._stacks_count];

  std::copy(other._data, other._data + other._capacity, new_data);
  std::copy(other._left_bottoms, other._left_bottoms + other._stacks_count,
            new_left);
  std::copy(other._right_bottoms, other._right_bottoms + other._stacks_count,
            new_right);
  std::copy(other._tops, other._tops + other._stacks_count, new_tops);

  // Освобождаем старые ресурсы и забираем новые.
  clear();
  _data = new_data;
  _left_bottoms = new_left;
  _right_bottoms = new_right;
  _tops = new_tops;
  _stacks_count = other._stacks_count;
  _capacity = other._capacity;

  return *this;
}

template <typename T>
Multistack<T>& Multistack<T>::operator=(Multistack&& other) noexcept {
  if (this == &other) {
    return *this;
  }

  clear();

  // Забираем владение
  _data = other._data;
  _left_bottoms = other._left_bottoms;
  _right_bottoms = other._right_bottoms;
  _tops = other._tops;
  _stacks_count = other._stacks_count;
  _capacity = other._capacity;

  other._data = nullptr;
  other._left_bottoms = nullptr;
  other._right_bottoms = nullptr;
  other._tops = nullptr;
  other._stacks_count = 0;
  other._capacity = 0;

  return *this;
}

template <typename T>
inline bool Multistack<T>::is_stack_empty(size_t n) const noexcept {
  if (_left_bottoms[n] == _tops[n] + 1) {
    return true;
  }
  return false;
}

template <typename T>
void Multistack<T>::push(const T& elem, size_t stack_num) {
  if (stack_num >= _stacks_count) {
    throw std::out_of_range(std::string("Stack index ") + std::to_string(stack_num) +
                            " is out of range (stacks_count = " +
                            std::to_string(_stacks_count) + ")");
  }
  if (is_stack_full(stack_num)) {
    repack();
    if (is_stack_full(stack_num)) {
      throw std::overflow_error("No free space for stack " +
                                std::to_string(stack_num));
    }
  } else {
    _data[++_tops[stack_num]] = elem;
  }
}

template <typename T>
inline T Multistack<T>::pop(size_t stack_num) {
  if (stack_num >= _stacks_count) {
    throw std::out_of_range(
        std::string("Stack index ") + std::to_string(stack_num) +
        " is out of range (stacks_count = " + std::to_string(_stacks_count) +
        ")");
  }
  if (is_stack_empty(stack_num)) {
    throw std::logic_error("Stack index " + std::to_string(stack_num) +
                           " is empty.");
  }
  return _data[_tops[stack_num]--];
}

template <typename T>
T& Multistack<T>::top(size_t stack_num) {
  if (stack_num >= _stacks_count) {
    throw std::out_of_range(
        std::string("Stack index ") + std::to_string(stack_num) +
                            " is out of range (stacks_count = " +
                            std::to_string(_stacks_count) + ")");
  }
  if (is_stack_empty(stack_num)) {
    throw std::logic_error("Stack index " + std::to_string(stack_num) +
                           " is empty.");
  }
  return _data[_tops[stack_num]];
}

template <typename T>
T& Multistack<T>::bottom(size_t stack_num) {
  if (stack_num >= _stacks_count) {
    throw std::out_of_range(
        std::string("Stack index ") + std::to_string(stack_num) +
                            " is out of range (stacks_count = " +
                            std::to_string(_stacks_count) + ")");
  }
  if (is_stack_empty(stack_num)) {
    throw std::logic_error("Stack index " + std::to_string(stack_num) +
                           " is empty.");
  }
  return _data[_left_bottoms[stack_num]];
}

template <typename T>
size_t Multistack<T>::size(size_t stack_num) const noexcept {
  if (stack_num >= _stacks_count) {
    throw std::out_of_range(
        std::string("Stack index ") + std::to_string(stack_num) +
                            " is out of range (stacks_count = " +
                            std::to_string(_stacks_count) + ")");
  }
  return _tops[stack_num] + 1 - _left_bottoms[stack_num];
}

template <typename T>
inline const T& Multistack<T>::top(size_t stack_num) const {
  if (stack_num >= _stacks_count) {
    throw std::out_of_range(
        std::string("Stack index ") + std::to_string(stack_num) +
        " is out of range (stacks_count = " + std::to_string(_stacks_count) +
        ")");
  }
  if (is_stack_empty(stack_num)) {
    throw std::logic_error("Stack index " + std::to_string(stack_num) +
                           " is empty.");
  }
  return _data[_tops[stack_num]];
}

template <typename T>
inline bool Multistack<T>::is_empty() const noexcept {
  for (size_t i = 0; i < _stacks_count; i++) {
    bool cur = is_stack_empty(i);
    if (!cur) {  // Если false
      return cur;
    }
  }
  return true;
}

template <typename T>
inline bool Multistack<T>::is_full() const noexcept {
  for (size_t i = 0; i < _stacks_count; i++) {
    bool cur = is_stack_full(i);
    if (!cur) {  // Если false
      return cur;
    }
  }
  return true;
}
template <typename T>
inline bool Multistack<T>::is_stack_full(size_t n) const noexcept {
  if (!(_right_bottoms[n] == _tops[n])) {
    return false;
  }
  return true;
}
#endif  // LIB_MULTISTACK_H_
