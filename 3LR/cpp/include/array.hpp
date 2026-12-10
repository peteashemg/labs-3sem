#pragma once

#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <istream>

namespace lab3 {

class Array {
public:
    Array();
    explicit Array(std::size_t size);
    Array(std::size_t size, int initial_value);
    Array(std::initializer_list<int> lst);
    Array(const Array& other);
    Array(Array&& other) noexcept;
    Array& operator=(const Array& other);
    Array& operator=(Array&& other) noexcept;
    ~Array();

    void push_back(int value);
    void pop_back();
    void insert(std::size_t index, int value);
    void erase(std::size_t index);
    void clear();

    int& operator[](std::size_t index);
    const int& operator[](std::size_t index) const;
    int& at(std::size_t index);
    const int& at(std::size_t index) const;

    std::size_t size() const noexcept { return size_; }
    std::size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }

    void write_text(std::ostream& os) const;
    void read_text(std::istream& is);
    void write_binary(std::ostream& os) const;
    void read_binary(std::istream& is);

    friend std::ostream& operator<<(std::ostream& os, const Array& a);
    friend std::istream& operator>>(std::istream& is, Array& a);

private:
    void reserve(std::size_t new_capacity);
    void reallocate(std::size_t new_capacity);

    int* data_;
    std::size_t size_;
    std::size_t capacity_;
};

} // namespace lab3
