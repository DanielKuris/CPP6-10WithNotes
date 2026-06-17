#ifndef QUEUE_HPP
#define QUEUE_HPP

#include "Container.hpp"
#include <stdexcept>

namespace containers {

template<typename T>
class Queue {
private:
    Container<T> data;

public:
    Queue() = default;

    // ---------- Core operations ----------
    void enqueue(const T& value) {
        data.add(value);
    }

    T dequeue() {
        if (data.isEmpty()) {
            throw std::underflow_error("Queue is empty");
        }

        T value = data.get(0);
        data.removeAt(0);
        return value;
    }

    T& front() {
        if (data.isEmpty()) {
            throw std::underflow_error("Queue is empty");
        }

        return data.get(0);
    }

    const T& front() const {
        if (data.isEmpty()) {
            throw std::underflow_error("Queue is empty");
        }

        return data.get(0);
    }

    T& back() {
        if (data.isEmpty()) {
            throw std::underflow_error("Queue is empty");
        }

        return data.get(data.getCount() - 1);
    }

    const T& back() const {
        if (data.isEmpty()) {
            throw std::underflow_error("Queue is empty");
        }

        return data.get(data.getCount() - 1);
    }

    int size() const {
        return data.getCount();
    }

    bool isEmpty() const {
        return data.isEmpty();
    }

    // ---------- Iteration (front → back) ----------
    auto begin() { return data.begin(); } // Auto lets the compiler deduce the return type based on the return value of data.begin()
    auto end() { return data.end(); }

    auto begin() const { return data.begin(); }
    auto end() const { return data.end(); }
};

} // namespace containers

#endif