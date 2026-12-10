#include <gtest/gtest.h>

#include <sstream>
#include <vector>

#include "binary_tree.hpp"

using lab3::BinaryTree;

TEST(BinaryTreeTest, DefaultConstructor) {
    BinaryTree t;
    EXPECT_TRUE(t.empty());
    EXPECT_EQ(t.size(), 0u);
    EXPECT_EQ(t.height(), 0);
}

TEST(BinaryTreeTest, InsertAndContains) {
    BinaryTree t;
    t.insert(5);
    t.insert(3);
    t.insert(8);
    EXPECT_EQ(t.size(), 3u);
    EXPECT_TRUE(t.contains(5));
    EXPECT_TRUE(t.contains(3));
    EXPECT_TRUE(t.contains(8));
    EXPECT_FALSE(t.contains(4));
}

TEST(BinaryTreeTest, DuplicateInsertIgnored) {
    BinaryTree t;
    t.insert(5);
    t.insert(5);
    EXPECT_EQ(t.size(), 1u);
}

TEST(BinaryTreeTest, InitializerList) {
    BinaryTree t{5, 3, 8, 1, 4};
    EXPECT_EQ(t.size(), 5u);
    EXPECT_TRUE(t.contains(1));
    EXPECT_TRUE(t.contains(8));
}

TEST(BinaryTreeTest, Height) {
    BinaryTree t;
    EXPECT_EQ(t.height(), 0);
    t.insert(5);
    EXPECT_EQ(t.height(), 1);
    t.insert(3);
    t.insert(8);
    EXPECT_EQ(t.height(), 2);
    t.insert(1);
    EXPECT_EQ(t.height(), 3);
}

TEST(BinaryTreeTest, InorderSorted) {
    BinaryTree t{5, 3, 8, 1, 4, 7, 9};
    std::vector<int> expected{1, 3, 4, 5, 7, 8, 9};
    EXPECT_EQ(t.inorder(), expected);
}

TEST(BinaryTreeTest, Preorder) {
    BinaryTree t{5, 3, 8};
    std::vector<int> expected{5, 3, 8};
    EXPECT_EQ(t.preorder(), expected);
}

TEST(BinaryTreeTest, Postorder) {
    BinaryTree t{5, 3, 8};
    std::vector<int> expected{3, 8, 5};
    EXPECT_EQ(t.postorder(), expected);
}

TEST(BinaryTreeTest, EraseLeaf) {
    BinaryTree t{5, 3, 8};
    EXPECT_TRUE(t.erase(3));
    EXPECT_EQ(t.size(), 2u);
    EXPECT_FALSE(t.contains(3));
}

TEST(BinaryTreeTest, EraseNodeWithOneChild) {
    BinaryTree t{5, 3, 1};
    EXPECT_TRUE(t.erase(3));
    EXPECT_EQ(t.size(), 2u);
    EXPECT_TRUE(t.contains(1));
}

TEST(BinaryTreeTest, EraseNodeWithTwoChildren) {
    BinaryTree t{5, 3, 8, 1, 4, 7, 9};
    EXPECT_TRUE(t.erase(5));
    EXPECT_EQ(t.size(), 6u);
    EXPECT_FALSE(t.contains(5));
    std::vector<int> expected{1, 3, 4, 7, 8, 9};
    EXPECT_EQ(t.inorder(), expected);
}

TEST(BinaryTreeTest, EraseMissing) {
    BinaryTree t{5, 3, 8};
    EXPECT_FALSE(t.erase(100));
    EXPECT_EQ(t.size(), 3u);
}

TEST(BinaryTreeTest, CopyConstructor) {
    BinaryTree a{5, 3, 8};
    BinaryTree b(a);
    EXPECT_EQ(b.size(), 3u);
    b.insert(1);
    EXPECT_EQ(a.size(), 3u);
}

TEST(BinaryTreeTest, MoveConstructor) {
    BinaryTree a{5, 3, 8};
    BinaryTree b(std::move(a));
    EXPECT_EQ(b.size(), 3u);
    EXPECT_TRUE(a.empty());
}

TEST(BinaryTreeTest, CopyAssignment) {
    BinaryTree a{5, 3, 8};
    BinaryTree b;
    b = a;
    EXPECT_EQ(b.size(), 3u);
}

TEST(BinaryTreeTest, MoveAssignment) {
    BinaryTree a{5, 3, 8};
    BinaryTree b;
    b = std::move(a);
    EXPECT_EQ(b.size(), 3u);
    EXPECT_TRUE(a.empty());
}

TEST(BinaryTreeTest, Clear) {
    BinaryTree t{5, 3, 8};
    t.clear();
    EXPECT_TRUE(t.empty());
    EXPECT_EQ(t.height(), 0);
}

TEST(BinaryTreeTest, SelfAssignment) {
    BinaryTree a{5, 3, 8};
    a = a;
    EXPECT_EQ(a.size(), 3u);
}

TEST(BinaryTreeTest, DegenerateTree) {
    BinaryTree t;
    for (int i = 1; i <= 10; ++i) {
        t.insert(i);
    }
    EXPECT_EQ(t.size(), 10u);
    EXPECT_EQ(t.height(), 10);
    std::vector<int> expected{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    EXPECT_EQ(t.inorder(), expected);
}

TEST(BinaryTreeTest, EraseRootOnly) {
    BinaryTree t;
    t.insert(5);
    EXPECT_TRUE(t.erase(5));
    EXPECT_TRUE(t.empty());
    EXPECT_EQ(t.height(), 0);
}

TEST(BinaryTreeTest, EraseAll) {
    BinaryTree t{5, 3, 8, 1, 4, 7, 9};
    for (int v : {5, 3, 8, 1, 4, 7, 9}) {
        EXPECT_TRUE(t.erase(v));
    }
    EXPECT_TRUE(t.empty());
}

TEST(BinaryTreeTest, SerializationEmpty) {
    BinaryTree t;
    std::stringstream ss;
    t.write_text(ss);
    BinaryTree t2{1, 2, 3};
    t2.read_text(ss);
    EXPECT_TRUE(t2.empty());
}

TEST(BinaryTreeTest, SerializationPreservesStructure) {
    BinaryTree t{5, 3, 8, 1, 4, 7, 9};
    std::stringstream ss;
    t.write_text(ss);

    BinaryTree t2;
    t2.read_text(ss);
    EXPECT_EQ(t2.size(), t.size());
    EXPECT_EQ(t2.inorder(), t.inorder());
    EXPECT_EQ(t2.preorder(), t.preorder());
    EXPECT_EQ(t2.postorder(), t.postorder());
}
