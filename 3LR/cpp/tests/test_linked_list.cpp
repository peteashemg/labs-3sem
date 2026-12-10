#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

#include "linked_list.hpp"

using lab3::LinkedList;

TEST(LinkedListTest, DefaultConstructor) {
    LinkedList l;
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(l.size(), 0u);
}

TEST(LinkedListTest, InitializerList) {
    LinkedList l{1, 2, 3};
    ASSERT_EQ(l.size(), 3u);
    EXPECT_EQ(l.front(), 1);
    EXPECT_EQ(l.back(), 3);
}

TEST(LinkedListTest, PushBackAndFront) {
    LinkedList l;
    l.push_back(1);
    l.push_back(2);
    l.push_front(0);
    ASSERT_EQ(l.size(), 3u);
    EXPECT_EQ(l.front(), 0);
    EXPECT_EQ(l.back(), 2);
}

TEST(LinkedListTest, PopBackAndFront) {
    LinkedList l{1, 2, 3};
    l.pop_back();
    EXPECT_EQ(l.back(), 2);
    l.pop_front();
    EXPECT_EQ(l.front(), 2);
    EXPECT_EQ(l.size(), 1u);
}

TEST(LinkedListTest, PopEmptyThrows) {
    LinkedList l;
    EXPECT_THROW(l.pop_back(), std::out_of_range);
    EXPECT_THROW(l.pop_front(), std::out_of_range);
    EXPECT_THROW(l.front(), std::out_of_range);
    EXPECT_THROW(l.back(), std::out_of_range);
}

TEST(LinkedListTest, At) {
    LinkedList l{10, 20, 30};
    EXPECT_EQ(l.at(0), 10);
    EXPECT_EQ(l.at(2), 30);
    EXPECT_THROW(l.at(5), std::out_of_range);
}

TEST(LinkedListTest, Insert) {
    LinkedList l{1, 3};
    l.insert(1, 2);
    ASSERT_EQ(l.size(), 3u);
    EXPECT_EQ(l.at(0), 1);
    EXPECT_EQ(l.at(1), 2);
    EXPECT_EQ(l.at(2), 3);

    l.insert(0, 0);
    EXPECT_EQ(l.front(), 0);

    l.insert(l.size(), 4);
    EXPECT_EQ(l.back(), 4);
}

TEST(LinkedListTest, Erase) {
    LinkedList l{1, 2, 3, 4};
    l.erase(1);
    ASSERT_EQ(l.size(), 3u);
    EXPECT_EQ(l.at(0), 1);
    EXPECT_EQ(l.at(1), 3);

    l.erase(0);
    EXPECT_EQ(l.front(), 3);

    l.erase(l.size() - 1);
    EXPECT_EQ(l.back(), 3);
}

TEST(LinkedListTest, InsertEraseOutOfRange) {
    LinkedList l{1, 2};
    EXPECT_THROW(l.insert(10, 0), std::out_of_range);
    EXPECT_THROW(l.erase(10), std::out_of_range);
}

TEST(LinkedListTest, CopyConstructor) {
    LinkedList a{1, 2, 3};
    LinkedList b(a);
    ASSERT_EQ(b.size(), 3u);
    EXPECT_EQ(b.at(0), 1);
    b.push_back(4);
    EXPECT_EQ(a.size(), 3u);
}

TEST(LinkedListTest, MoveConstructor) {
    LinkedList a{1, 2, 3};
    LinkedList b(std::move(a));
    EXPECT_EQ(b.size(), 3u);
    EXPECT_TRUE(a.empty());
}

TEST(LinkedListTest, CopyAssignment) {
    LinkedList a{1, 2, 3};
    LinkedList b;
    b = a;
    EXPECT_EQ(b.size(), 3u);
}

TEST(LinkedListTest, MoveAssignment) {
    LinkedList a{1, 2, 3};
    LinkedList b;
    b = std::move(a);
    EXPECT_EQ(b.size(), 3u);
    EXPECT_TRUE(a.empty());
}

TEST(LinkedListTest, Clear) {
    LinkedList l{1, 2, 3};
    l.clear();
    EXPECT_TRUE(l.empty());
}

TEST(LinkedListTest, SingleElement) {
    LinkedList l;
    l.push_back(42);
    EXPECT_EQ(l.front(), 42);
    EXPECT_EQ(l.back(), 42);
    l.pop_back();
    EXPECT_TRUE(l.empty());
}

TEST(LinkedListTest, SingleElementPopFront) {
    LinkedList l;
    l.push_front(42);
    l.pop_front();
    EXPECT_TRUE(l.empty());
}

TEST(LinkedListTest, SelfAssignment) {
    LinkedList a{1, 2, 3};
    a = a;
    EXPECT_EQ(a.size(), 3u);
}

TEST(LinkedListTest, ConstAt) {
    const LinkedList l{10, 20, 30};
    EXPECT_EQ(l.at(0), 10);
    EXPECT_EQ(l.at(2), 30);
    EXPECT_THROW(l.at(5), std::out_of_range);
}

TEST(LinkedListTest, AtModifies) {
    LinkedList l{1, 2, 3};
    l.at(1) = 99;
    EXPECT_EQ(l.at(1), 99);
}

TEST(LinkedListTest, SerializationEmpty) {
    LinkedList l;
    std::stringstream ss;
    l.write_text(ss);
    LinkedList m{1, 2, 3};
    m.read_text(ss);
    EXPECT_TRUE(m.empty());
}
