#include "binary_tree.hpp"

#include <stdexcept>
#include <vector>

namespace lab3 {

BinaryTree::BinaryTree() : root_(nullptr), size_(0) {}

BinaryTree::BinaryTree(std::initializer_list<int> lst)
    : root_(nullptr), size_(0) {
    for (int v : lst) {
        insert(v);
    }
}

BinaryTree::BinaryTree(const BinaryTree& other)
    : root_(copy_tree(other.root_)), size_(other.size_) {}

BinaryTree::BinaryTree(BinaryTree&& other) noexcept
    : root_(other.root_), size_(other.size_) {
    other.root_ = nullptr;
    other.size_ = 0;
}

BinaryTree& BinaryTree::operator=(const BinaryTree& other) {
    if (this != &other) {
        BinaryTree tmp(other);
        std::swap(root_, tmp.root_);
        std::swap(size_, tmp.size_);
    }
    return *this;
}

BinaryTree& BinaryTree::operator=(BinaryTree&& other) noexcept {
    if (this != &other) {
        clear();
        root_ = other.root_;
        size_ = other.size_;
        other.root_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

BinaryTree::~BinaryTree() {
    clear();
}

BinaryTree::Node* BinaryTree::copy_tree(const Node* node) {
    if (node == nullptr) {
        return nullptr;
    }
    Node* copy = new Node(node->value);
    copy->left = copy_tree(node->left);
    copy->right = copy_tree(node->right);
    return copy;
}

void BinaryTree::destroy_tree(Node* node) {
    if (node == nullptr) {
        return;
    }
    destroy_tree(node->left);
    destroy_tree(node->right);
    delete node;
}

int BinaryTree::height_of(const Node* node) {
    if (node == nullptr) {
        return 0;
    }
    int l = height_of(node->left);
    int r = height_of(node->right);
    return 1 + (l > r ? l : r);
}

void BinaryTree::inorder_of(const Node* node, std::vector<int>& out) {
    if (node == nullptr) {
        return;
    }
    inorder_of(node->left, out);
    out.push_back(node->value);
    inorder_of(node->right, out);
}

void BinaryTree::preorder_of(const Node* node, std::vector<int>& out) {
    if (node == nullptr) {
        return;
    }
    out.push_back(node->value);
    preorder_of(node->left, out);
    preorder_of(node->right, out);
}

void BinaryTree::postorder_of(const Node* node, std::vector<int>& out) {
    if (node == nullptr) {
        return;
    }
    postorder_of(node->left, out);
    postorder_of(node->right, out);
    out.push_back(node->value);
}

void BinaryTree::insert(int value) {
    Node** cur = &root_;
    while (*cur != nullptr) {
        if (value < (*cur)->value) {
            cur = &(*cur)->left;
        } else if (value > (*cur)->value) {
            cur = &(*cur)->right;
        } else {
            return;
        }
    }
    *cur = new Node(value);
    ++size_;
}

bool BinaryTree::erase(int value) {
    Node** cur = &root_;
    while (*cur != nullptr) {
        if (value < (*cur)->value) {
            cur = &(*cur)->left;
        } else if (value > (*cur)->value) {
            cur = &(*cur)->right;
        } else {
            Node* target = *cur;
            if (target->left == nullptr) {
                *cur = target->right;
            } else if (target->right == nullptr) {
                *cur = target->left;
            } else {
                Node** succ = &target->right;
                while ((*succ)->left != nullptr) {
                    succ = &(*succ)->left;
                }
                Node* s = *succ;
                target->value = s->value;
                *succ = s->right;
                delete s;
                --size_;
                return true;
            }
            delete target;
            --size_;
            return true;
        }
    }
    return false;
}

bool BinaryTree::contains(int value) const {
    const Node* cur = root_;
    while (cur != nullptr) {
        if (value == cur->value) {
            return true;
        }
        cur = (value < cur->value) ? cur->left : cur->right;
    }
    return false;
}

int BinaryTree::height() const {
    return height_of(root_);
}

std::vector<int> BinaryTree::inorder() const {
    std::vector<int> out;
    inorder_of(root_, out);
    return out;
}

std::vector<int> BinaryTree::preorder() const {
    std::vector<int> out;
    preorder_of(root_, out);
    return out;
}

std::vector<int> BinaryTree::postorder() const {
    std::vector<int> out;
    postorder_of(root_, out);
    return out;
}

void BinaryTree::clear() {
    destroy_tree(root_);
    root_ = nullptr;
    size_ = 0;
}

void BinaryTree::write_text(std::ostream& os) const {
    std::vector<int> v = preorder();
    os << v.size() << '\n';
    for (std::size_t i = 0; i < v.size(); ++i) {
        os << v[i] << (i + 1 < v.size() ? ' ' : '\n');
    }
}

void BinaryTree::read_text(std::istream& is) {
    std::size_t n = 0;
    if (!(is >> n)) {
        return;
    }
    clear();
    for (std::size_t i = 0; i < n; ++i) {
        int v = 0;
        is >> v;
        insert(v);
    }
}

void BinaryTree::write_binary(std::ostream& os) const {
    std::vector<int> v = preorder();
    std::size_t n = v.size();
    os.write(reinterpret_cast<const char*>(&n), sizeof(n));
    for (int x : v) {
        os.write(reinterpret_cast<const char*>(&x), sizeof(int));
    }
}

void BinaryTree::read_binary(std::istream& is) {
    std::size_t n = 0;
    if (!is.read(reinterpret_cast<char*>(&n), sizeof(n))) {
        return;
    }
    clear();
    for (std::size_t i = 0; i < n; ++i) {
        int v = 0;
        is.read(reinterpret_cast<char*>(&v), sizeof(v));
        insert(v);
    }
}

std::ostream& operator<<(std::ostream& os, const BinaryTree& t) {
    t.write_text(os);
    return os;
}

std::istream& operator>>(std::istream& is, BinaryTree& t) {
    t.read_text(is);
    return is;
}

} // namespace lab3
