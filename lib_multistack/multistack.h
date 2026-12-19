// Copyright 2026 SVEGAK/Novikov R

#ifndef LIB_MULTISTACK_MULTISTACK_H_
#define LIB_MULTISTACK_MULTISTACK_H_

#include <algorithm>
#include <cstddef>
#include <exception>
#include <stdexcept>
#include <string>
#include <vector>

template <typename T>
class Multistack {
  T* _data;
  size_t _stacks_count;
  size_t _capacity;
  size_t* _right_bottoms;
  size_t* _left_bottoms;
  int* _tops;

  void repack(size_t stack_num);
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
void Multistack<T>::repack(size_t stack_num) {
  if (!is_stack_full(stack_num)) {
    throw std::logic_error("Current stack is not full, repack is not needed.");
  }
  size_t free_capacity_items_count = 0;
  for (size_t i = 0; i < _stacks_count; i++) {
    free_capacity_items_count +=
        (_right_bottoms[i] - static_cast<size_t>(_tops[i]));
  }
  if (free_capacity_items_count == 0) {
    return;  // throw произойдет в push
  }
  if (free_capacity_items_count == 1) {  // Нужно единичку докинуть в cur стек а
                                         // остальное оставить по размеру
    size_t stack_with_free_mem_index = _stacks_count;
    for (size_t i = 0; i < _stacks_count;
         i++) {  // Находим индекс не полного стека
      if (_right_bottoms[i] != static_cast<size_t>(_tops[i])) {
        stack_with_free_mem_index = i;
        break;
      }
    }
    if (stack_with_free_mem_index == _stacks_count) {
      throw std::logic_error("Stack index with free memory not found.");
    }
    if (stack_with_free_mem_index > stack_num) {  // Свободная ячейка справа
      for (size_t i = stack_with_free_mem_index; i > stack_num; i--) {
        const size_t left = _left_bottoms[i];
        const size_t count = static_cast<size_t>(_tops[i]) + 1 - left;
        for (size_t j = count; j > 0; j--) {
          _data[left + j] = _data[left + j - 1];
        }
        if (i != stack_with_free_mem_index) {
          _right_bottoms[i]++;
        }
        _left_bottoms[i]++;
        _tops[i]++;
      }
      _right_bottoms[stack_num]++;
      return;
    } else {  // Свободная ячейка находится слева
      _right_bottoms[stack_with_free_mem_index]--;
      for (size_t i = stack_with_free_mem_index + 1; i <= stack_num; i++) {
        const size_t old_left = _left_bottoms[i];
        const size_t count = static_cast<size_t>(_tops[i]) + 1 - old_left;
        _left_bottoms[i] = old_left - 1;
        for (size_t j = 0; j < count; j++) {
          _data[old_left - 1 + j] = _data[old_left + j];
        }
        if (i != stack_num) {
          _right_bottoms[i]--;
        }
        _tops[i]--;
      }
      return;
    }
  } else {  // Если свободных ячеек больше одной
    std::vector<size_t> stack_sizes(_stacks_count);
    std::vector<size_t> min_caps(_stacks_count);
    // Считаем размеры стеков и минимальную нужную им вместимость
    for (size_t i = 0; i < _stacks_count; i++) {
      stack_sizes[i] =
          static_cast<size_t>(_tops[i]) + 1 - _left_bottoms[i];
      const size_t region_cap =
          _right_bottoms[i] - _left_bottoms[i] + 1;
      if (stack_sizes[i] > 0) {
        min_caps[i] = stack_sizes[i];
      } else {  // Пустому стеку оставляем одну ячейку
        min_caps[i] = region_cap > 0 ? 1 : 0;
      }
    }

    size_t left_slack = 0;
    size_t right_slack = 0;
    // Свободный запас слева и справа от текущего стека
    for (size_t i = 0; i < stack_num; i++) {
      const size_t region_cap =
          _right_bottoms[i] - _left_bottoms[i] + 1;
      left_slack += region_cap - min_caps[i];
    }
    for (size_t i = stack_num + 1; i < _stacks_count; i++) {
      const size_t region_cap =
          _right_bottoms[i] - _left_bottoms[i] + 1;
      right_slack += region_cap - min_caps[i];
    }

    if (left_slack == 0 && right_slack == 0) {
      bool freed = false;
      // Разрешаем ближайшему пустому стеку стать нулевым
      for (size_t dist = 1; dist < _stacks_count && !freed; dist++) {
        if (stack_num >= dist) {
          const size_t idx = stack_num - dist;
          if (stack_sizes[idx] == 0 && min_caps[idx] > 0) {
            min_caps[idx] = 0;
            freed = true;
          }
        }
        if (!freed && stack_num + dist < _stacks_count) {
          const size_t idx = stack_num + dist;
          if (stack_sizes[idx] == 0 && min_caps[idx] > 0) {
            min_caps[idx] = 0;
            freed = true;
          }
        }
      }
      left_slack = 0;
      right_slack = 0;
      for (size_t i = 0; i < stack_num; i++) {
        const size_t region_cap =
            _right_bottoms[i] - _left_bottoms[i] + 1;
        left_slack += region_cap - min_caps[i];
      }
      for (size_t i = stack_num + 1; i < _stacks_count; i++) {
        const size_t region_cap =
            _right_bottoms[i] - _left_bottoms[i] + 1;
        right_slack += region_cap - min_caps[i];
      }
    }

    // Сдвиг целевого стека: size % free + 1 в пределах запаса
    size_t shift_amount =
        stack_sizes[stack_num] % free_capacity_items_count + 1;
    std::vector<size_t> moves(_stacks_count, 0);

    if (left_slack > 0) {  // Сдвигаем стек влево вместе с левыми соседями
      shift_amount = std::min(shift_amount, left_slack);
      moves[stack_num] = shift_amount;
      size_t new_left_next = _left_bottoms[stack_num] - shift_amount;
      // Определяем, насколько сдвинуть левых соседей
      for (size_t i = stack_num; i > 0;) {
        --i;
        if (i == 0) {
          break;
        }
        const size_t old_left = _left_bottoms[i];
        const size_t new_right = new_left_next - 1;
        const size_t bound = new_right + 1 - min_caps[i];
        if (old_left > bound) {
          moves[i] = old_left - bound;
          new_left_next = bound;
        } else {
          new_left_next = old_left;
          break;
        }
      }

      // Сдвигаем данные слева направо, чтобы не затереть соседей
      for (size_t i = 0; i < _stacks_count; i++) {
        const size_t old_left = _left_bottoms[i];
        const int old_top = _tops[i];
        const size_t old_right = _right_bottoms[i];
        const size_t move = moves[i];
        const size_t count =
            static_cast<size_t>(old_top) + 1 - old_left;
        const size_t new_left = old_left - move;
        if (move > 0) {
          for (size_t k = 0; k < count; k++) {
            _data[new_left + k] = _data[old_left + k];
          }
        }
        size_t new_right = old_right;
        if (i + 1 < _stacks_count) {
          new_right = _left_bottoms[i + 1] - moves[i + 1] - 1;
        }
        _left_bottoms[i] = new_left;
        _tops[i] = old_top - static_cast<int>(move);
        _right_bottoms[i] = new_right;
      }
      return;
    } else if (right_slack > 0) {  // Сдвигаем вправо с правыми соседями
      shift_amount = std::min(shift_amount, right_slack);
      std::vector<size_t> right_grow(_stacks_count, 0);
      right_grow[stack_num] = shift_amount;
      size_t passed = shift_amount;
      // Определяем сдвиг и расширение правых соседей
      for (size_t i = stack_num + 1; i < _stacks_count; i++) {
        const size_t old_left = _left_bottoms[i];
        const size_t old_right = _right_bottoms[i];
        const size_t region_cap = old_right - old_left + 1;
        const size_t move = passed;
        moves[i] = move;
        if (move <= region_cap && region_cap - move >= min_caps[i]) {
          break;
        }
        size_t deficit = 0;
        if (move > region_cap) {
          deficit = move + min_caps[i] - region_cap;
        } else {
          deficit = min_caps[i] - (region_cap - move);
        }
        right_grow[i] = deficit;
        passed = deficit;
      }

      // Переносим данные справа налево, чтобы не затереть соседей
      for (size_t idx = _stacks_count; idx > 0;) {
        --idx;
        const size_t old_left = _left_bottoms[idx];
        const int old_top = _tops[idx];
        const size_t old_right = _right_bottoms[idx];
        const size_t move = moves[idx];
        const size_t grow = right_grow[idx];
        const size_t count =
            static_cast<size_t>(old_top) + 1 - old_left;
        if (move > 0) {
          for (size_t k = count; k > 0; k--) {
            _data[old_left + move + k - 1] =
                _data[old_left + k - 1];
          }
        }
        _left_bottoms[idx] = old_left + move;
        _tops[idx] = old_top + static_cast<int>(move);
        _right_bottoms[idx] = old_right + grow;
      }
      return;
    }
  }
}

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
      _tops[i] = static_cast<int>(left) - 1;
    } else {
      _right_bottoms[i] = left + stack_size - 1;
      _tops[i] = static_cast<int>(_left_bottoms[i]) - 1;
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
  _tops = new int[_stacks_count];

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
  int* new_tops = new int[other._stacks_count];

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
    throw std::out_of_range(
        std::string("Stack index ") + std::to_string(stack_num) +
        " is out of range (stacks_count = " + std::to_string(_stacks_count) +
        ")");
  }
  if (is_stack_full(stack_num)) {
    repack(stack_num);
    if (is_stack_full(stack_num)) {
      throw std::overflow_error("No free space for stack " +
                                std::to_string(stack_num));
    }
  }
  _data[++_tops[stack_num]] = elem;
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
T& Multistack<T>::bottom(size_t stack_num) {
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
  return _data[_left_bottoms[stack_num]];
}

template <typename T>
size_t Multistack<T>::size(size_t stack_num) const {
  if (stack_num >= _stacks_count) {
    throw std::out_of_range(
        std::string("Stack index ") + std::to_string(stack_num) +
        " is out of range (stacks_count = " + std::to_string(_stacks_count) +
        ")");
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
  if (!(_right_bottoms[n] ==
        _tops[n])) {  // Если stack_size = 0 то возвращено все равно будет true
    return false;
  }
  return true;
}
#endif  // LIB_MULTISTACK_MULTISTACK_H_
