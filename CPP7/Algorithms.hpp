#ifndef ALGORITHMS_HPP
#define ALGORITHMS_HPP

#include "Container.hpp"
#include <sstream>
#include <functional>
#include <string>
#include <stdexcept>

namespace containers {

// ==================== FIND ====================
template<typename ContainerType, typename T>
int find(const ContainerType& c, const T& value) {
    int index = 0;

    for (const auto& elem : c) {
        if (elem == value) {
            return index;
        }
        index++;
    }

    return -1;
}

// ==================== COUNT ====================
template<typename ContainerType, typename T>
int count(const ContainerType& c, const T& value) {
    int cnt = 0;

    for (const auto& elem : c) {
        if (elem == value) {
            cnt++;
        }
    }

    return cnt;
}

// ==================== CONTAINS ====================
template<typename ContainerType, typename T>
bool contains(const ContainerType& c, const T& value) {
    return find(c, value) != -1;
}

// ==================== PRINT ====================
template<typename T>
void print(const Container<T>& c, std::ostream& os = std::cout) { // Generic print function for Container<T>
    if (c.isEmpty()) {
        os << "[]";
        return;
    }

    os << "[";

    bool first = true;
    for (const auto& elem : c) {
        if (!first) os << ", ";
        os << elem;
        first = false;
    }

    os << "]";
}

template<typename T>
void print(const Stack<T>& s, std::ostream& os = std::cout) { // Print function for Stack<T> that shows elements from bottom to top
    os << "Stack(bottom -> top): ";

    bool first = true;
    os << "[";
    for (const auto& elem : s) {
        if (!first) os << ", ";
        os << elem;
        first = false;
    }
    os << "]";
}

template<typename T>
void print(const Queue<T>& q, std::ostream& os = std::cout) { // Print function for Queue<T> that shows elements from front to back
    os << "Queue(front -> back): ";

    bool first = true;
    os << "[";
    for (const auto& elem : q) {
        if (!first) os << ", ";
        os << elem;
        first = false;
    }
    os << "]";
}

// ==================== TRANSFORM ====================
template<typename ContainerType, typename Func>
void transform(ContainerType& c, Func func) { // Applies func to each element in c and updates the element with the result
    for (auto& elem : c) {
        func(elem);
    }
}

// ==================== FILTER ====================
template<typename ContainerType, typename Predicate>
ContainerType filter(const ContainerType& c, Predicate pred) { // Returns a new container containing only the elements that satisfy the predicate 
    ContainerType result;

    for (const auto& elem : c) {
        if (pred(elem)) {
            result.add(elem);
        }
    }

    return result;
}

// ==================== SUM ====================
template<typename ContainerType>
auto sum(const ContainerType& c) {
    using ValueType = std::decay_t<decltype(*c.begin())>;; // Deduces the type of the elements in the container
                                                            // std::decay_t removes references and const qualifiers, providing the underlying type of the elements
    ValueType total{};

    for (const auto& elem : c) {
        total = total + elem;
    }

    return total;
}

// ==================== MIN ====================
template<typename ContainerType>
auto min(const ContainerType& c) {
    if (c.isEmpty()) {
        throw std::underflow_error("Container is empty");
    }

    auto it = c.begin();
    auto minimum = *it;
    ++it;

    for (; it != c.end(); ++it) {
        if (*it < minimum) {
            minimum = *it;
        }
    }

    return minimum;
}

// ==================== MAX ====================
template<typename ContainerType>
auto max(const ContainerType& c) {
    if (c.isEmpty()) {
        throw std::underflow_error("Container is empty");
    }

    auto it = c.begin();
    auto maximum = *it;
    ++it;

    for (; it != c.end(); ++it) {
        if (*it > maximum) {
            maximum = *it;
        }
    }

    return maximum;
}

// ==================== TO STRING ====================
template<typename ContainerType>
std::string containersToString(const ContainerType& c) { // Cannot name toString as it clashes with DOCTEST's toString function
    std::ostringstream oss;                              // Therefore it is wrapped by a toString function in the global namespace that calls this one
    print(c, oss);
    return oss.str();
}

// ==================== REVERSE ====================
template<typename ContainerType>
void reverse(ContainerType& c) {
    if (c.isEmpty()) return;

    int i = 0;
    int j = c.getCount() - 1;

    while (i < j) {
        auto temp = c.get(i);
        c.get(i) = c.get(j);
        c.get(j) = temp;

        i++;
        j--;
    }
}

} // namespace containers

template<typename ContainerType>
std::string toString(const ContainerType& c) { // A global toString function that calls the containersToString function in the containers namespace
    return containers::containersToString(c);
}

#endif