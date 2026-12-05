// Copyright 2024 Marina Usova

// #define EASY_EXAMPLE
#ifdef EASY_EXAMPLE

#include <iomanip>
#include <iostream>

#include "../lib_algorithms/algorithms.h"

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

#define ERATOSTHENES_EXAMPLE
#ifdef ERATOSTHENES_EXAMPLE

#include <iostream>

#include "../lib_algorithms/algorithms.h"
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