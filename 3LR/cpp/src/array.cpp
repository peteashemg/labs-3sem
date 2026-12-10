#include "array.hpp"

#include <algorithm>
#include <stdexcept>

namespace lab3 {

Array::Array() : data_(nullptr), size_(0), capacity_(0) {}

Array::Array(std::size_t size)
    : data_(size ? new int[size]() : nullptr), size_(size), capacity_(size) {}

Array::Array(std::size_t size, int initial_value)
    : data_(size ? new int[size] : nullptr), size_(size), capacity_(size) {
    std::fill(data_, data_ + size_, initial_value);
}

Array::Array(std::initializer_list<int> lst)
    : data_(lst.size() ? new int[lst.size()] : nullptr),
      size_(lst.size()),
      capacity_(lst.size()) {
    std::copy(lst.begin(), lst.end(), data_);
}

Array::Array(const Array& other)
    : data_(other.size_ ? new int[other.size_] : nullptr),
      size_(other.size_),
      capacity_(other.size_) {
    std::copy(other.data_, other.data_ + other.size_, data_);
}

Array::Array(Array&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

Array& Array::operator=(const Array& other) {
    if (this != &other) {
        Array tmp(other);
        std::swap(data_, tmp.data_);
        std::swap(size_, tmp.size_);
        std::swap(capacity_, tmp.capacity_);
    }
    return *this;
}

Array& Array::operator=(Array&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

Array::~Array() {
    delete[] data_;
}

void Array::reallocate(std::size_t new_capacity) {
    int* new_data = new_capacity ? new int[new_capacity] : nullptr;
    std::copy(data_, data_ + size_, new_data);
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

void Array::reserve(std::size_t new_capacity) {
    if (new_capacity > capacity_) {
        reallocate(new_capacity);
    }
}

void Array::push_back(int value) {
    if (size_ == capacity_) {
        reallocate(capacity_ ? capacity_ * 2 : 1);
    }
    data_[size_++] = value;
}

void Array::pop_back() {
    if (size_ == 0) {
        throw std::out_of_range("Array::pop_back: empty");
    }
    --size_;
}

int& Array::operator[](std::size_t index) {
    return data_[index];
}

const int& Array::operator[](std::size_t index) const {
    return data_[index];
}

int& Array::at(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Array::at: index out of range");
    }
    return data_[index];
}

const int& Array::at(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Array::at: index out of range");
    }
    return data_[index];
}

void Array::clear() {
    size_ = 0;
}

void Array::insert(std::size_t index, int value) {
    if (index > size_) {
        throw std::out_of_range("Array::insert: index out of range");
    }
    if (size_ == capacity_) {
        reallocate(capacity_ ? capacity_ * 2 : 1);
    }
    for (std::size_t i = size_; i > index; --i) {
        data_[i] = data_[i - 1];
    }
    data_[index] = value;
    ++size_;
}

void Array::erase(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Array::erase: index out of range");
    }
    for (std::size_t i = index; i + 1 < size_; ++i) {
        data_[i] = data_[i + 1];
    }
    --size_;
}

void Array::write_text(std::ostream& os) const {
    os << size_ << '\n';
    for (std::size_t i = 0; i < size_; ++i) {
        os << data_[i] << (i + 1 < size_ ? ' ' : '\n');
    }
}

void Array::read_text(std::istream& is) {
    std::size_t n = 0;
    if (!(is >> n)) {
        return;
    }
    clear();
    reserve(n);
    for (std::size_t i = 0; i < n; ++i) {
        int v = 0;
        is >> v;
        push_back(v);
    }
}

void Array::write_binary(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&size_), sizeof(size_));
    if (size_ > 0) {
        os.write(reinterpret_cast<const char*>(data_),
                 static_cast<std::streamsize>(size_ * sizeof(int)));
    }
}

void Array::read_binary(std::istream& is) {
    std::size_t n = 0;
    if (!is.read(reinterpret_cast<char*>(&n), sizeof(n))) {
        return;
    }
    clear();
    reserve(n);
    for (std::size_t i = 0; i < n; ++i) {
        int v = 0;
        is.read(reinterpret_cast<char*>(&v), sizeof(v));
        push_back(v);
    }
}

std::ostream& operator<<(std::ostream& os, const Array& a) {
    a.write_text(os);
    return os;
}

std::istream& operator>>(std::istream& is, Array& a) {
    a.read_text(is);
    return is;
}

} // namespace lab3
