#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

#include "queue.hpp"

using lab3::Queue;

TEST(QueueTest, DefaultConstructor) {
    Queue q;
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(q.size(), 0u);
}

TEST(QueueTest, InitializerList) {
    Queue q{1, 2, 3};
    ASSERT_EQ(q.size(), 3u);
    EXPECT_EQ(q.front(), 1);
    EXPECT_EQ(q.back(), 3);
}

TEST(QueueTest, PushPop) {
    Queue q;
    q.push(1);
    q.push(2);
    EXPECT_EQ(q.front(), 1);
    EXPECT_EQ(q.back(), 2);
    q.pop();
    EXPECT_EQ(q.front(), 2);
    q.pop();
    EXPECT_TRUE(q.empty());
}

TEST(QueueTest, PopEmptyThrows) {
    Queue q;
    EXPECT_THROW(q.pop(), std::out_of_range);
    EXPECT_THROW(q.front(), std::out_of_range);
    EXPECT_THROW(q.back(), std::out_of_range);
}

TEST(QueueTest, CopyConstructor) {
    Queue a{1, 2, 3};
    Queue b(a);
    ASSERT_EQ(b.size(), 3u);
    EXPECT_EQ(b.front(), 1);
    b.pop();
    EXPECT_EQ(a.size(), 3u);
}

TEST(QueueTest, MoveConstructor) {
    Queue a{1, 2, 3};
    Queue b(std::move(a));
    EXPECT_EQ(b.size(), 3u);
    EXPECT_TRUE(a.empty());
}

TEST(QueueTest, CopyAssignment) {
    Queue a{1, 2, 3};
    Queue b;
    b = a;
    EXPECT_EQ(b.size(), 3u);
    EXPECT_EQ(b.front(), 1);
}

TEST(QueueTest, MoveAssignment) {
    Queue a{1, 2, 3};
    Queue b;
    b = std::move(a);
    EXPECT_EQ(b.size(), 3u);
    EXPECT_TRUE(a.empty());
}

TEST(QueueTest, Clear) {
    Queue q{1, 2, 3};
    q.clear();
    EXPECT_TRUE(q.empty());
}

TEST(QueueTest, SelfAssignment) {
    Queue a{1, 2, 3};
    a = a;
    EXPECT_EQ(a.size(), 3u);
    EXPECT_EQ(a.front(), 1);
}

TEST(QueueTest, ManyElements) {
    Queue q;
    for (int i = 0; i < 1000; ++i) {
        q.push(i);
    }
    EXPECT_EQ(q.size(), 1000u);
    EXPECT_EQ(q.front(), 0);
    EXPECT_EQ(q.back(), 999);
    for (int i = 0; i < 1000; ++i) {
        EXPECT_EQ(q.front(), i);
        q.pop();
    }
    EXPECT_TRUE(q.empty());
}

TEST(QueueTest, SerializationEmpty) {
    Queue q;
    std::stringstream ss;
    q.write_text(ss);
    Queue r{1, 2, 3};
    r.read_text(ss);
    EXPECT_TRUE(r.empty());
}

TEST(QueueTest, SerializationPreservesOrder) {
    Queue q{1, 2, 3, 4, 5};
    std::stringstream ss;
    q.write_text(ss);

    Queue r;
    r.read_text(ss);
    EXPECT_EQ(r.size(), 5u);
    EXPECT_EQ(r.front(), 1);
    EXPECT_EQ(r.back(), 5);
}
