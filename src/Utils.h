#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <algorithm>

template <typename T>
void compareTopThree(const T& a, const T& b, const T& c) {
    T first = a;
    T second = b;
    T third = c;

    if (first < second) std::swap(first, second);
    if (first < third) std::swap(first, third);
    if (second < third) std::swap(second, third);

    std::cout << "Descending order:\n"
              << "1. " << first << "\n"
              << "2. " << second << "\n"
              << "3. " << third << "\n" << std::endl;
}

#endif
