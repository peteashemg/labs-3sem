#pragma once

#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <istream>

namespace lab3 {

class Stack {
public:
    Stack();
    Stack(std::initializer_list<int> lst);
    Stack(const Stack& other);
    Stack(Stack&& other) noexcept;
    Stack& operator=(const Stack& other);
    Stack& operator=(Stack&& other) noexcept;
    ~Stack();

    void push(int value);
    void pop();
    int top() const;
    void clear();

    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }

    void write_text(std::ostream& os) const;
    void read_text(std::istream& is);
    void write_binary(std::ostream& os) const;
    void read_binary(std::istream& is);

    friend std::ostream& operator<<(std::ostream& os, const Stack& s);
    friend std::istream& operator>>(std::istream& is, Stack& s);

private:
    struct Node {
        int value;
        Node* next;
        explicit Node(int v, Node* n = nullptr) : value(v), next(n) {}
    };

    Node* top_;
    std::size_t size_;
};

} // namespace lab3
