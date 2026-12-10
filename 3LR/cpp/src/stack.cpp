#include "stack.hpp"

#include <stdexcept>
#include <vector>

namespace lab3 {

Stack::Stack() : top_(nullptr), size_(0) {}

Stack::Stack(std::initializer_list<int> lst) : top_(nullptr), size_(0) {
    for (int v : lst) {
        push(v);
    }
}

Stack::Stack(const Stack& other) : top_(nullptr), size_(0) {
    Stack tmp;
    for (Node* cur = other.top_; cur != nullptr; cur = cur->next) {
        tmp.push(cur->value);
    }
    while (!tmp.empty()) {
        push(tmp.top());
        tmp.pop();
    }
}

Stack::Stack(Stack&& other) noexcept : top_(other.top_), size_(other.size_) {
    other.top_ = nullptr;
    other.size_ = 0;
}

Stack& Stack::operator=(const Stack& other) {
    if (this != &other) {
        Stack tmp(other);
        std::swap(top_, tmp.top_);
        std::swap(size_, tmp.size_);
    }
    return *this;
}

Stack& Stack::operator=(Stack&& other) noexcept {
    if (this != &other) {
        clear();
        top_ = other.top_;
        size_ = other.size_;
        other.top_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

Stack::~Stack() {
    clear();
}

void Stack::push(int value) {
    Node* node = new Node(value);
    node->next = top_;
    top_ = node;
    ++size_;
}

void Stack::pop() {
    if (top_ == nullptr) {
        throw std::out_of_range("Stack::pop: empty");
    }
    Node* node = top_;
    top_ = top_->next;
    delete node;
    --size_;
}

int Stack::top() const {
    if (top_ == nullptr) {
        throw std::out_of_range("Stack::top: empty");
    }
    return top_->value;
}

void Stack::write_text(std::ostream& os) const {
    os << size_ << '\n';
    for (Node* cur = top_; cur != nullptr; cur = cur->next) {
        os << cur->value << (cur->next ? ' ' : '\n');
    }
}

void Stack::read_text(std::istream& is) {
    std::size_t n = 0;
    if (!(is >> n)) {
        return;
    }
    clear();
    std::vector<int> buf(n);
    for (std::size_t i = 0; i < n; ++i) {
        is >> buf[i];
    }
    for (std::size_t i = n; i > 0; --i) {
        push(buf[i - 1]);
    }
}

void Stack::write_binary(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&size_), sizeof(size_));
    for (Node* cur = top_; cur != nullptr; cur = cur->next) {
        os.write(reinterpret_cast<const char*>(&cur->value), sizeof(int));
    }
}

void Stack::read_binary(std::istream& is) {
    std::size_t n = 0;
    if (!is.read(reinterpret_cast<char*>(&n), sizeof(n))) {
        return;
    }
    clear();
    std::vector<int> buf(n);
    for (std::size_t i = 0; i < n; ++i) {
        is.read(reinterpret_cast<char*>(&buf[i]), sizeof(int));
    }
    for (std::size_t i = n; i > 0; --i) {
        push(buf[i - 1]);
    }
}

void Stack::clear() {
    Node* cur = top_;
    while (cur != nullptr) {
        Node* next = cur->next;
        delete cur;
        cur = next;
    }
    top_ = nullptr;
    size_ = 0;
}

std::ostream& operator<<(std::ostream& os, const Stack& s) {
    s.write_text(os);
    return os;
}

std::istream& operator>>(std::istream& is, Stack& s) {
    s.read_text(is);
    return is;
}

} // namespace lab3
