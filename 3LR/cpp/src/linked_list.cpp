#include "linked_list.hpp"

#include <stdexcept>

namespace lab3 {

LinkedList::LinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

LinkedList::LinkedList(std::initializer_list<int> lst)
    : head_(nullptr), tail_(nullptr), size_(0) {
    for (int v : lst) {
        push_back(v);
    }
}

LinkedList::LinkedList(const LinkedList& other)
    : head_(nullptr), tail_(nullptr), size_(0) {
    for (Node* cur = other.head_; cur != nullptr; cur = cur->next) {
        push_back(cur->value);
    }
}

LinkedList::LinkedList(LinkedList&& other) noexcept
    : head_(other.head_), tail_(other.tail_), size_(other.size_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
}

LinkedList& LinkedList::operator=(const LinkedList& other) {
    if (this != &other) {
        LinkedList tmp(other);
        std::swap(head_, tmp.head_);
        std::swap(tail_, tmp.tail_);
        std::swap(size_, tmp.size_);
    }
    return *this;
}

LinkedList& LinkedList::operator=(LinkedList&& other) noexcept {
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

LinkedList::~LinkedList() {
    clear();
}

void LinkedList::push_back(int value) {
    Node* node = new Node(value);
    if (tail_ == nullptr) {
        head_ = tail_ = node;
    } else {
        tail_->next = node;
        tail_ = node;
    }
    ++size_;
}

void LinkedList::push_front(int value) {
    Node* node = new Node(value);
    node->next = head_;
    head_ = node;
    if (tail_ == nullptr) {
        tail_ = node;
    }
    ++size_;
}

void LinkedList::pop_back() {
    if (head_ == nullptr) {
        throw std::out_of_range("LinkedList::pop_back: empty");
    }
    if (head_ == tail_) {
        delete head_;
        head_ = tail_ = nullptr;
    } else {
        Node* cur = head_;
        while (cur->next != tail_) {
            cur = cur->next;
        }
        delete tail_;
        tail_ = cur;
        tail_->next = nullptr;
    }
    --size_;
}

void LinkedList::pop_front() {
    if (head_ == nullptr) {
        throw std::out_of_range("LinkedList::pop_front: empty");
    }
    Node* node = head_;
    head_ = head_->next;
    if (head_ == nullptr) {
        tail_ = nullptr;
    }
    delete node;
    --size_;
}

int LinkedList::front() const {
    if (head_ == nullptr) {
        throw std::out_of_range("LinkedList::front: empty");
    }
    return head_->value;
}

int LinkedList::back() const {
    if (tail_ == nullptr) {
        throw std::out_of_range("LinkedList::back: empty");
    }
    return tail_->value;
}

int& LinkedList::at(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("LinkedList::at: index out of range");
    }
    Node* cur = head_;
    for (std::size_t i = 0; i < index; ++i) {
        cur = cur->next;
    }
    return cur->value;
}

const int& LinkedList::at(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("LinkedList::at: index out of range");
    }
    Node* cur = head_;
    for (std::size_t i = 0; i < index; ++i) {
        cur = cur->next;
    }
    return cur->value;
}

void LinkedList::insert(std::size_t index, int value) {
    if (index > size_) {
        throw std::out_of_range("LinkedList::insert: index out of range");
    }
    if (index == 0) {
        push_front(value);
        return;
    }
    if (index == size_) {
        push_back(value);
        return;
    }
    Node* prev = head_;
    for (std::size_t i = 0; i + 1 < index; ++i) {
        prev = prev->next;
    }
    Node* node = new Node(value, prev->next);
    prev->next = node;
    ++size_;
}

void LinkedList::erase(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("LinkedList::erase: index out of range");
    }
    if (index == 0) {
        pop_front();
        return;
    }
    Node* prev = head_;
    for (std::size_t i = 0; i + 1 < index; ++i) {
        prev = prev->next;
    }
    Node* node = prev->next;
    prev->next = node->next;
    if (node == tail_) {
        tail_ = prev;
    }
    delete node;
    --size_;
}

void LinkedList::write_text(std::ostream& os) const {
    os << size_ << '\n';
    for (Node* cur = head_; cur != nullptr; cur = cur->next) {
        os << cur->value << (cur->next ? ' ' : '\n');
    }
}

void LinkedList::read_text(std::istream& is) {
    std::size_t n = 0;
    if (!(is >> n)) {
        return;
    }
    clear();
    for (std::size_t i = 0; i < n; ++i) {
        int v = 0;
        is >> v;
        push_back(v);
    }
}

void LinkedList::write_binary(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&size_), sizeof(size_));
    for (Node* cur = head_; cur != nullptr; cur = cur->next) {
        os.write(reinterpret_cast<const char*>(&cur->value), sizeof(int));
    }
}

void LinkedList::read_binary(std::istream& is) {
    std::size_t n = 0;
    if (!is.read(reinterpret_cast<char*>(&n), sizeof(n))) {
        return;
    }
    clear();
    for (std::size_t i = 0; i < n; ++i) {
        int v = 0;
        is.read(reinterpret_cast<char*>(&v), sizeof(v));
        push_back(v);
    }
}

void LinkedList::clear() {
    Node* cur = head_;
    while (cur != nullptr) {
        Node* next = cur->next;
        delete cur;
        cur = next;
    }
    head_ = tail_ = nullptr;
    size_ = 0;
}

std::ostream& operator<<(std::ostream& os, const LinkedList& l) {
    l.write_text(os);
    return os;
}

std::istream& operator>>(std::istream& is, LinkedList& l) {
    l.read_text(is);
    return is;
}

} // namespace lab3
