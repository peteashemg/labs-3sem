#include "doubly_linked_list.hpp"

#include <stdexcept>
#include <utility>

namespace lab3 {

DoublyLinkedList::DoublyLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

DoublyLinkedList::DoublyLinkedList(std::initializer_list<int> lst)
    : head_(nullptr), tail_(nullptr), size_(0) {
    for (int v : lst) push_back(v);
}

DoublyLinkedList::DoublyLinkedList(const DoublyLinkedList& other)
    : head_(nullptr), tail_(nullptr), size_(0) {
    for (Node* p = other.head_; p != nullptr; p = p->next) push_back(p->value);
}

DoublyLinkedList::DoublyLinkedList(DoublyLinkedList&& other) noexcept
    : head_(other.head_), tail_(other.tail_), size_(other.size_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
}

DoublyLinkedList& DoublyLinkedList::operator=(const DoublyLinkedList& other) {
    if (this != &other) {
        DoublyLinkedList tmp(other);
        std::swap(head_, tmp.head_);
        std::swap(tail_, tmp.tail_);
        std::swap(size_, tmp.size_);
    }
    return *this;
}

DoublyLinkedList& DoublyLinkedList::operator=(DoublyLinkedList&& other) noexcept {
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

DoublyLinkedList::~DoublyLinkedList() { clear(); }

void DoublyLinkedList::push_back(int value) {
    Node* n = new Node(value, tail_, nullptr);
    if (tail_ != nullptr) {
        tail_->next = n;
    } else {
        head_ = n;
    }
    tail_ = n;
    ++size_;
}

void DoublyLinkedList::push_front(int value) {
    Node* n = new Node(value, nullptr, head_);
    if (head_ != nullptr) {
        head_->prev = n;
    } else {
        tail_ = n;
    }
    head_ = n;
    ++size_;
}

void DoublyLinkedList::pop_back() {
    if (tail_ == nullptr) throw std::out_of_range("DoublyLinkedList::pop_back: empty");
    Node* n = tail_;
    tail_ = n->prev;
    if (tail_ != nullptr) {
        tail_->next = nullptr;
    } else {
        head_ = nullptr;
    }
    delete n;
    --size_;
}

void DoublyLinkedList::pop_front() {
    if (head_ == nullptr) throw std::out_of_range("DoublyLinkedList::pop_front: empty");
    Node* n = head_;
    head_ = n->next;
    if (head_ != nullptr) {
        head_->prev = nullptr;
    } else {
        tail_ = nullptr;
    }
    delete n;
    --size_;
}

DoublyLinkedList::Node* DoublyLinkedList::nodeAt(std::size_t index) const {
    if (index < size_ / 2) {
        Node* p = head_;
        for (std::size_t i = 0; i < index; ++i) p = p->next;
        return p;
    }
    Node* p = tail_;
    for (std::size_t i = size_ - 1; i > index; --i) p = p->prev;
    return p;
}

int& DoublyLinkedList::at(std::size_t index) {
    if (index >= size_) throw std::out_of_range("DoublyLinkedList::at: index out of range");
    return nodeAt(index)->value;
}

const int& DoublyLinkedList::at(std::size_t index) const {
    if (index >= size_) throw std::out_of_range("DoublyLinkedList::at: index out of range");
    return nodeAt(index)->value;
}

int DoublyLinkedList::front() const {
    if (head_ == nullptr) throw std::out_of_range("DoublyLinkedList::front: empty");
    return head_->value;
}

int DoublyLinkedList::back() const {
    if (tail_ == nullptr) throw std::out_of_range("DoublyLinkedList::back: empty");
    return tail_->value;
}

void DoublyLinkedList::insert(std::size_t index, int value) {
    if (index > size_) throw std::out_of_range("DoublyLinkedList::insert: index out of range");
    if (index == size_) {
        push_back(value);
        return;
    }
    if (index == 0) {
        push_front(value);
        return;
    }
    Node* next = nodeAt(index);
    Node* prev = next->prev;
    Node* n = new Node(value, prev, next);
    prev->next = n;
    next->prev = n;
    ++size_;
}

void DoublyLinkedList::erase(std::size_t index) {
    if (index >= size_) throw std::out_of_range("DoublyLinkedList::erase: index out of range");
    Node* n = nodeAt(index);
    if (n->prev != nullptr) {
        n->prev->next = n->next;
    } else {
        head_ = n->next;
    }
    if (n->next != nullptr) {
        n->next->prev = n->prev;
    } else {
        tail_ = n->prev;
    }
    delete n;
    --size_;
}

void DoublyLinkedList::clear() {
    while (head_ != nullptr) {
        Node* n = head_->next;
        delete head_;
        head_ = n;
    }
    tail_ = nullptr;
    size_ = 0;
}

std::vector<int> DoublyLinkedList::reversed() const {
    std::vector<int> out;
    out.reserve(size_);
    for (Node* p = tail_; p != nullptr; p = p->prev) out.push_back(p->value);
    return out;
}

}  // namespace lab3
