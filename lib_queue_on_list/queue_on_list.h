// Copyright 2026 SVEGAK/Novikov R

#ifndef LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
#define LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_

#include <exception>

#include "../lib_list/list.h"
template <typename T>
class TQueueOnList {
  List<T> _data;
 public:
  TQueueOnList() : _data() {}
  TQueueOnList(const TQueueOnList& other)
      : _data(other._data) {}
  ~TQueueOnList() { _data.clear(); }

  void enqueue(const T&);  // Добавление элемента в очередь
  T dequeue();             // Удаление из очереди

  const T& front() const;
  T& front();
  const T& back() const;
  T& back();
  inline size_t size() const noexcept;

  inline bool is_empty() const noexcept;
};

template <typename T>
inline void TQueueOnList<T>::enqueue(const T& elem) {
  _data.push_back(elem);
}

template <typename T>
inline T TQueueOnList<T>::dequeue() {
  T deleted_elem = *(_data.begin());
  _data.erase_front();
  return deleted_elem;
}

template <typename T>
inline const T& TQueueOnList<T>::front() const {
  if (is_empty()) {
    throw std::logic_error("Queue is empty.");
  }
  return _data.front();
}
template <typename T>
inline T& TQueueOnList<T>::front() {
  if (is_empty()) {
    throw std::logic_error("Queue is empty.");
  }
  return _data.front();
}
template <typename T>
inline const T& TQueueOnList<T>::back() const {
  if (is_empty()) {
    throw std::logic_error("Queue is empty.");
  }
  return _data.back();
}
template <typename T>
inline T& TQueueOnList<T>::back() {
  if (is_empty()) {
    throw std::logic_error("Queue is empty.");
  }
  return _data.back();
}
template <typename T>
inline size_t TQueueOnList<T>::size() const noexcept {
  return _data.size();
}

template <typename T>
inline bool TQueueOnList<T>::is_empty() const noexcept {
  return _data.is_empty();
}

#endif  // LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
