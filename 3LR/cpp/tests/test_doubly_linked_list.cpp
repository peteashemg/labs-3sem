#include <gtest/gtest.h>

#include <stdexcept>

#include "doubly_linked_list.hpp"

using lab3::DoublyLinkedList;

TEST(DoublyLinkedListTest, PushBackAndFrontKeepOrder) {
    DoublyLinkedList l;
    l.push_back(2);
    l.push_back(3);
    l.push_front(1);
    EXPECT_EQ(l.size(), 3u);
    EXPECT_EQ(l.front(), 1);
    EXPECT_EQ(l.back(), 3);
    EXPECT_EQ(l.at(1), 2);
}

TEST(DoublyLinkedListTest, PopFrontAndBack) {
    DoublyLinkedList l{1, 2, 3};
    l.pop_front();
    l.pop_back();
    EXPECT_EQ(l.size(), 1u);
    EXPECT_EQ(l.front(), 2);
    EXPECT_EQ(l.back(), 2);
    l.pop_back();
    EXPECT_TRUE(l.empty());
    EXPECT_THROW(l.pop_back(), std::out_of_range);
    EXPECT_THROW(l.pop_front(), std::out_of_range);
}

TEST(DoublyLinkedListTest, InsertAtEveryPosition) {
    DoublyLinkedList l{1, 3};
    l.insert(1, 2);   // в середину
    l.insert(0, 0);   // в начало
    l.insert(4, 4);   // в конец
    EXPECT_EQ(l.reversed(), (std::vector<int>{4, 3, 2, 1, 0}));
    EXPECT_THROW(l.insert(9, 1), std::out_of_range);
}

TEST(DoublyLinkedListTest, EraseAtEveryPosition) {
    DoublyLinkedList l{0, 1, 2, 3, 4};
    l.erase(0);   // голова
    l.erase(2);   // середина
    l.erase(2);   // хвост
    EXPECT_EQ(l.reversed(), (std::vector<int>{2, 1}));
    EXPECT_THROW(l.erase(2), std::out_of_range);
}

TEST(DoublyLinkedListTest, AtUsesBothEnds) {
    DoublyLinkedList l{10, 20, 30, 40, 50};
    EXPECT_EQ(l.at(0), 10);
    EXPECT_EQ(l.at(4), 50);
    EXPECT_EQ(l.at(3), 40);
    l.at(2) = 99;
    EXPECT_EQ(l.at(2), 99);
    EXPECT_THROW(l.at(5), std::out_of_range);
}

TEST(DoublyLinkedListTest, CopyAndMove) {
    DoublyLinkedList a{1, 2, 3};
    DoublyLinkedList b(a);
    EXPECT_EQ(b.reversed(), (std::vector<int>{3, 2, 1}));
    DoublyLinkedList c(std::move(a));
    EXPECT_EQ(c.size(), 3u);
    EXPECT_TRUE(a.empty());
    b = c;
    EXPECT_EQ(b.reversed(), (std::vector<int>{3, 2, 1}));
    b = DoublyLinkedList{7};
    EXPECT_EQ(b.front(), 7);
}
