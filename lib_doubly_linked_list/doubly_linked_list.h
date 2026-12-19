// Copyright 2026 SVEGAK/Novikov R

#ifndef LIB_DOUBLY_LINKED_LIST_DOUBLY_LINKED_LIST_H_
#define LIB_DOUBLY_LINKED_LIST_DOUBLY_LINKED_LIST_H_

#include <algorithm>
#include <initializer_list>
#include <stdexcept>
#include <utility>

template <typename T>
struct Node {
  T _data;
  Node* _next;
  Node* _prev;
  Node(Node* next, Node* prev, const T& data)
      : _next(next), _data(data), _prev(prev) {}
};
template <typename T>
class DoubleLinkedList {
  Node<T>* _head;
  Node<T>* _tail;
  size_t _size;

 public:
  DoubleLinkedList() : _size(0), _head(nullptr), _tail(nullptr) {}
  DoubleLinkedList(const DoubleLinkedList& other);
  DoubleLinkedList(DoubleLinkedList&& other) noexcept;
  DoubleLinkedList(std::initializer_list<T> list);
  DoubleLinkedList(size_t size, T* data);
  ~DoubleLinkedList() { clear(); }

  void push_back(const T& elem);
  void push_front(const T& elem);
  void insert(const T& elem, size_t pos);

  void erase_back();
  void erase_front();
  void erase_elem(size_t pos);

  bool is_empty() const noexcept;

  void clear();
  DoubleLinkedList& operator=(DoubleLinkedList&& other) noexcept;
  DoubleLinkedList& operator=(const DoubleLinkedList& other);

  // Итератор
  template <typename Type>
  class Iterator {
    Node<T>* _node;
    Node<T>* _tail;  // куда прыгать из nullptr
    bool _reverse;

   public:
    Iterator(Node<T>* node = nullptr, Node<T>* tail = nullptr,
             bool reverse = false)
        : _node(node), _tail(tail), _reverse(reverse) {}

    Iterator(const Iterator& other)
        : _node(other._node), _tail(other._tail), _reverse(other._reverse) {}

    Type& operator*() const {
      if (_node == nullptr) {
        throw std::logic_error("Dereferencing a null list iterator.");
      }
      return _node->_data;
    }

    Type* operator->() const {
      if (_node == nullptr) {
        throw std::logic_error("Dereferencing a null list iterator.");
      }
      return &_node->_data;
    }

    Iterator& operator++() noexcept {
      if (_node != nullptr) {
        if (_reverse) {
          _node = _node->_prev;
        } else {
          _node = _node->_next;
        }
      }
      return *this;
    }

    Iterator operator++(int) noexcept {
      Iterator copy(*this);
      ++(*this);
      return copy;
    }

    Iterator& operator--() noexcept {
      if (_node != nullptr) {
        Node<T>* step = nullptr;
        if (_reverse) {
          step = _node->_next;
        } else {
          step = _node->_prev;
        }
        if (step != nullptr) {
          _node = step;
        }
      } else {
        _node = _tail;
      }
      return *this;
    }

    Iterator operator--(int) noexcept {
      Iterator copy(*this);
      --(*this);
      return copy;
    }

    Iterator& operator+=(int n) noexcept {
      if (n > 0) {
        for (int i = 0; i < n; i++) ++(*this);
      } else {
        for (int i = 0; i < -n; i++) --(*this);
      }
      return *this;
    }

    Iterator operator+(int n) const noexcept {
      Iterator tmp(*this);
      return tmp += n;
    }

    Iterator& operator-=(int n) noexcept { return (*this += -n); }

    Iterator operator-(int n) const noexcept {
      Iterator tmp(*this);
      return tmp -= n;
    }

    bool operator==(const Iterator& other) const noexcept {
      return _node == other._node && _reverse == other._reverse;
    }

    bool operator!=(const Iterator& other) const noexcept {
      return !(*this == other);
    }
  };

  using iterator = Iterator<T>;
  using const_iterator = Iterator<const T>;

  inline iterator begin() { return iterator(_head, _tail, false); }
  inline const_iterator begin() const {
    return const_iterator(_head, _tail, false);
  }

  inline iterator rbegin() { return iterator(_tail, _head, true); }
  inline const_iterator rbegin() const {
    return const_iterator(_tail, _head, true);
  }

  inline iterator end() { return iterator(nullptr, _tail, false); }
  inline const_iterator end() const {
    return const_iterator(nullptr, _tail, false);
  }

  inline iterator rend() { return iterator(nullptr, _head, true); }
  inline const_iterator rend() const {
    return const_iterator(nullptr, _head, true);
  }
};

template <typename T>
inline DoubleLinkedList<T>::DoubleLinkedList(const DoubleLinkedList& other)
    : DoubleLinkedList() {
  for (auto it = other.begin(); it != other.end(); it++) {
    push_back(*it);
  }
}

