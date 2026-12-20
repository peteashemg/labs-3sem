#pragma once

#include <cstddef>
#include <initializer_list>
#include <vector>

namespace lab3 {

// Двусвязный список int: указатели на голову и хвост, у каждого узла есть prev и next.
// Набор операций совпадает с LinkedList и с Go-реализацией DoublyLinkedList.
class DoublyLinkedList {
public:
    DoublyLinkedList();
    DoublyLinkedList(std::initializer_list<int> lst);
    DoublyLinkedList(const DoublyLinkedList& other);
    DoublyLinkedList(DoublyLinkedList&& other) noexcept;
    DoublyLinkedList& operator=(const DoublyLinkedList& other);
    DoublyLinkedList& operator=(DoublyLinkedList&& other) noexcept;
    ~DoublyLinkedList();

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

    // Элементы от хвоста к голове.
    std::vector<int> reversed() const;

private:
    struct Node {
        int value;
        Node* prev;
        Node* next;
        Node(int v, Node* p, Node* n) : value(v), prev(p), next(n) {}
    };

    // Узел с индексом index; обход идёт с ближайшего конца. Вызывать только при index < size_.
    Node* nodeAt(std::size_t index) const;

    Node* head_;
    Node* tail_;
    std::size_t size_;
};

}  // namespace lab3
