#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "array.hpp"
#include "linked_list.hpp"
#include "stack.hpp"
#include "queue.hpp"
#include "hash_table.hpp"
#include "binary_tree.hpp"

using namespace lab3;

TEST(SerializationArray, TextRoundTrip) {
    Array a{1, 2, 3, 4, 5};
    std::stringstream ss;
    a.write_text(ss);

    Array b;
    b.read_text(ss);
    ASSERT_EQ(b.size(), a.size());
    for (std::size_t i = 0; i < a.size(); ++i) {
        EXPECT_EQ(a[i], b[i]);
    }
}

TEST(SerializationArray, BinaryRoundTrip) {
    Array a{10, 20, 30};
    std::stringstream ss(std::ios::in | std::ios::out | std::ios::binary);
    a.write_binary(ss);

    Array b;
    b.read_binary(ss);
    ASSERT_EQ(b.size(), a.size());
    for (std::size_t i = 0; i < a.size(); ++i) {
        EXPECT_EQ(a[i], b[i]);
    }
}

TEST(SerializationArray, Operators) {
    Array a{7, 8, 9};
    std::stringstream ss;
    ss << a;
    Array b;
    ss >> b;
    ASSERT_EQ(b.size(), 3u);
    EXPECT_EQ(b[0], 7);
    EXPECT_EQ(b[2], 9);
}

TEST(SerializationLinkedList, TextRoundTrip) {
    LinkedList l{1, 2, 3};
    std::stringstream ss;
    l.write_text(ss);

    LinkedList m;
    m.read_text(ss);
    ASSERT_EQ(m.size(), l.size());
    for (std::size_t i = 0; i < l.size(); ++i) {
        EXPECT_EQ(l.at(i), m.at(i));
    }
}

TEST(SerializationLinkedList, BinaryRoundTrip) {
    LinkedList l{4, 5, 6};
    std::stringstream ss(std::ios::in | std::ios::out | std::ios::binary);
    l.write_binary(ss);

    LinkedList m;
    m.read_binary(ss);
    ASSERT_EQ(m.size(), l.size());
    for (std::size_t i = 0; i < l.size(); ++i) {
        EXPECT_EQ(l.at(i), m.at(i));
    }
}

TEST(SerializationLinkedList, Operators) {
    LinkedList l{1, 2, 3};
    std::stringstream ss;
    ss << l;
    LinkedList m;
    ss >> m;
    EXPECT_EQ(m.size(), 3u);
    EXPECT_EQ(m.front(), 1);
    EXPECT_EQ(m.back(), 3);
}

TEST(SerializationStack, TextRoundTrip) {
    Stack s{1, 2, 3};
    std::stringstream ss;
    s.write_text(ss);

    Stack t;
    t.read_text(ss);
    ASSERT_EQ(t.size(), s.size());
    EXPECT_EQ(t.top(), s.top());
}

TEST(SerializationStack, BinaryRoundTrip) {
    Stack s{10, 20, 30};
    std::stringstream ss(std::ios::in | std::ios::out | std::ios::binary);
    s.write_binary(ss);

    Stack t;
    t.read_binary(ss);
    ASSERT_EQ(t.size(), s.size());
    EXPECT_EQ(t.top(), s.top());
}

TEST(SerializationStack, Operators) {
    Stack s{1, 2, 3};
    std::stringstream ss;
    ss << s;
    Stack t;
    ss >> t;
    EXPECT_EQ(t.size(), 3u);
    EXPECT_EQ(t.top(), 3);
}

TEST(SerializationQueue, TextRoundTrip) {
    Queue q{1, 2, 3};
    std::stringstream ss;
    q.write_text(ss);

    Queue r;
    r.read_text(ss);
    ASSERT_EQ(r.size(), q.size());
    EXPECT_EQ(r.front(), q.front());
    EXPECT_EQ(r.back(), q.back());
}

TEST(SerializationQueue, BinaryRoundTrip) {
    Queue q{4, 5, 6};
    std::stringstream ss(std::ios::in | std::ios::out | std::ios::binary);
    q.write_binary(ss);

    Queue r;
    r.read_binary(ss);
    ASSERT_EQ(r.size(), q.size());
    EXPECT_EQ(r.front(), q.front());
    EXPECT_EQ(r.back(), q.back());
}

TEST(SerializationQueue, Operators) {
    Queue q{1, 2, 3};
    std::stringstream ss;
    ss << q;
    Queue r;
    ss >> r;
    EXPECT_EQ(r.size(), 3u);
    EXPECT_EQ(r.front(), 1);
    EXPECT_EQ(r.back(), 3);
}

TEST(SerializationHashTable, TextRoundTrip) {
    HashTable ht;
    ht.insert(1, 100);
    ht.insert(2, 200);
    ht.insert(3, 300);

    std::stringstream ss;
    ht.write_text(ss);

    HashTable ht2;
    ht2.read_text(ss);
    ASSERT_EQ(ht2.size(), ht.size());
    int v = 0;
    EXPECT_TRUE(ht2.find(1, v));
    EXPECT_EQ(v, 100);
    EXPECT_TRUE(ht2.find(3, v));
    EXPECT_EQ(v, 300);
}

TEST(SerializationHashTable, BinaryRoundTrip) {
    HashTable ht;
    ht.insert(10, 1000);
    ht.insert(20, 2000);

    std::stringstream ss(std::ios::in | std::ios::out | std::ios::binary);
    ht.write_binary(ss);

    HashTable ht2;
    ht2.read_binary(ss);
    ASSERT_EQ(ht2.size(), ht.size());
    int v = 0;
    EXPECT_TRUE(ht2.find(10, v));
    EXPECT_EQ(v, 1000);
}

TEST(SerializationHashTable, Operators) {
    HashTable ht;
    ht.insert(1, 10);
    ht.insert(2, 20);
    std::stringstream ss;
    ss << ht;
    HashTable ht2;
    ss >> ht2;
    EXPECT_EQ(ht2.size(), 2u);
    int v = 0;
    EXPECT_TRUE(ht2.find(2, v));
    EXPECT_EQ(v, 20);
}

TEST(SerializationBinaryTree, TextRoundTrip) {
    BinaryTree t{5, 3, 8, 1, 4, 7, 9};
    std::stringstream ss;
    t.write_text(ss);

    BinaryTree t2;
    t2.read_text(ss);
    ASSERT_EQ(t2.size(), t.size());
    EXPECT_EQ(t2.inorder(), t.inorder());
}

TEST(SerializationBinaryTree, BinaryRoundTrip) {
    BinaryTree t{5, 3, 8};
    std::stringstream ss(std::ios::in | std::ios::out | std::ios::binary);
    t.write_binary(ss);

    BinaryTree t2;
    t2.read_binary(ss);
    ASSERT_EQ(t2.size(), t.size());
    EXPECT_EQ(t2.inorder(), t.inorder());
}

TEST(SerializationBinaryTree, Operators) {
    BinaryTree t{5, 3, 8};
    std::stringstream ss;
    ss << t;
    BinaryTree t2;
    ss >> t2;
    EXPECT_EQ(t2.size(), 3u);
    EXPECT_TRUE(t2.contains(5));
    EXPECT_TRUE(t2.contains(3));
    EXPECT_TRUE(t2.contains(8));
}
