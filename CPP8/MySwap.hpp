#pragma once

#include <iostream>
#include <string>

// Note: This class demonstrates template specialization for a swap function.
// The generic and the Bool version use a temporary variable.
// The int specialization uses XOR swap.
// The string specialization uses the built-in swap method.

namespace metaengine {

// ================= GENERIC SWAP =================

template<typename T>
void mySwap(T& a, T& b) {
    std::cout << "Generic swap" << std::endl;

    T temp = a;
    a = b;
    b = temp;
}

// ================= INT SPECIALIZATION =================

template<>
inline void mySwap<int>(int& a, int& b) {
    std::cout << "Int XOR swap" << std::endl;

    if (&a == &b) return;

    a = a ^ b;
    b = a ^ b;
    a = a ^ b;
}

// ================= STRING SPECIALIZATION =================

template<>
inline void mySwap<std::string>(std::string& a, std::string& b) {
    std::cout << "String optimized swap" << std::endl;
    a.swap(b);
}

// ================= BOOL SPECIALIZATION =================

template<>
inline void mySwap<bool>(bool& a, bool& b) {
    std::cout << "Bool logical swap" << std::endl;

    bool temp = a;
    a = b;
    b = temp;
}

} // namespace metaengine