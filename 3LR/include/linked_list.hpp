#pragma once

#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <istream>

namespace lab3 {

class LinkedList {
public:
    LinkedList();
    LinkedList(std::initializer_list<int> lst);
    LinkedList(const LinkedList& other);
    LinkedList(LinkedList&& other) noexcept;
    LinkedList& operator=(const LinkedList& other);
    LinkedList& operator=(LinkedList&& other) noexcept;
    ~LinkedList();

    void push_back(int value);
    void push_front(int value);
    void pop_back();
    void pop_front();
    void insert(std::size_t index, int value);
    void erase(std::size_t index);
    void clear();

    int& at(std::size_t index);
    const int& at(std::size_t index) const;
    int front() const;
    int back() const;

    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }

    void write_text(std::ostream& os) const;
    void read_text(std::istream& is);
    void write_binary(std::ostream& os) const;
    void read_binary(std::istream& is);

    friend std::ostream& operator<<(std::ostream& os, const LinkedList& l);
    friend std::istream& operator>>(std::istream& is, LinkedList& l);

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
