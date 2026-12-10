#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

#include "hash_table.hpp"

using lab3::HashTable;

TEST(HashTableTest, DefaultConstructor) {
    HashTable ht;
    EXPECT_TRUE(ht.empty());
    EXPECT_EQ(ht.size(), 0u);
    EXPECT_GE(ht.capacity(), 8u);
}

TEST(HashTableTest, InsertAndFind) {
    HashTable ht;
    ht.insert(1, 100);
    ht.insert(2, 200);
    ASSERT_EQ(ht.size(), 2u);

    int v = 0;
    EXPECT_TRUE(ht.find(1, v));
    EXPECT_EQ(v, 100);
    EXPECT_TRUE(ht.find(2, v));
    EXPECT_EQ(v, 200);
    EXPECT_FALSE(ht.find(3, v));
}

TEST(HashTableTest, InsertOverwrites) {
    HashTable ht;
    ht.insert(1, 100);
    ht.insert(1, 999);
    EXPECT_EQ(ht.size(), 1u);
    int v = 0;
    EXPECT_TRUE(ht.find(1, v));
    EXPECT_EQ(v, 999);
}

TEST(HashTableTest, Erase) {
    HashTable ht;
    ht.insert(1, 100);
    ht.insert(2, 200);
    EXPECT_TRUE(ht.erase(1));
    EXPECT_EQ(ht.size(), 1u);
    EXPECT_FALSE(ht.erase(1));
    int v = 0;
    EXPECT_FALSE(ht.find(1, v));
    EXPECT_TRUE(ht.find(2, v));
}

TEST(HashTableTest, ManyInsertsTriggerRehash) {
    HashTable ht(8);
    for (int i = 0; i < 1000; ++i) {
        ht.insert(i, i * 2);
    }
    EXPECT_EQ(ht.size(), 1000u);
    EXPECT_GT(ht.capacity(), 8u);
    for (int i = 0; i < 1000; ++i) {
        int v = 0;
        ASSERT_TRUE(ht.find(i, v));
        EXPECT_EQ(v, i * 2);
    }
}

TEST(HashTableTest, CopyConstructor) {
    HashTable a;
    a.insert(1, 10);
    a.insert(2, 20);
    HashTable b(a);
    EXPECT_EQ(b.size(), 2u);
    int v = 0;
    EXPECT_TRUE(b.find(1, v));
    EXPECT_EQ(v, 10);
    b.insert(3, 30);
    EXPECT_EQ(a.size(), 2u);
}

TEST(HashTableTest, MoveConstructor) {
    HashTable a;
    a.insert(1, 10);
    HashTable b(std::move(a));
    EXPECT_EQ(b.size(), 1u);
    EXPECT_TRUE(a.empty());
}

TEST(HashTableTest, CopyAssignment) {
    HashTable a;
    a.insert(1, 10);
    HashTable b;
    b = a;
    EXPECT_EQ(b.size(), 1u);
}

TEST(HashTableTest, MoveAssignment) {
    HashTable a;
    a.insert(1, 10);
    HashTable b;
    b = std::move(a);
    EXPECT_EQ(b.size(), 1u);
    EXPECT_TRUE(a.empty());
}

TEST(HashTableTest, Clear) {
    HashTable ht;
    ht.insert(1, 10);
    ht.insert(2, 20);
    ht.clear();
    EXPECT_TRUE(ht.empty());
    EXPECT_EQ(ht.size(), 0u);
}

TEST(HashTableTest, NegativeKeys) {
    HashTable ht;
    ht.insert(-5, 50);
    int v = 0;
    EXPECT_TRUE(ht.find(-5, v));
    EXPECT_EQ(v, 50);
}

