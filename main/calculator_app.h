// Copyright 2026 SVEGAK/Novikov R

#ifndef MAIN_CALCULATOR_APP_H_
#define MAIN_CALCULATOR_APP_H_

#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

#include "../lib_expression/expression.h"

class CalculatorApp {
  std::unique_ptr<Expression> _expression;

  void print_menu() const {  // Вывод меню и текущего выражения
    std::cout << "Expression: "
              << (_expression ? _expression->str() : "empty") << std::endl;
    std::cout << "1. Create expr" << std::endl;
    std::cout << "2. Set Vars" << std::endl;
    std::cout << "3. Calculate" << std::endl;
    std::cout << "0. Exit" << std::endl;
  }

  void create_expression() {  // Создание и разбор нового выражения
    std::cout << "Введите выражение: ";
    std::string input;
    if (!std::getline(std::cin, input)) {
      return;
    }
    try {
      std::unique_ptr<Expression> candidate(new Expression(input));
      candidate->parse();
      _expression = std::move(candidate);
      std::cout << "Выражение успешно разобрано." << std::endl;
    } catch (const ParseError& err) {
      const std::string prefix = "Выражение: ";
      const size_t prefix_width = 11;  // Ширина префикса в колонках
      std::cout << prefix << input << std::endl;
      std::cout << std::string(prefix_width + err.position(), ' ') << "^"
                << std::endl;
      std::cout << err.what() << std::endl;
    } catch (const std::exception& err) {
      std::cout << "Ошибка: " << err.what() << std::endl;
    }
  }

  void set_vars() {  // Задание одной переменной
    if (!_expression) {
      std::cout << "Сначала создайте Expression (пункт 1)." << std::endl;
      return;
    }
    std::cout << "Введите ОДНУ переменную (например, x = 7): ";
    std::string input;
    if (!std::getline(std::cin, input)) {
      return;
    }
    try {
      _expression->set_var(input);
      std::cout << "Переменная задана." << std::endl;
    } catch (const std::exception& err) {
      std::cout << "Ошибка: " << err.what() << std::endl;
    }
  }

  void calculate() {  // Вычисление текущего выражения
    if (!_expression) {
      std::cout << "Сначала создайте Expression (пункт 1)." << std::endl;
      return;
    }
    try {
      double result = _expression->calculate();
      std::cout << "Результат: " << std::setprecision(15) << result
                << std::endl;
    } catch (const std::exception& err) {
      std::cout << "Ошибка: " << err.what() << std::endl;
    }
  }

 public:
  void run() {  // Запуск цикла меню
    std::string choice;
    while (true) {
      print_menu();
      std::cout << "Выберите пункт: ";
      if (!std::getline(std::cin, choice)) {
        break;
      }
      if (choice == "0") {
        break;
      } else if (choice == "1") {
        create_expression();
      } else if (choice == "2") {
        set_vars();
      } else if (choice == "3") {
        calculate();
      } else {
        std::cout << "Неверный пункт меню." << std::endl;
      }
      std::cout << std::endl;
    }
  }
};

#endif  // MAIN_CALCULATOR_APP_H_
