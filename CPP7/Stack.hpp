#ifndef STACK_HPP
#define STACK_HPP

#include "Container.hpp"
#include <stdexcept>

namespace containers {

template<typename T>
class Stack {
private:
    Container<T> data;

public:
    Stack() = default;

    // ---------- Core operations ----------
    void push(const T& value) {
        data.add(value);
    }

    T pop() {
        if (data.isEmpty()) {
            throw std::underflow_error("Stack is empty");
        }

        T value = data.get(data.getCount() - 1);
        data.removeAt(data.getCount() - 1);
        return value;
    }

    T& top() {
        if (data.isEmpty()) {
            throw std::underflow_error("Stack is empty");
        }

        return data.get(data.getCount() - 1);
    }

    const T& top() const {
        if (data.isEmpty()) {
            throw std::underflow_error("Stack is empty");
        }

        return data.get(data.getCount() - 1);
    }

    int size() const {
        return data.getCount();
    }

    bool isEmpty() const {
        return data.isEmpty();
    }

    // ---------- Iteration (back → front) ----------
    auto begin() { return data.begin(); } // Auto lets the compiler deduce the return type based on the return value of data.begin()
    auto end() { return data.end(); }

    auto begin() const { return data.begin(); }
    auto end() const { return data.end(); }
};
} // namespace containers

#endif