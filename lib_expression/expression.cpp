// Copyright 2026 SVEGAK/Novikov R

#include "../lib_expression/expression.h"

#include <cctype>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "../lib_algorithms/algorithms.h"

namespace {  // Инкапсулируем все константы, необходимые методы

// Позиция последнего непробельного символа строки.
size_t last_non_space_position(const std::string& str) {
  for (size_t i = str.size(); i > 0; i--) {
    char c = str[i - 1];
    if (c != ' ' && c != '\t') {
      return i - 1;
    }
  }
  return 0;
}

// Позиция первой ошибки в расстановке скобок.
size_t find_bracket_error(const std::string& str) {
  std::vector<std::pair<char, size_t>> stack;
  for (size_t i = 0; i < str.size(); i++) {
    char c = str[i];
    if (c == '(' || c == '[' || c == '{') {
      stack.push_back(std::make_pair(c, i));
    } else if (c == ')' || c == ']' || c == '}') {
      if (stack.empty()) {
        return i;
      }
      char open = stack.back().first;
      bool match = (open == '(' && c == ')') || (open == '[' && c == ']') ||
                   (open == '{' && c == '}');
      if (!match) {
        return i;
      }
      stack.pop_back();
    }
  }
  if (!stack.empty()) {
    return stack.back().second;
  }
  return str.size();
}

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

const double kPi = 3.14159265358979323846;
const double kTwoPi = 2.0 * kPi;
const double kHalfPi = kPi / 2.0;
const double kLn2 = 0.69314718055994530942;
const double kLn10 = 2.30258509299404568402;

// Приведение аргумента к [-pi, pi] по периодичности 2*pi.
double reduce_period(double x) {
  double k = std::round(x / kTwoPi);
  return x - k * kTwoPi;
}

// Ряд Маклорена для sin на [-pi/2, pi/2].
double maclaurin_sin(double x) {
  double term = x;
  double sum = x;
  for (int n = 1; n <= 10; n++) {
    term *= -x * x / ((2.0 * n) * (2.0 * n + 1.0));
    sum += term;
  }
  return sum;
}

// Ряд Маклорена для cos на [-pi/2, pi/2].
double maclaurin_cos(double x) {
  double term = 1.0;
  double sum = 1.0;
  for (int n = 1; n <= 10; n++) {
    term *= -x * x / ((2.0 * n - 1.0) * (2.0 * n));
    sum += term;
  }
  return sum;
}

// ln(x) = k*ln(2) + 2*atanh((m-1)/(m+1)), x = m*2^k, m in [1, 2).
double ln_series(double x) {
  if (x <= 0.0) {
    throw std::invalid_argument("ln: x must be > 0.");
  }
  int exp = 0;
  double m = std::frexp(x, &exp);  // x = m * 2^exp, m in [0.5, 1)
  m *= 2.0;
  exp -= 1;  // m in [1, 2)
  double t = (m - 1.0) / (m + 1.0);
  double t2 = t * t;
  double term = t;
  double sum = t;
  for (int n = 1; n < 100; n++) {
    term *= t2;
    double add = term / (2.0 * n + 1.0);
    sum += add;
    if (std::fabs(add) < 1e-16) {
      break;
    }
  }
  return exp * kLn2 + 2.0 * sum;
}

double fn_sin(double x) {
  double r = reduce_period(x);
  if (r > kHalfPi) {
    return maclaurin_sin(kPi - r);
  }
  if (r < -kHalfPi) {
    return -maclaurin_sin(kPi + r);
  }
  return maclaurin_sin(r);
}

double fn_cos(double x) {
  double r = reduce_period(x);
  if (r < 0.0) {
    r = -r;
  }
  if (r > kHalfPi) {
    return -maclaurin_cos(kPi - r);
  }
  return maclaurin_cos(r);
}

double fn_tg(double x) {
  double s = fn_sin(x);
  double c = fn_cos(x);
  if (std::fabs(c) < 1e-15) {
    throw std::invalid_argument("tg: cos(x) = 0.");
  }
  return s / c;
}

double fn_ctg(double x) {
  double s = fn_sin(x);
  double c = fn_cos(x);
  if (std::fabs(s) < 1e-15) {
    throw std::invalid_argument("ctg: sin(x) = 0.");
  }
  return c / s;
}

double fn_abs(double x) {
  if (x < 0.0) {
    return -x;
  }
  return x;
}

double fn_log(double x) {
  if (x <= 0.0) {
    throw std::invalid_argument("log: x must be > 0.");
  }
  return ln_series(x) / kLn10;
}

double fn_ln(double x) { return ln_series(x); }

using FunctionPtr = double (*)(double);

// Возвращает указатель на реализацию функции по её имени или nullptr.
FunctionPtr lookup_function(const std::string& name) {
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

  // Проверка баланса скобок; пустая строка не проверяется.
  if (!_expr_str.empty() && !check_breckets(_expr_str)) {
    throw ParseError(find_bracket_error(_expr_str), "Некорректные скобки.");
  }

  enum ParserState { ExpectOperand, AfterOperand, ExpectOpenBracket };
  ParserState state = ExpectOperand;
  bool seen_non_space = false;

  size_t i = 0;
  const size_t n = _expr_str.size();

  while (i < n) {
    char c = _expr_str[i];

    if (c == ' ' || c == '\t') {
      i++;
      continue;
    }
    seen_non_space = true;

    // После имени функции всегда идёт открывающая скобка.
    if (state == ExpectOpenBracket) {
      if (c != '(') {
        throw ParseError(i, "После функции ожидается '('.");
      }
      _expr.push_back(Lexem("(", OpenBrecket));
      state = ExpectOperand;
      i++;
      continue;
    }

    if (state == ExpectOperand) {
      if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
        i = parse_number(i);
        state = AfterOperand;
      } else if (std::isalpha(static_cast<unsigned char>(c))) {
        i = parse_word(i);
        if (_expr.back().type == Function) {
          state = ExpectOpenBracket;
        } else {
          state = AfterOperand;
        }
      } else if (c == '(') {
        _expr.push_back(Lexem("(", OpenBrecket));
        i++;
      } else if (c == '+' || c == '-') {
        i = parse_operator(i);
      } else {
        throw ParseError(
            i, std::string("Ожидается операнд, получен символ: ") + c);
      }
    } else {  // AfterOperand
      if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
        i = parse_operator(i);
        state = ExpectOperand;
      } else if (c == ')') {
        _expr.push_back(Lexem(")", ClosedBrecket));
        i++;
      } else if (std::isdigit(static_cast<unsigned char>(c)) || c == '.' ||
                 std::isalpha(static_cast<unsigned char>(c)) || c == '(') {
        throw ParseError(i, "Ожидается оператор между операндами.");
      } else {
        throw ParseError(i, std::string("Неизвестный символ: ") + c);
      }
    }
  }

  if (state == ExpectOpenBracket) {
    throw ParseError(last_non_space_position(_expr_str),
                     "После функции ожидается '('.");
  }
  if (seen_non_space && state != AfterOperand) {
    throw ParseError(last_non_space_position(_expr_str),
                     "Ожидается операнд.");
  }
}

