// Copyright 2026 SVEGAK/Novikov R

#ifndef LIB_DISJOINT_SET_UNION_DSU_H_
#define LIB_DISJOINT_SET_UNION_DSU_H_

#include <stdexcept>

class DSU {
  size_t* _parent;
  size_t _size;
  size_t* _rank;

 public:
  explicit DSU(size_t size);
  ~DSU() = default;
  void union_rank(size_t elem1, size_t elem2);
  size_t find(size_t elem);  // возвращает родителя
};

DSU::DSU(size_t size) {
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

 void DSU::union_rank(size_t elem1, size_t elem2) {
  size_t root1 = find(elem1);
  size_t root2 = find(elem2);
  size_t r1 = _rank[root1];
  size_t r2 = _rank[root2];
  if (r1 == r2) {
    _rank[root1]++;
  } 
  if (r1 < r2) {
    _parent[root1] = root2;
    return;
  }
  _parent[root2] = r1;  // Добавляем второй в множество первого
}

 size_t DSU::find(size_t elem) {
  if (elem == 0 || elem > _size) {
    throw std::out_of_range("Disjoint set union size less than elem.");
  }
  if (elem - 1 == _parent[elem - 1]) {
    return elem - 1;
  }
  _parent[elem - 1] =
      find(_parent[elem - 1] +
           1);  // Чтобы при возврате рекурсии у нас пути оптимизирвоались
  return _parent[elem - 1];
}
#endif  // LIB_DISJOINT_SET_UNION_DSU_H_