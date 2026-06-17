#ifndef CONTAINER_HPP
#define CONTAINER_HPP

#include <stdexcept>

namespace containers {

template<typename T>
class Container { // A class that is used as a data structure
private:
    T* data;
    int count;
    int capacity;
    static constexpr int DEFAULT_CAPACITY = 4;

        void resize() { 
        T* newData = new T[static_cast<size_t>(capacity) * 2];

        for (int i = 0; i < count; i++) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        capacity *= 2;
    }

public:
    class Iterator { // A nested class that is used to iterate through the elements of the container
    private:
        T* ptr;

    public:
        explicit Iterator(T* p = nullptr) : ptr(p) {}

        T& operator*() {
            return *ptr;
        }

        Iterator& operator++() {
            ++ptr;
            return *this;
        }

        bool operator!=(const Iterator& other) const {
            return ptr != other.ptr;
        }

        bool operator==(const Iterator& other) const {
            return ptr == other.ptr;
        }
    };

    Container()
        : data(new T[DEFAULT_CAPACITY]), count(0), capacity(DEFAULT_CAPACITY) {}

    explicit Container(int initialCapacity)
        : count(0), capacity(initialCapacity) 
    {

        if (initialCapacity <= 0) {
            throw std::invalid_argument("Capacity must be positive");
        }

        data = new T[static_cast<size_t>(capacity)];
    }

    Container(const Container& other)
        : data(new T[static_cast<size_t>(other.capacity)]),
          count(other.count),
          capacity(other.capacity) 
    {

        for (int i = 0; i < count; i++) {
            data[i] = other.data[i];
        }
    }

    Container& operator=(const Container& other) {
        if (this == &other) {
            return *this;
        }

        delete[] data;

        capacity = other.capacity;
        count = other.count;

        data = new T[static_cast<size_t>(capacity)];

        for (int i = 0; i < count; i++) {
            data[i] = other.data[i];
        }

        return *this;
    }

    ~Container() {
        delete[] data;
    }

    void add(const T& value) {
        if (count == capacity) {
            resize();
        }

        data[count++] = value;
    }

    T& get(int index) {
        if (index < 0 || index >= count) {
            throw std::out_of_range("Index out of range");
        }

        return data[index];
    }

    const T& get(int index) const {
        if (index < 0 || index >= count) {
            throw std::out_of_range("Index out of range");
        }

        return data[index];
    }

    void removeAt(int index) {
        if (index < 0 || index >= count) {
            throw std::out_of_range("Index out of range");
        }

        for (int i = index; i < count - 1; i++) {
            data[i] = data[i + 1];
        }

        count--;
    }

    void clear() {
        count = 0;
    }

    int getCount() const {
        return count;
    }

    int getCapacity() const {
        return capacity;
    }

    int getDefaultCapacity() const {
        return DEFAULT_CAPACITY;
    }

    bool isEmpty() const {
        return count == 0;
    }

    Iterator begin() {
        return Iterator(data);
    }

    Iterator end() {
        return Iterator(data + count);
    }

    Iterator begin() const {
        return Iterator(data);
    }

    Iterator end() const {
        return Iterator(data + count);
    }
};

} // namespace containers

#endif