#ifndef TREE_RIGHTVIEW_H
#define TREE_RIGHTVIEW_H

#include <vector>

// узел бинарного дерева поиска
struct TNode {
    int key;
    TNode* left = nullptr;
    TNode* right = nullptr;
};

// бинарное дерево поиска
class BST {
public:
    TNode* root = nullptr;

    BST() = default;
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;
    BST(BST&&) = delete;
    BST& operator=(BST&&) = delete;
    ~BST();

    void insert(int key);
    // значения узлов на "правом крае" дерева (обход в ширину)
    std::vector<int> rightView() const;
};

#endif
