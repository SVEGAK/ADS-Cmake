// Copyright 2026 SVEGAK/Novikov R

#ifndef LIB_DOUBLY_LINKED_LIST_H_
#define LIB_DOUBLY_LINKED_LIST_H_

#include <utility>
#include <stdexcept>

template <typename T>
struct Node {
  T _data;
  Node* _next;
  Node* _prev;
  Node(Node* next, Node* prev, T data): _prev(nullptr), _next(nullptr){
    if (next) {
      Node<T> _next = new Node<T>;
      std::copy(_next, next);
    }
    if (next) {
      Node<T> _prev = new Node<T>;
      std::copy(_prev, prev);
    }
    _data = data;
  }
  ~Node() { 
      delete _data;
      _next = nullptr;
      _prev = nullptr;
  }
};
template <typename T>
class DoubleLinkedList {
  Node<T>* _head;
  Node<T>* _tail;
  size_t _size;

 public:
  explicit DoubleLinkedList() {
    _size = 0;
    _head = nullptr;
    _tail = nullptr;
  }

  DoubleLinkedList(std::initializer_list<T> list) {
    if (list.empty()) {
      DoubleLinkedList();
    }
    _size = list.size();
    // Вызываю другой конструктор
  }
  DoubleLinkedList(size_t size, T* data) {
    if (size == 0) {
      DoubleLinkedList();
    }
    if (data == nullptr) {
      throw std::invalid_argument(
          "List cannot be without data with size greater then zero.")
    }
    _size = 0 for (size_t i = 0; i < _size; i++) { (*this).push_back(data[i]); }
    if (_size != size) {
      throw std::logic_error("Size не согласован с реальным size");
    }
  }
  void push_back(T elem);
  void push_front(T elem);
  void insert(T elem);

  bool is_empty();
  // Итератор

  template <typename Type>
  class Iterator {
    Type* _data;
    size_t _pos;
    size_t _front;
    size_t _capacity;

   public:
    Iterator(Type* ptr = nullptr, size_t pos = 0, size_t front = 0,
             size_t capacity = 0)
        : _data(ptr), _pos(pos), _front(front), _capacity(capacity) {}
    Iterator(const Iterator& other)
        : _data(other._data),
          _pos(other._pos),
          _front(other._front),
          _capacity(other._capacity) {}
    Type& operator*() const {
      if ((_capacity == 0) || (_data == nullptr)) {
        throw std::logic_error(
            "It is impossible to dereference a pointer to an empty vector.");
      }
      return _data[(_front + _pos) % _capacity];
    }
    Iterator& operator++() noexcept {
      ++_pos;
      return *this;
    }
    Iterator& operator--() noexcept {
      --_pos;
      return *this;
    }
    Iterator operator++(int) noexcept {
      Iterator cur_copy(*this);
      return (++cur_copy);
    };
    Iterator operator--(int) noexcept {
      Iterator cur_copy(*this);
      return (--cur_copy);
    };
    bool operator==(Iterator other) const noexcept {
      return ((_pos == other._pos) && (_data == other._data));
    };
    bool operator!=(Iterator other) const noexcept {
      return !(*this == other);
    };
    Iterator& operator+=(Type num) noexcept {
      _pos += num;
      return (*this);
    };
    Iterator& operator-=(Type num) noexcept {
      _pos -= num;
      return (*this);
    };
    Iterator operator+(Type num) const noexcept {
      Iterator cur_copy(*this);
      cur_copy += num;
      return cur_copy;
    };
    Iterator operator-(Type num) const noexcept {
      Iterator cur_copy(*this);
      cur_copy -= num;
      return cur_copy;
    };
    Type& operator[](size_t pos) const noexcept { return *(*(this) + pos); };
    std::make_signed_t<std::size_t> operator-(
        const Iterator& other) const noexcept {
      return static_cast<std::make_signed_t<std::size_t>>(_pos) -
             static_cast<std::make_signed_t<std::size_t>>(other._pos);
    }
    Type* operator->() const { return &_data[(_front + _pos) % _capacity]; }
  };
  using iterator = Iterator<T>;
  using const_iterator = Iterator<const T>;
};
    template <typename T>
  inline void DoubleLinkedList<T>::push_back(T elem) {
    _tail = new Node<T>(nullptr, _tail, elem);
    if (is_empty()) {
      _head = _tail;
    }
    _size++;
  }
    template <typename T>
  inline bool DoubleLinkedList<T>::is_empty() {
    if ((_head == nullptr) || (_tail == nullptr) || (_size == 0)) {
      return true;
    }
    return false;
  }

#endif // LIB_DOUBLY_LINKED_LIST_H_
