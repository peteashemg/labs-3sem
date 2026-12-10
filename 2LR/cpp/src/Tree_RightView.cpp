#include "Tree_RightView.h"

#include <queue>

using namespace std;

static void destroyTree(TNode* node)
{
    if (node == nullptr)
        return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

BST::~BST()
{
    destroyTree(root);
    root = nullptr;
}

void BST::insert(int key)
{
    TNode** cur = &root;
    while (*cur != nullptr)
    {
        if (key < (*cur)->key)
            cur = &(*cur)->left;
        else if (key > (*cur)->key)
            cur = &(*cur)->right;
        else
            return; // дубликат не вставляем
    }
    TNode* node = new TNode;
    node->key = key;
    *cur = node;
}

vector<int> BST::rightView() const
{
    vector<int> result;
    if (root == nullptr)
        return result;

    queue<TNode*> q;
    q.push(root);

    while (!q.empty())
    {
        size_t level_size = q.size();
        for (size_t i = 0; i < level_size; ++i)
        {
            TNode* node = q.front();
            q.pop();
            // последний узел уровня — самый правый
            if (i == level_size - 1)
                result.push_back(node->key);
            if (node->left != nullptr)
                q.push(node->left);
            if (node->right != nullptr)
                q.push(node->right);
        }
    }
    return result;
}
