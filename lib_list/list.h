// Copyright 2026 SVEGAK/Novikov R

#ifndef LIB_LIST_LIST_H_
#define LIB_LIST_LIST_H_

#include <algorithm>
#include <initializer_list>
#include <stdexcept>
#include <utility>

template <typename T>
struct Node {
  T _data;
  Node* _next;
  Node(Node* next, const T& data) : _next(next), _data(data) {}
};
template <typename T>
class List {
  Node<T>* _head;
  Node<T>* _tail;
  size_t _size;

 public:
  List() : _size(0), _head(nullptr), _tail(nullptr) {}
  List(const List& other);
  List(List&& other) noexcept;
  List(std::initializer_list<T> list);
  explicit List(size_t size, T* data);
  ~List() { clear(); }

  void push_back(const T& elem);
  void push_front(const T& elem);
  void insert(const T& elem, size_t pos);
  void erase_back();
  void erase_front();
  void erase_elem(size_t pos);
  bool is_empty() const { return (_head == nullptr); }
  void clear();
  T& front() { return _head->_data; }
  const T& front() const { return _head->_data; }
  T& back() { return _tail->_data; }
  const T& back() const { return _tail->_data; }
  size_t size() const noexcept { return _size; }
  List& operator=(List&& other) noexcept;
  List& operator=(const List& other);

  // Итератор
  template <typename Type>
  class Iterator {
    Node<T>* _node;

   public:
    explicit Iterator(Node<T>* node = nullptr) : _node(node) {}
    Iterator(const Iterator& other) : _node(other._node) {}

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
        _node = _node->_next;
      }
      return *this;
    }

    Iterator operator++(int) noexcept {
      Iterator copy(*this);
      ++(*this);
      return copy;
    }
    Iterator& operator+=(size_t n) noexcept {
      for (size_t i = 0; i < n; i++) ++(*this);
      return *this;
    }
    Iterator operator+(size_t n) const noexcept {
      Iterator tmp(*this);
      return tmp += n;
    }
    bool operator==(const Iterator& other) const noexcept {
      return _node == other._node;
    }
    bool operator!=(const Iterator& other) const noexcept {
      return !(*this == other);
    }
  };
  using iterator = Iterator<T>;
  using const_iterator = Iterator<const T>;

  inline iterator begin() { return iterator(_head); }
  inline const_iterator begin() const { return const_iterator(_head); }
  inline iterator end() { return iterator(nullptr); }  // end - за последним
  inline const_iterator end() const { return const_iterator(nullptr); }
};

template <typename T>
inline List<T>::List(const List& other) : List() {
  for (auto it = other.begin(); it != other.end(); it++) {
    push_back(*it);
  }
}
template <typename T>
inline List<T>::List(List&& other) noexcept
    : _head(other._head), _tail(other._tail), _size(other._size) {
  other._head = nullptr;
  other._tail = nullptr;
  other._size = 0;
}
template <typename T>
inline List<T>::List(std::initializer_list<T> list) : List() {
  for (const T& elem : list) {
    push_back(elem);
  }
}
template <typename T>
inline List<T>::List(size_t size, T* data) : List() {
  if (size) {
    if (data == nullptr) {
      throw std::invalid_argument(
          "Not empty List cannot be created by empty input data.");
    }
    for (size_t i = 0; i < size; ++i) push_back(data[i]);
    if (_size != size) {
      throw std::logic_error("Size не согласован с реальным size");
    }
  }
}

template <typename T>
inline void List<T>::push_back(const T& elem) {
  Node<T>* new_tail = new Node<T>(nullptr, elem);
  if (_size == 0) {
    _head = new_tail;
  } else {
    _tail->_next = new_tail;
  }
  _tail = new_tail;
  _size++;
}

template <typename T>
inline void List<T>::push_front(const T& elem) {
  _head = new Node<T>(_head, elem);
  if (_size == 0) {
    _tail = _head;
  }
  _size++;
}

template <typename T>
inline void List<T>::insert(const T& elem, size_t pos) {  // pos - 0.._size
  if (pos == 0) {
    push_front(elem);
    return;
  }
  if (is_empty() && pos > 0) {
    throw std::out_of_range("pos is out of range - List is empty.");
  }
  if (pos == _size) {
    push_back(elem);
    return;
  }
  if (pos > _size) {
    throw std::out_of_range("pos is out of range.");
  }
  Node<T>* cur = _head;
  Node<T>* prev = nullptr;
  size_t i = 0;
  while (i < pos) {
    prev = cur;
    cur = prev->_next;
    i++;
  }
  prev->_next = new Node<T>(cur, elem);
  _size++;
}

template <typename T>
inline void List<T>::erase_back() {
  if (is_empty()) {
    throw std::logic_error("Cannot erase back from empthy list.");
  }
  if (_size > 1) {
    Node<T>* under_tail = _head;
    while (under_tail->_next != _tail) {
      under_tail = under_tail->_next;
    }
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
inline void List<T>::erase_front() {
  if (is_empty()) {
    throw std::logic_error("Cannot erase front from empty list.");
  }
  if (_size > 1) {
    Node<T>* new_head = _head->_next;
    delete _head;
    _head = new_head;
  } else {
    delete _head;
    _head = nullptr;
    _tail = nullptr;
  }
  _size--;
}

template <typename T>
inline void List<T>::erase_elem(size_t pos) {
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
  Node<T>* prev = nullptr;
  size_t i = 0;
  while (i < pos) {
    prev = cur;
    cur = prev->_next;
    i++;
  }
  prev->_next = cur->_next;
  delete cur;
  _size--;
}

template <typename T>
inline void List<T>::clear() {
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
List<T>& List<T>::operator=(List&& other) noexcept {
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
inline List<T>& List<T>::operator=(const List& other) {
  if (this != &other) {
    List copy(other);
    std::swap(*this, copy);
  }
  return *this;
}

#endif  // LIB_LIST_LIST_H_