void Expression::set_var(const std::string& input) {
  size_t pos = 0;
  while (pos < input.size() &&
         std::isspace(static_cast<unsigned char>(input[pos]))) {
    pos++;
  }

  if (pos >= input.size() ||
      !std::isalpha(static_cast<unsigned char>(input[pos]))) {
    throw std::invalid_argument("Ожидается имя переменной.");
  }
  char name = input[pos++];

  if (!has_variable(name)) {
    throw std::invalid_argument(std::string(
        "Переменная не встречается в выражении: ") + name);
  }

  while (pos < input.size() &&
         std::isspace(static_cast<unsigned char>(input[pos]))) {
    pos++;
  }
  if (pos >= input.size() || input[pos] != '=') {
    throw std::invalid_argument("Ожидается '='.");
  }
  pos++;

  while (pos < input.size() &&
         std::isspace(static_cast<unsigned char>(input[pos]))) {
    pos++;
  }
  if (pos >= input.size()) {
    throw std::invalid_argument("Ожидается значение переменной.");
  }

  size_t start = pos;
  if (input[pos] == '+' || input[pos] == '-') {
    pos++;
  }
  bool has_digit = false;
  bool has_dot = false;
  while (pos < input.size()) {
    char c = input[pos];
    if (std::isdigit(static_cast<unsigned char>(c))) {
      has_digit = true;
      pos++;
    } else if ((c == '.' || c == ',') && !has_dot) {
      has_dot = true;
      pos++;
    } else {
      break;
    }
  }
  if (!has_digit) {
    throw std::invalid_argument("Некорректное значение переменной.");
  }

  std::string num = input.substr(start, pos - start);
  for (size_t i = 0; i < num.size(); i++) {
    if (num[i] == ',') {
      num[i] = '.';
    }
  }

  while (pos < input.size() &&
         std::isspace(static_cast<unsigned char>(input[pos]))) {
    pos++;
  }
  if (pos != input.size()) {
    throw std::invalid_argument("Лишние символы после значения.");
  }

  double value = std::stod(num);
  for (size_t i = 0; i < _variables.size(); i++) {
    if (_variables[i].first == name) {
      _variables[i].second = value;
      return;
    }
  }
  _variables.push_back(std::make_pair(name, value));
}

