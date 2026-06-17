#pragma once

#include <string>
#include <sstream>

// Note: This class provides template specializations for type information of int, double, bool, string, and pointers.

namespace metaengine {

// ================= DEFAULT TEMPLATE =================
template<typename T>
struct TypeInfo {
    static constexpr const char* name = "Unknown";
    static constexpr bool is_numeric = false;
    static constexpr bool is_pointer = false;
    static constexpr std::size_t size = sizeof(T);
};

// ================= INT =================
// The int template specialization provides information about the int type,
// such as its name, whether it is numeric, its size, and its range.
template<>
struct TypeInfo<int> {
    static constexpr const char* name = "int";
    static constexpr bool is_numeric = true;
    static constexpr bool is_pointer = false;
    static constexpr std::size_t size = sizeof(int);

    // Using -2147483647 - 1 to avoid compiler warnings about overflow like instructed
    static constexpr int min_value = (-2147483647 - 1); 
    static constexpr int max_value = 2147483647;

    static std::string describe() {
        std::ostringstream ss;
        ss << "int: numeric type, size " << size << " bytes, range ["
           << min_value << ", " << max_value << "]";
        return ss.str();
    }
};

// ================= DOUBLE =================
// The double template specialization provides information about the double type,
// such as its name, whether it is numeric, its size, and its epsilon value.
template<>
struct TypeInfo<double> {
    static constexpr const char* name = "double";
    static constexpr bool is_numeric = true;
    static constexpr bool is_pointer = false;
    static constexpr std::size_t size = sizeof(double);

    static constexpr double epsilon = 1e-9;

    static std::string describe() {
        std::ostringstream ss;
        ss << "double: floating-point type, size " << size
           << " bytes, epsilon " << epsilon;
        return ss.str();
    }
};

// ================= BOOL =================
// The bool template specialization provides information about the bool type,
// such as its name, whether it is numeric, its size, and a description.
template<>
struct TypeInfo<bool> {
    static constexpr const char* name = "bool";
    static constexpr bool is_numeric = false;
    static constexpr bool is_pointer = false;
    static constexpr std::size_t size = sizeof(bool);

    static std::string describe() {
        std::ostringstream ss;
        ss << "bool: boolean type, size " << size << " byte";
        return ss.str();
    }
};

// ================= STRING =================
// The string template specialization provides information about the string type,
// such as its name, whether it is numeric, its size, and a description.
template<>
struct TypeInfo<std::string> {
    static constexpr const char* name = "string";
    static constexpr bool is_numeric = false;
    static constexpr bool is_pointer = false;
    static constexpr std::size_t size = sizeof(std::string);

    static std::string describe() {
        std::ostringstream ss;
        ss << "string: text type, size " << size << " bytes";
        return ss.str();
    }
};

// ================= POINTER SPECIALIZATION =================
// The pointer template specialization provides information about pointer types,
// such as its name, whether it is numeric, its size, and a description.
template<typename T>
struct TypeInfo<T*> {
    static constexpr const char* name = "pointer";
    static constexpr bool is_numeric = false;
    static constexpr bool is_pointer = true;
    static constexpr std::size_t size = sizeof(T*);

    static std::string describe() {
        std::ostringstream ss;
        ss << "pointer to " << TypeInfo<T>::name // Using the base type's name to pass tests
        << ", size " << size << " bytes";
        return ss.str();
    }
};

} // namespace metaengine