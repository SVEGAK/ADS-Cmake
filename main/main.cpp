// Copyright 2024 Marina Usova

#include <iostream>

#include "../lib_algorithms/algorithms.h"

// #define EASY_EXAMPLE
#ifdef EASY_EXAMPLE

#include <iomanip>

int main() {
  int a, b;
  float result;

  a = 1;
  b = 4;

  try {
    result = division(a, b);
    std::cout << a << " / " << b << " = " << std::setprecision(2) << result
              << std::endl;
  } catch (std::exception err) {
    std::cerr << err.what() << std::endl;
  }

  a = 1;
  b = 0;

  try {
    result = division(a, b);
    std::cout << a << " / " << b << " = " << std::setprecision(2) << result
              << std::endl;
  } catch (std::exception err) {
    std::cerr << err.what() << std::endl;
  }

  return 0;
}

#endif  // EASY_EXAMPLE

// Copyright 2026 SVEGAK/Novikov R

// #define ERATOSTHENES_EXAMPLE
#ifdef ERATOSTHENES_EXAMPLE

#include "../lib_set/set.h"
int main() {
  size_t n;

  n = 22;

  try {
    Set primes = Eratosthenes(n);
    std::cout << "Primes up to " << n << ": " << primes << std::endl;
  } catch (std::exception& err) {
    std::cerr << err.what() << std::endl;
  }

  n = 1;

  try {
    Set primes = Eratosthenes(n);
    std::cout << "Primes up to " << n << ": " << primes << std::endl;
  } catch (std::exception& err) {
    std::cerr << err.what() << std::endl;
  }

  return 0;
}

#endif  // ERATOSTHENES_EXAMPLE

// Copyright 2026 SVEGAK/Novikov R

#define CALCULATOR_EXAMPLE
#ifdef CALCULATOR_EXAMPLE

#include "../main/calculator_app.h"
int main() {
  system("chcp 65001");
  system("cls");
  CalculatorApp app;
  app.run();
  return 0;
}

#endif  // CALCULATOR_EXAMPLE
