#pragma once

#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <istream>

namespace lab3 {

class Queue {
public:
    Queue();
    Queue(std::initializer_list<int> lst);
    Queue(const Queue& other);
    Queue(Queue&& other) noexcept;
    Queue& operator=(const Queue& other);
    Queue& operator=(Queue&& other) noexcept;
    ~Queue();

    void push(int value);
    void pop();
    int front() const;
    int back() const;
    void clear();

    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }

    void write_text(std::ostream& os) const;
    void read_text(std::istream& is);
    void write_binary(std::ostream& os) const;
    void read_binary(std::istream& is);

    friend std::ostream& operator<<(std::ostream& os, const Queue& q);
    friend std::istream& operator>>(std::istream& is, Queue& q);

private:
    struct Node {
        int value;
        Node* next;
        explicit Node(int v, Node* n = nullptr) : value(v), next(n) {}
    };

    Node* head_;
    Node* tail_;
    std::size_t size_;
};

} // namespace lab3
