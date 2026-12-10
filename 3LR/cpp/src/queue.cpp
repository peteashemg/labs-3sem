#include "queue.hpp"

#include <stdexcept>

namespace lab3 {

Queue::Queue() : head_(nullptr), tail_(nullptr), size_(0) {}

Queue::Queue(std::initializer_list<int> lst)
    : head_(nullptr), tail_(nullptr), size_(0) {
    for (int v : lst) {
        push(v);
    }
}

Queue::Queue(const Queue& other)
    : head_(nullptr), tail_(nullptr), size_(0) {
    for (Node* cur = other.head_; cur != nullptr; cur = cur->next) {
        push(cur->value);
    }
}

Queue::Queue(Queue&& other) noexcept
    : head_(other.head_), tail_(other.tail_), size_(other.size_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
}

Queue& Queue::operator=(const Queue& other) {
    if (this != &other) {
        Queue tmp(other);
        std::swap(head_, tmp.head_);
        std::swap(tail_, tmp.tail_);
        std::swap(size_, tmp.size_);
    }
    return *this;
}

Queue& Queue::operator=(Queue&& other) noexcept {
    if (this != &other) {
        clear();
        head_ = other.head_;
        tail_ = other.tail_;
        size_ = other.size_;
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

Queue::~Queue() {
    clear();
}

void Queue::push(int value) {
    Node* node = new Node(value);
    if (tail_ == nullptr) {
        head_ = tail_ = node;
    } else {
        tail_->next = node;
        tail_ = node;
    }
    ++size_;
}

void Queue::pop() {
    if (head_ == nullptr) {
        throw std::out_of_range("Queue::pop: empty");
    }
    Node* node = head_;
    head_ = head_->next;
    if (head_ == nullptr) {
        tail_ = nullptr;
    }
    delete node;
    --size_;
}

int Queue::front() const {
    if (head_ == nullptr) {
        throw std::out_of_range("Queue::front: empty");
    }
    return head_->value;
}

int Queue::back() const {
    if (tail_ == nullptr) {
        throw std::out_of_range("Queue::back: empty");
    }
    return tail_->value;
}

void Queue::write_text(std::ostream& os) const {
    os << size_ << '\n';
    for (Node* cur = head_; cur != nullptr; cur = cur->next) {
        os << cur->value << (cur->next ? ' ' : '\n');
    }
}

void Queue::read_text(std::istream& is) {
    std::size_t n = 0;
    if (!(is >> n)) {
        return;
    }
    clear();
    for (std::size_t i = 0; i < n; ++i) {
        int v = 0;
        is >> v;
        push(v);
    }
}

void Queue::write_binary(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&size_), sizeof(size_));
    for (Node* cur = head_; cur != nullptr; cur = cur->next) {
        os.write(reinterpret_cast<const char*>(&cur->value), sizeof(int));
    }
}

void Queue::read_binary(std::istream& is) {
    std::size_t n = 0;
    if (!is.read(reinterpret_cast<char*>(&n), sizeof(n))) {
        return;
    }
    clear();
    for (std::size_t i = 0; i < n; ++i) {
        int v = 0;
        is.read(reinterpret_cast<char*>(&v), sizeof(v));
        push(v);
    }
}

void Queue::clear() {
    Node* cur = head_;
    while (cur != nullptr) {
        Node* next = cur->next;
        delete cur;
        cur = next;
    }
    head_ = tail_ = nullptr;
    size_ = 0;
}

std::ostream& operator<<(std::ostream& os, const Queue& q) {
    q.write_text(os);
    return os;
}

std::istream& operator>>(std::istream& is, Queue& q) {
    q.read_text(is);
    return is;
}

} // namespace lab3
