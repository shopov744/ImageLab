#pragma once
#include <cstddef>
#include <stdexcept>

template <typename T>
class MyVector {
    T* data;
    std::size_t count;
    std::size_t cap;

    void resize(std::size_t newCap) {
        T* nd = new T[newCap];
        for (std::size_t i = 0; i < count; ++i) {
            nd[i] = data[i];
        }

        delete[] data;
        data = nd;
        cap = newCap;
    }

public:
    MyVector() : data(nullptr), count(0), cap(0) {}

    MyVector(const MyVector& other) : data(nullptr), count(other.count), cap(other.cap) {
        data = cap ? new T[cap] : nullptr;

        for (std::size_t i = 0; i < count; ++i) {
            data[i] = other.data[i];
        }
    }

    MyVector(MyVector&& other) noexcept : data(other.data), count(other.count), cap(other.cap) {
        other.data = nullptr;
        other.count = 0;
        other.cap = 0;

    }

    MyVector& operator=(const MyVector& other) {
        if (this != &other) {
            delete[] data;
            count = other.count;
            cap = other.cap;
            data = cap ? new T[cap] : nullptr;

            for (std::size_t i = 0; i < count; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    MyVector& operator=(MyVector&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            count = other.count;
            cap = other.cap;
            other.data = nullptr;
            other.count = 0;
            other.cap = 0;
        }
        return *this;
    }

    ~MyVector() {
        delete[] data;
    }

    void pushBack(const T& value) {
        if (count == cap) {
            resize(cap == 0 ? 2 : cap * 2);
        }

        data[count++] = value;


    }

    void removeAt(std::size_t index) {
        if (index >= count) {
            throw std::out_of_range("Invalid vector index");
        }

        for (std::size_t i = index; i + 1 < count; ++i) {
            data[i] = data[i + 1];
        }

        --count;
    }

    void clear() {
        count = 0;
    }

    std::size_t size() const {
        return count;
    }

    bool empty() const {
        return count == 0;
    }

    T& operator[](std::size_t index) {
        if (index >= count) {
            throw std::out_of_range("Invalid vector index");
        }
        return data[index];

    }

    const T& operator[](std::size_t index) const {
        if (index >= count) {
            throw std::out_of_range("Invalid vector index");
        }
        return data[index];
    }
};