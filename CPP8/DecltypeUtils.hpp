#pragma once

#include <type_traits>

// Note: This class provides methods where the types of the results are determined using decltype based on the input types.

namespace metaengine {

// ================= Core Methods =================

template<typename T, typename U>
auto add(T a, U b) -> decltype(a + b) {
    return a + b;
}

template<typename T, typename U>
auto multiply(T a, U b) -> decltype(a * b) {
    return a * b;
}

// NOTE:
// Just "return a > b ? a : b;" is not sufficient, as it can cause
// return-type deduction to produce a reference type (T& / U&).
// Therefore I explicitly force value construction of the result type.
template<typename T, typename U>
auto maxOf(T a, U b) -> decltype(a + b) {
    using R = decltype(a > b ? a : b);
    return (a > b) ? R(a) : R(b);
}

template<typename T, typename U>
auto minOf(T a, U b) -> decltype(a + b) {
    using R = decltype(a < b ? a : b);
    return (a < b) ? R(a) : R(b);
}

// ================= TYPE TRAITS =================

// Note: These methods use decltype to determine the type of the result of an operation and then
// check if it is a specific type (e.g., floating point, integral).

template<typename T, typename U>
constexpr bool isAddResultFloating() {
    using R = decltype(T{} + U{});
    return std::is_floating_point_v<R>;
}

template<typename T, typename U>
constexpr bool isMulResultIntegral() {
    using R = decltype(T{} * U{});
    return std::is_integral_v<R>;
}

} // namespace metaengine