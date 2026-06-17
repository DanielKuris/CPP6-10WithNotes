#ifndef TYPE_TRAITS_UTILS_HPP
#define TYPE_TRAITS_UTILS_HPP

#include <string>
#include <type_traits>

namespace registration {

// Note: Implemented entirely inline , following instructions 

// ========== Type description ==========
template<typename T>
std::string describeType()
{
    if constexpr (std::is_integral<T>::value)
        return "integral";
    else if constexpr (std::is_floating_point<T>::value)
        return "floating-point";
    else if constexpr (std::is_same<T, std::string>::value)
        return "string";
    else if constexpr (std::is_pointer<T>::value)
        return "pointer";
    else
        return "unknown";
}

// ========== Numeric check ==========
template<typename T>
bool isNumeric()
{
    return std::is_integral<T>::value || std::is_floating_point<T>::value;
}

// ========== Type comparison ==========
template<typename T, typename U>
bool areSameType()
{
    // Using std::is_same to compare types T and U
    // is_same gets (T, U) and returns true if T and U are the same type, false otherwise
    return std::is_same<T, U>::value;
}

// ========== Numeric conversion ========== 
// This method requires precision of 2 for floating-point types
template<typename T>
std::string numericToString(T value)
{
    std::ostringstream out;

    if constexpr (std::is_floating_point<T>::value)
        out << std::fixed << std::setprecision(2);

    out << value;
    return out.str();
}

// ========== Safe addition ==========
template<typename T, typename U>
auto safeAdd(T a, U b)
{   
    // Using std::conditional_t to determine the return type based on the types of T and U
    // Std::conditional_t gets (condition, true_type, false_type) and returns true_type if condition is true, false_type otherwise
    // If both T and U are integral types, return long long to prevent overflow,
    // otherwise return the type of a + b
    using Result = std::conditional_t<
        std::is_integral<T>::value && std::is_integral<U>::value,
        long long,
        decltype(a + b)
    >;

    return static_cast<Result>(a + b);
}

// ========== Zero helper ==========
template<typename T>
T getZero()
{
    // Using value initialization to get the zero value for type T
    return T{};
}

} // namespace registration

#endif // TYPE_TRAITS_UTILS_HPP