size_t Expression::parse_number(size_t pos) {
  const size_t start = pos;
  std::string str_num;
  bool has_dot = false;

  while (pos < _expr_str.size()) {
    char c = _expr_str[pos];
    if (std::isdigit(static_cast<unsigned char>(c))) {
      str_num += c;  // Просто конкатенация двух строк
    } else if ((c == '.' || c == ',') && !has_dot) {
      has_dot = true;
      str_num += '.';
    } else if (c == '.' || c == ',') {
      // Вторая точка или запятая в числе ошибка (например, "1.2.3").
      throw ParseError(pos, "Некорректное число: повторный разделитель.");
    } else {
      break;
    }
    pos++;
  }

  if (str_num.empty() || str_num == ".") {
    throw ParseError(start, "Некорректное число.");
  }

  double value = 0.0;
  try {
    value = std::stod(str_num);
  } catch (const std::out_of_range&) {
    throw ParseError(start, "Число вне диапазона double.");
  } catch (const std::invalid_argument&) {
    throw ParseError(start, "Некорректное число.");
  }
  _expr.push_back(Lexem(str_num, Constant, value));
  return pos;
}

size_t Expression::parse_word(size_t pos) {
  const size_t start = pos;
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
      throw ParseError(start, "Неизвестное имя: " + word);
    }
    _expr.push_back(
        Lexem(word, Function, std::numeric_limits<double>::max(), 5, fn));
  }
  return pos;
}

