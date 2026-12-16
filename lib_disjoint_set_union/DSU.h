// Copyright 2026 SVEGAK/Novikov R

#ifndef LIB_DISJOINT_SET_UNION_DSU_H_
#define LIB_DISJOINT_SET_UNION_DSU_H_

#include <stdexcept>
#include <string>

class DSU {
  size_t* _parent;  // предки каждого элемента(для корней - они сами)
  size_t _size;     // размер множества
  size_t* _rank;    // Высота поддерева каждой вершины

 public:
  inline explicit DSU(size_t size);
  ~DSU() {
    delete[] _parent;
    delete[] _rank;
  }

  void union_rank(size_t elem1, size_t elem2);
  size_t find(size_t elem);  // возвращает родителя

  // Запрещаем копирование, тк у нас ручное управление памятью
  DSU(const DSU&) = delete;
  DSU& operator=(const DSU&) = delete;
};

inline DSU::DSU(size_t size) {
  if (size == 0) {
    throw std::logic_error("DSU cannot be size 0.");
  }
  _parent = new size_t[size];  // 0...size-1
  for (size_t i = 0; i < size; i++) {
    _parent[i] = i;
  }
  _size = size;
  _rank = new size_t[size]();  // Заполняем нулями
}

inline void DSU::union_rank(size_t elem1, size_t elem2) {
  // Определяем родителя каждого элемента
  // find возвращает 1..size индекс, поэтому вычитаем 1 для работы с массивами
  size_t root1 = find(elem1) - 1;
  size_t root2 = find(elem2) - 1;

  if (root1 == root2) return;

  // Определяем высоту поддерева каждого элемента
  size_t rank1 = _rank[root1];
  size_t rank2 = _rank[root2];

  if (rank1 == rank2) {  // Если поддеревья одинаковой высоты
    _rank[root1]++;
  }
  if (rank1 < rank2) {
    _parent[root1] = root2;
    return;
  }
  _parent[root2] = root1;  // Добавляем подвешиваем второе к первому
}

inline size_t DSU::find(size_t elem) {
  if (elem == 0 || elem > _size) {
    throw std::out_of_range("Disjoint set union size: " +
                            std::to_string(_size) + " less than elem.");
  }

  // elem - 1 переводит 1..size индекс в 0..size-1
  if (elem - 1 == _parent[elem - 1]) {
    return elem;
  }

  if (_parent[elem - 1] != elem - 1) {
    // _parent[elem - 1] хранит 0..size-1 предка, поэтому +1 для вызова find, и
    // -1 для сохранения обратно
    _parent[elem - 1] =  // Оптимизация путей
        find(_parent[elem - 1] + 1) - 1;
  }
  return _parent[elem - 1] + 1;
}

#endif  // LIB_DISJOINT_SET_UNION_DSU_H_
