#pragma once

#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <istream>
#include <vector>

namespace lab3 {

class BinaryTree {
public:
    BinaryTree();
    BinaryTree(std::initializer_list<int> lst);
    BinaryTree(const BinaryTree& other);
    BinaryTree(BinaryTree&& other) noexcept;
    BinaryTree& operator=(const BinaryTree& other);
    BinaryTree& operator=(BinaryTree&& other) noexcept;
    ~BinaryTree();

    void insert(int value);
    bool contains(int value) const;
    bool erase(int value);
    void clear();

    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
    int height() const;

    std::vector<int> inorder() const;
    std::vector<int> preorder() const;
    std::vector<int> postorder() const;

    void write_text(std::ostream& os) const;
    void read_text(std::istream& is);
    void write_binary(std::ostream& os) const;
    void read_binary(std::istream& is);

    friend std::ostream& operator<<(std::ostream& os, const BinaryTree& t);
    friend std::istream& operator>>(std::istream& is, BinaryTree& t);

private:
    struct Node {
        int value;
        Node* left;
        Node* right;
        explicit Node(int v) : value(v), left(nullptr), right(nullptr) {}
    };

    static Node* copy_tree(const Node* src);
    static void destroy_tree(Node* node);
    static int height_of(const Node* node);
    static void inorder_of(const Node* node, std::vector<int>& out);
    static void preorder_of(const Node* node, std::vector<int>& out);
    static void postorder_of(const Node* node, std::vector<int>& out);

    Node* root_;
    std::size_t size_;
};

} // namespace lab3