TEST(HashTableTest, LinearProbingInsertFind) {
    HashTable ht(8, HashTable::CollisionMode::LinearProbing);
    ht.insert(1, 100);
    ht.insert(2, 200);
    ht.insert(3, 300);
    EXPECT_EQ(ht.size(), 3u);

    int v = 0;
    EXPECT_TRUE(ht.find(1, v));
    EXPECT_EQ(v, 100);
    EXPECT_TRUE(ht.find(2, v));
    EXPECT_EQ(v, 200);
    EXPECT_TRUE(ht.find(3, v));
    EXPECT_EQ(v, 300);
    EXPECT_FALSE(ht.find(4, v));
}

TEST(HashTableTest, LinearProbingOverwrite) {
    HashTable ht(8, HashTable::CollisionMode::LinearProbing);
    ht.insert(1, 100);
    ht.insert(1, 999);
    EXPECT_EQ(ht.size(), 1u);
    int v = 0;
    EXPECT_TRUE(ht.find(1, v));
    EXPECT_EQ(v, 999);
}

TEST(HashTableTest, LinearProbingErase) {
    HashTable ht(8, HashTable::CollisionMode::LinearProbing);
    ht.insert(1, 100);
    ht.insert(2, 200);
    EXPECT_TRUE(ht.erase(1));
    EXPECT_EQ(ht.size(), 1u);
    EXPECT_FALSE(ht.erase(1));
    int v = 0;
    EXPECT_FALSE(ht.find(1, v));
    EXPECT_TRUE(ht.find(2, v));
}

TEST(HashTableTest, LinearProbingRehash) {
    HashTable ht(8, HashTable::CollisionMode::LinearProbing);
    for (int i = 0; i < 100; ++i) {
        ht.insert(i, i * 10);
    }
    EXPECT_EQ(ht.size(), 100u);
    EXPECT_GT(ht.capacity(), 8u);
    for (int i = 0; i < 100; ++i) {
        int v = 0;
        ASSERT_TRUE(ht.find(i, v));
        EXPECT_EQ(v, i * 10);
    }
}

TEST(HashTableTest, LinearProbingCopyMove) {
    HashTable a(8, HashTable::CollisionMode::LinearProbing);
    a.insert(1, 10);
    a.insert(2, 20);

    HashTable b(a);
    EXPECT_EQ(b.size(), 2u);
    int v = 0;
    EXPECT_TRUE(b.find(1, v));
    EXPECT_EQ(v, 10);

    HashTable c(std::move(a));
    EXPECT_EQ(c.size(), 2u);
    EXPECT_TRUE(a.empty());
}

TEST(HashTableTest, LinearProbingSerialization) {
    HashTable ht(8, HashTable::CollisionMode::LinearProbing);
    ht.insert(1, 10);
    ht.insert(2, 20);

    std::stringstream ss;
    ht.write_text(ss);

    HashTable ht2(8, HashTable::CollisionMode::LinearProbing);
    ht2.read_text(ss);
    EXPECT_EQ(ht2.size(), 2u);
    int v = 0;
    EXPECT_TRUE(ht2.find(1, v));
    EXPECT_EQ(v, 10);
}

TEST(HashTableTest, ChainingSerializationBinary) {
    HashTable ht;
    ht.insert(1, 10);
    ht.insert(2, 20);

    std::stringstream ss(std::ios::in | std::ios::out | std::ios::binary);
    ht.write_binary(ss);

    HashTable ht2;
    ht2.read_binary(ss);
    EXPECT_EQ(ht2.size(), 2u);
    int v = 0;
    EXPECT_TRUE(ht2.find(2, v));
    EXPECT_EQ(v, 20);
}

TEST(HashTableTest, InitializerListConstructor) {
    HashTable ht{{1, 10}, {2, 20}, {3, 30}};
    EXPECT_EQ(ht.size(), 3u);
    int v = 0;
    EXPECT_TRUE(ht.find(1, v));
    EXPECT_EQ(v, 10);
    EXPECT_TRUE(ht.find(3, v));
    EXPECT_EQ(v, 30);
}
