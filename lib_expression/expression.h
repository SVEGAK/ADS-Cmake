// Copyright 2026 SVEGAK/Novikov R

#ifndef LIB_EXPRESSION_EXPRESSION_H_
#define LIB_EXPRESSION_EXPRESSION_H_

#include <cstddef>
#include <limits>
#include <string>
#include <utility>

#include "../lib_list/list.h"
#include "../lib_stack_on_list/stack_on_list.h"
#include "../lib_vector/TVector.h"

enum TypeLexem {
  Constant,
  Variable,
  OpenBrecket,
  ClosedBrecket,
  Function,
  Operator,
  UnOperator
};

struct Lexem {
  std::string name;
  TypeLexem type;
  double value;
  int priority;
  double (*function)(double);

  Lexem(std::string _name, TypeLexem _type,
        double _value = std::numeric_limits<double>::max(), int _priority = -1,
        double (*_function)(double) = nullptr)
      : name(std::move(_name)),
        type(_type),
        value(_value),
        priority(_priority),
        function(_function) {}
};

class Expression {
  std::string _expr_str;
  List<Lexem> _expr;
  TVector<std::pair<char, double>> _variables;

  // Разбор отдельных частей строки. Возвращают позицию после разобранного
  // фрагмента.
  size_t parse_number(size_t pos);
  size_t parse_word(size_t pos);
  size_t parse_operator(size_t pos);

 public:
  // Принимает строку выражения от пользователя (текст до парсинга).
  explicit Expression(std::string user_expr);

  // Строит список лексем _expr из _expr_str.
  void parse();

  const std::string& str() const noexcept { return _expr_str; }
  const List<Lexem>& lexems() const noexcept { return _expr; }
  const TVector<std::pair<char, double>>& variables() const noexcept {
    return _variables;
  }
  TVector<std::pair<char, double>>& variables() noexcept { return _variables; }
};

#endif  // LIB_EXPRESSION_EXPRESSION_H_