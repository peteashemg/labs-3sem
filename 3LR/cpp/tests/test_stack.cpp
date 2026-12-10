#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

#include "stack.hpp"

using lab3::Stack;

TEST(StackTest, DefaultConstructor) {
    Stack s;
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0u);
}

TEST(StackTest, InitializerList) {
    Stack s{1, 2, 3};
    ASSERT_EQ(s.size(), 3u);
    EXPECT_EQ(s.top(), 3);
}

TEST(StackTest, PushPop) {
    Stack s;
    s.push(1);
    s.push(2);
    EXPECT_EQ(s.top(), 2);
    s.pop();
    EXPECT_EQ(s.top(), 1);
    s.pop();
    EXPECT_TRUE(s.empty());
}

TEST(StackTest, PopEmptyThrows) {
    Stack s;
    EXPECT_THROW(s.pop(), std::out_of_range);
    EXPECT_THROW(s.top(), std::out_of_range);
}

TEST(StackTest, CopyConstructor) {
    Stack a{1, 2, 3};
    Stack b(a);
    ASSERT_EQ(b.size(), 3u);
    EXPECT_EQ(b.top(), 3);
    b.pop();
    EXPECT_EQ(a.size(), 3u);
}

TEST(StackTest, MoveConstructor) {
    Stack a{1, 2, 3};
    Stack b(std::move(a));
    EXPECT_EQ(b.size(), 3u);
    EXPECT_TRUE(a.empty());
}

TEST(StackTest, CopyAssignment) {
    Stack a{1, 2, 3};
    Stack b;
    b = a;
    EXPECT_EQ(b.size(), 3u);
    EXPECT_EQ(b.top(), 3);
}

TEST(StackTest, MoveAssignment) {
    Stack a{1, 2, 3};
    Stack b;
    b = std::move(a);
    EXPECT_EQ(b.size(), 3u);
    EXPECT_TRUE(a.empty());
}

TEST(StackTest, Clear) {
    Stack s{1, 2, 3};
    s.clear();
    EXPECT_TRUE(s.empty());
}

TEST(StackTest, SelfAssignment) {
    Stack a{1, 2, 3};
    a = a;
    EXPECT_EQ(a.size(), 3u);
    EXPECT_EQ(a.top(), 3);
}

TEST(StackTest, ManyElements) {
    Stack s;
    for (int i = 0; i < 1000; ++i) {
        s.push(i);
    }
    EXPECT_EQ(s.size(), 1000u);
    EXPECT_EQ(s.top(), 999);
    for (int i = 999; i >= 0; --i) {
        EXPECT_EQ(s.top(), i);
        s.pop();
    }
    EXPECT_TRUE(s.empty());
}

TEST(StackTest, SerializationEmpty) {
    Stack s;
    std::stringstream ss;
    s.write_text(ss);
    Stack t{1, 2, 3};
    t.read_text(ss);
    EXPECT_TRUE(t.empty());
}

TEST(StackTest, SerializationPreservesOrder) {
    Stack s{1, 2, 3, 4, 5};
    std::stringstream ss;
    s.write_text(ss);

    Stack t;
    t.read_text(ss);
    EXPECT_EQ(t.size(), 5u);
    EXPECT_EQ(t.top(), 5);
    t.pop();
    EXPECT_EQ(t.top(), 4);
}