template <typename T>
inline DoubleLinkedList<T>::DoubleLinkedList(DoubleLinkedList&& other) noexcept
    : _head(other._head), _tail(other._tail), _size(other._size) {
  other._head = nullptr;
  other._tail = nullptr;
  other._size = 0;
}

template <typename T>
inline DoubleLinkedList<T>::DoubleLinkedList(std::initializer_list<T> list)
    : DoubleLinkedList() {
  for (const T& elem : list) {
    push_back(elem);
  }
}

template <typename T>
inline DoubleLinkedList<T>::DoubleLinkedList(size_t size, T* data)
    : DoubleLinkedList() {
  if (size) {
    if (data == nullptr) {
      throw std::invalid_argument(
          "Not empty DLList cannot be created by empty input data.");
    }
    for (size_t i = 0; i < size; ++i) push_back(data[i]);
    if (_size != size) {
      throw std::logic_error("Size не согласован с реальным size");
    }
  }
}

template <typename T>
inline void DoubleLinkedList<T>::push_back(const T& elem) {
  Node<T>* new_tail = new Node<T>(nullptr, _tail, elem);
  if (_size == 0) {
    _head = new_tail;
    _tail = _head;
  } else {
    _tail->_next = new_tail;
    _tail = new_tail;
  }
  _size++;
}
template <typename T>
inline void DoubleLinkedList<T>::push_front(const T& elem) {
  Node<T>* new_head = new Node<T>(_head, nullptr, elem);
  if (is_empty()) {
    _tail = new_head;
  } else {
    _head->_prev = new_head;
  }
  _head = new_head;
  _size++;
}
template <typename T>
inline void DoubleLinkedList<T>::insert(const T& elem, size_t pos) {
  if (pos == 0) {
    push_front(elem);
    return;
  }
  if (is_empty() && pos > 0) {
    throw std::out_of_range("pos is out of range - DLList is empty.");
  }
  if (pos == _size) {
    push_back(elem);
    return;
  }
  if (pos > _size) {
    throw std::out_of_range("pos is out of range.");
  }
  Node<T>* cur = _head;
  size_t i = 0;
  while (i < pos) {
    cur = cur->_next;
    i++;
  }
  Node<T>* new_elem = new Node<T>(cur->_prev->_next, cur->_prev, elem);
  cur->_prev->_next = new_elem;
  cur->_prev = new_elem;
  _size++;
}
template <typename T>
inline void DoubleLinkedList<T>::erase_back() {
  if (is_empty()) {
    throw std::logic_error("Cannot erase back from empthy list.");
  }
  if (_size > 1) {
    Node<T>* under_tail = _tail->_prev;
    delete _tail;
    under_tail->_next = nullptr;
    _tail = under_tail;
  } else {
    delete _head;
    _head = nullptr;
    _tail = nullptr;
  }
  _size--;
}
template <typename T>
inline void DoubleLinkedList<T>::erase_front() {
  if (is_empty()) {
    throw std::logic_error("Cannot erase front from empty list.");
  }
  if (_size > 1) {
    Node<T>* new_head = _head->_next;
    delete _head;
    new_head->_prev = nullptr;
    _head = new_head;
  } else {
    delete _head;
    _head = nullptr;
    _tail = nullptr;
  }
  _size--;
}
template <typename T>
inline void DoubleLinkedList<T>::erase_elem(size_t pos) {
  if (pos >= _size) {
    throw std::out_of_range("Erase pos is out of range");
  }
  if (pos == 0) {
    erase_front();
    return;
  }
  if (pos == _size - 1) {
    erase_back();
    return;
  }
  Node<T>* cur = _head;
  size_t i = 0;
  while (i < pos) {
    cur = cur->_next;
    i++;
  }
  cur->_prev->_next = cur->_next;
  cur->_next->_prev = cur->_prev;
  delete cur;
  _size--;
}
template <typename T>
inline bool DoubleLinkedList<T>::is_empty() const noexcept {
  return ((_head == nullptr) || (_tail == nullptr));
}

template <typename T>
inline void DoubleLinkedList<T>::clear() {
  Node<T>* cur = _head;
  while (cur != nullptr) {
    Node<T>* next = cur->_next;
    delete cur;
    cur = next;
  }
  _head = nullptr;
  _tail = nullptr;
  _size = 0;
}

template <typename T>
DoubleLinkedList<T>& DoubleLinkedList<T>::operator=(
    DoubleLinkedList&& other) noexcept {
  if (this != &other) {
    clear();
    _head = other._head;
    other._head = nullptr;
    _tail = other._tail;
    other._tail = nullptr;
    _size = other._size;
    other._size = 0;
  }
  return *this;
}

template <typename T>
inline DoubleLinkedList<T>& DoubleLinkedList<T>::operator=(
    const DoubleLinkedList& other) {
  if (this != &other) {
    DoubleLinkedList copy(other);
    std::swap(*this, copy);
  }
  return *this;
}
#endif  // LIB_DOUBLY_LINKED_LIST_DOUBLY_LINKED_LIST_H_
