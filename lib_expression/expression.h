// Copyright 2026 SVEGAK/Novikov R

#ifndef LIB_EXPRESSION_EXPRESSION_H_
#define LIB_EXPRESSION_EXPRESSION_H_

#include <cstddef>
#include <limits>
#include <stdexcept>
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

class ParseError : public std::invalid_argument {
  size_t _position;  // 0-based позиция в строке

  static std::string make_message(size_t position,
                                  const std::string& message) {  // Текст
    return "Ошибка в позиции " + std::to_string(position + 1) + ": " +
           message;
  }

 public:
  ParseError(size_t position, const std::string& message)
      : std::invalid_argument(make_message(position, message)),
        _position(position) {}
  size_t position() const noexcept { return _position; }  // Позиция ошибки
};

struct Lexem {
  std::string name;             // текст лексемы
  TypeLexem type;               // тип лексемы
  double value;                 // значение для Constant
  int priority;                 // приоритет оператора/функции
  double (*function)(double);   // реализация функции для Function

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
  std::string _expr_str;                        // исходная строка выражения
  List<Lexem> _expr;                            // лексемы в инфиксной форме
  TVector<std::pair<char, double>> _variables;  // переменные: имя - значение

  size_t parse_number(size_t pos);  // Разбор числа
  size_t parse_word(size_t pos);  // Разбор буквенного имени
  size_t parse_operator(size_t pos);  // Разбор оператора

  bool has_variable(char name) const;  // Есть ли переменная в выражении
  double variable_value(char name) const;  // Значение переменной по имени

 public:
  explicit Expression(std::string user_expr);

  void parse();  // Построение списка лексем _expr из _expr_str

  void set_var(const std::string& input);  // Задать одну переменную

  List<Lexem> reverse_polish_rec() const;  // Построить обратную польскую запись

  double calculate() const;  // Вычислить выражение по ОПЗ

  const std::string& str() const noexcept { return _expr_str; }
  const List<Lexem>& lexems() const noexcept { return _expr; }
  const TVector<std::pair<char, double>>& variables() const noexcept {
    return _variables;
  }
  TVector<std::pair<char, double>>& variables() noexcept { return _variables; }
};

#endif  // LIB_EXPRESSION_EXPRESSION_H_
