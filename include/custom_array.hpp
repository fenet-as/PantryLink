
#ifndef CUSTOM_ARRAY_HPP
#define CUSTOM_ARRAY_HPP

#include <stdexcept>
#include <utility>

template <typename T>
class CustomArray {
private:
    T* data;
    int currentSize;
    int currentCapacity;

    void resize(int newCapacity) {
        T* newData = new T[newCapacity];

        try {
            for (int i = 0; i < currentSize; i++) {
                newData[i] = data[i];
            }
        } catch (...) {
            delete[] newData;
            throw;
        }

        delete[] data;
        data = newData;
        currentCapacity = newCapacity;
    }

    void swap(CustomArray& other) noexcept {
        std::swap(data, other.data);
        std::swap(currentSize, other.currentSize);
        std::swap(currentCapacity, other.currentCapacity);
    }

public:
    // Constructor
    CustomArray() {
        currentCapacity = 2;
        currentSize = 0;
        data = new T[currentCapacity];
    }

    // Copy constructor
    CustomArray(const CustomArray& other) {
        currentCapacity = other.currentCapacity;
        currentSize = 0;
        data = new T[currentCapacity];

        try {
            for (int i = 0; i < other.currentSize; i++) {
                data[i] = other.data[i];
                currentSize++;
            }
        } catch (...) {
            delete[] data;
            throw;
        }
    }

    // Copy assignment operator
    CustomArray& operator=(const CustomArray& other) {
        if (this != &other) {
            CustomArray temp(other);
            swap(temp);
        }
        return *this;
    }

    // Destructor
    ~CustomArray() {
        delete[] data;
    }

    void pushBack(const T& value) {
        if (currentSize == currentCapacity) {
            resize(currentCapacity * 2);
        }

        data[currentSize] = value;
        currentSize++;
    }

    void removeAt(int index) {
        if (index < 0 || index >= currentSize) {
            throw std::out_of_range("Invalid index");
        }

        for (int i = index; i < currentSize - 1; i++) {
            data[i] = data[i + 1];
        }

        currentSize--;
    }

    T& get(int index) {
        if (index < 0 || index >= currentSize) {
            throw std::out_of_range("Invalid index");
        }

        return data[index];
    }

    const T& get(int index) const {
        if (index < 0 || index >= currentSize) {
            throw std::out_of_range("Invalid index");
        }

        return data[index];
    }

    int size() const {
        return currentSize;
    }

    int capacity() const {
        return currentCapacity;
    }

    bool isEmpty() const {
        return currentSize == 0;
    }

    void clear() {
        currentSize = 0;
    }
};

#endif
