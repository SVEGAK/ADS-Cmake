// Copyright 2026 SVEGAK/Novikov R

#include "../lib_expression/expression.h"

#include <cctype>
#include <cmath>
#include <stdexcept>
#include <string>

#include "../lib_algorithms/algorithms.h"

namespace {

// Приоритет бинарных операторов.
int priority_of(char op) {
  switch (op) {
    case '+':
      return 1;
    case '-':
      return 1;
    case '*':
      return 2;
    case '/':
      return 2;
    case '^':
      return 4;
    default:
      return 0;
  }
}

// Реализации функций. TODO(roman): заменить рядами Тейлора с учётом
// ограничений и сходимости (сейчас используются стандартные функции как
// заглушка, чтобы парсер собирался и работал).
double fn_sin(double x) { return std::sin(x); }
double fn_cos(double x) { return std::cos(x); }
double fn_tg(double x) { return std::tan(x); }
double fn_ctg(double x) { return 1.0 / std::tan(x); }
double fn_abs(double x) { return x < 0.0 ? -x : x; }
double fn_log(double x) { return std::log10(x); }
double fn_ln(double x) { return std::log(x); }

// Возвращает указатель на реализацию функции по её имени или nullptr.
double (*lookup_function(const std::string& name))(double) {
  if (name == "sin") return fn_sin;
  if (name == "cos") return fn_cos;
  if (name == "tg") return fn_tg;
  if (name == "ctg") return fn_ctg;
  if (name == "abs") return fn_abs;
  if (name == "log") return fn_log;
  if (name == "ln") return fn_ln;
  return nullptr;
}

}  // namespace

Expression::Expression(std::string user_expr)
    : _expr_str(std::move(user_expr)), _expr(), _variables() {}

void Expression::parse() {  // Построение списка лексем
  _expr.clear();

  // Проверка баланса скобок. Для пустой строки не проверяем.
  if (!_expr_str.empty() && !check_breckets(_expr_str)) {
    throw std::invalid_argument("Некорректные скобки.");
  }

  size_t i = 0;
  const size_t n = _expr_str.size();

  while (i < n) {
    char c = _expr_str[i];

    if (c == ' ' || c == '\t') {
      ++i;
    } else if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
      i = parse_number(i);
    } else if (std::isalpha(static_cast<unsigned char>(c))) {
      i = parse_word(i);
    } else if (c == '(') {
      _expr.push_back(Lexem("(", OpenBrecket));
      ++i;
    } else if (c == ')') {
      _expr.push_back(Lexem(")", ClosedBrecket));
      ++i;
    } else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
      i = parse_operator(i);
    } else {
      throw std::invalid_argument(std::string("Неизвестный символ: ") + c);
    }
  }
}

size_t Expression::parse_number(size_t pos) {
  std::string str_num;
  bool has_dot = false;

  while (pos < _expr_str.size()) {
    char c = _expr_str[pos];
    if (std::isdigit(static_cast<unsigned char>(c))) {
      str_num += c; // Просто конкатенация двух строк
    } else if ((c == '.' || c == ',') && !has_dot) {
      has_dot = true;
      str_num += '.';
    } else if (c == '.' || c == ',') {
      // Вторая точка или запятая в числе ошибка (например, "1.2.3").
      throw std::invalid_argument("Некорректное число.");
    } else {
      break;
    }
    ++pos;
  }

  if (str_num.empty() || str_num == ".") {
    throw std::invalid_argument("Некорректное число.");
  }

  double value = std::stod(str_num);
  _expr.push_back(Lexem(str_num, Constant, value));
  return pos;
}

size_t Expression::parse_word(size_t pos) {
  std::string word;
  while (pos < _expr_str.size() &&
         std::isalpha(static_cast<unsigned char>(_expr_str[pos]))) {
    word += _expr_str[pos++];
  }

  if (word.size() == 1) {
    // Имя переменной одна буква
    _expr.push_back(Lexem(word, Variable));
  } else {
    double (*fn)(double) = lookup_function(word);
    if (fn == nullptr) {
      throw std::invalid_argument("Неизвестное имя: " + word);
    }
    _expr.push_back(
        Lexem(word, Function, std::numeric_limits<double>::max(), 5, fn));
  }
  return pos;
}

size_t Expression::parse_operator(size_t pos) {
  char op = _expr_str[pos];

  // Унарный оператор, если слева нет операнда: начало выражения, оператор
  // или открывающая скобка/функция.
  bool unary = _expr.is_empty();
  if (!unary) {
    TypeLexem prev = _expr.back().type;
    unary = (prev == Operator || prev == UnOperator || prev == OpenBrecket ||
             prev == Function);
  }

  if (unary && (op == '+' || op == '-')) {
    if (op == '+') {
      // Унарный плюс добавлять в список лексем незачем
      return pos + 1;
    }
    // Унарный минус.
    _expr.push_back(Lexem("-", UnOperator,
                          std::numeric_limits<double>::max(), 3));
    return pos + 1;
  }

  _expr.push_back(Lexem(std::string(1, op), Operator,
                        std::numeric_limits<double>::max(),
                        priority_of(op)));
  return pos + 1;
}