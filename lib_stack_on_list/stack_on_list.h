// Copyright 2026 SVEGAK/Novikov R

#ifndef LIB_STACK_ON_LIST_STACK_ON_LIST_H_
#define LIB_STACK_ON_LIST_STACK_ON_LIST_H_

#include <exception>

#include "../lib_list/list.h"

// Stack on list - класс реализуется композицией с классом List
template <typename T>
class TStackOnList {
  List<T> _data;  // size хранится в List

 public:
  TStackOnList() : _data() {}
  TStackOnList(const TStackOnList& other) : _data(other._data) {}
  ~TStackOnList() { _data.clear(); }

  void push(const T&);
  T pop();
  T& top();
  size_t size() const noexcept;
  const T& top() const;
  inline bool is_empty() const noexcept;
};

template <class T>
inline bool TStackOnList<T>::is_empty() const noexcept {
  return _data.is_empty();
}

template <typename T>
inline void TStackOnList<T>::push(const T& val) {
  _data.push_front(val);
}

template <typename T>
inline T TStackOnList<T>::pop() {
  T deleted_val = top();
  _data.erase_front();
  return deleted_val;
}

template <typename T>
inline T& TStackOnList<T>::top() {
  if (is_empty()) {
    throw std::logic_error("Stack is empty!");
  }
  return _data.front();
}
template <typename T>
inline size_t TStackOnList<T>::size() const noexcept {
  return _data.size();
}

template <typename T>
inline const T& TStackOnList<T>::top() const {
  if (is_empty()) {
    throw std::logic_error("Stack is empty!");
  }
  return _data.front();
}

#endif  // LIB_STACK_ON_LIST_STACK_ON_LIST_H_