size_t Expression::parse_operator(size_t pos) {
  char op = _expr_str[pos];

  // Унарный оператор, если слева нет операнда
  bool unary = _expr.is_empty();  // Операнда ещё не было
  if (!unary) {
    TypeLexem prev = _expr.back().type;
    unary = (prev == Operator || prev == UnOperator || prev == OpenBrecket ||
             prev == Function);
  }

  if (unary && (op == '+' || op == '-')) {  // Унарный оператор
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

bool Expression::has_variable(char name) const {
  for (const Lexem& lexem : _expr) {
    if (lexem.type == Variable && lexem.name[0] == name) {
      return true;
    }
  }
  return false;
}

double Expression::variable_value(char name) const {
  for (size_t i = 0; i < _variables.size(); i++) {
    if (_variables[i].first == name) {
      return _variables[i].second;
    }
  }
  throw std::invalid_argument(std::string("Неизвестная переменная: ") + name);
}

List<Lexem> Expression::reverse_polish_rec() const {
  List<Lexem> result;
  TStackOnList<Lexem> stack;

  for (const Lexem& lexem : _expr) {
    switch (lexem.type) {
      case Constant:
      case Variable:
        result.push_back(lexem);
        break;
      case OpenBrecket:
        stack.push(lexem);
        break;
      case Function:
        stack.push(lexem);
        break;
      case ClosedBrecket: {
        while (!stack.is_empty() && stack.top().type != OpenBrecket) {
          result.push_back(stack.pop());
        }
        if (stack.is_empty()) {
          throw std::invalid_argument("Несогласованные скобки.");
        }
        stack.pop();  // Выбрасываем открывающую скобку.
        if (!stack.is_empty() && stack.top().type == Function) {
          result.push_back(stack.pop());
        }
        break;
      }
      case UnOperator:
        // Унарный минус префиксный: кладём в стек, ничего не выталкивая.
        stack.push(lexem);
        break;
      case Operator: {
        while (!stack.is_empty() && stack.top().type != OpenBrecket) {
          const Lexem& top = stack.top();
          bool should_pop = false;
          if (top.type == Function) {
            should_pop = true;
          } else if (top.type == Operator || top.type == UnOperator) {
            if (lexem.name == "^") {
              // Правоассоциативный оператор.
              should_pop = top.priority > lexem.priority;
            } else {
              // Левоассоциативные операторы.
              should_pop = top.priority >= lexem.priority;
            }
          }
          if (!should_pop) {
            break;
          }
          result.push_back(stack.pop());
        }
        stack.push(lexem);
        break;
      }
    }
  }

  while (!stack.is_empty()) {
    Lexem top = stack.pop();
    if (top.type == OpenBrecket) {
      throw std::invalid_argument("Незакрытая скобка.");
    }
    result.push_back(top);
  }
  return result;
}

double Expression::calculate() const {
  List<Lexem> rpn = reverse_polish_rec();
  if (rpn.is_empty()) {
    throw std::invalid_argument("Пустое выражение.");
  }

  TStackOnList<double> stack;

  for (const Lexem& lexem : rpn) {
    switch (lexem.type) {
      case Constant:
        stack.push(lexem.value);
        break;
      case Variable:
        stack.push(variable_value(lexem.name[0]));  // Подставляем переменные
        break;
      case Operator: {
        if (stack.size() < 2) {
          throw std::invalid_argument("Некорректное выражение.");
        }
        double right = stack.pop();
        double left = stack.pop();
        char op = lexem.name[0];
        double result = 0.0;
        if (op == '+') {
          result = left + right;
        } else if (op == '-') {
          result = left - right;
        } else if (op == '*') {
          result = left * right;
        } else if (op == '/') {
          if (right == 0.0) {
            throw std::invalid_argument("Деление на ноль.");
          }
          result = left / right;
        } else if (op == '^') {
          result = std::pow(left, right);
        } else {
          throw std::invalid_argument("Неизвестный оператор.");
        }
        stack.push(result);
        break;
      }
      case UnOperator: {
        if (stack.is_empty()) {
          throw std::invalid_argument("Некорректное выражение.");
        }
        double a = stack.pop();
        stack.push(-a);
        break;
      }
      case Function: {
        if (stack.is_empty() || lexem.function == nullptr) {
          throw std::invalid_argument("Некорректное выражение.");
        }
        double a = stack.pop();
        stack.push(lexem.function(a));
        break;
      }
      case OpenBrecket:
      case ClosedBrecket:
        throw std::invalid_argument("Некорректная ОПЗ.");
    }
  }

  if (stack.size() != 1) {
    throw std::invalid_argument("Некорректное выражение.");
  }
  return stack.pop();
}
