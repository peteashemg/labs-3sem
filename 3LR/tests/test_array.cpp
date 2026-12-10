#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

#include "array.hpp"

using lab3::Array;

TEST(ArrayTest, DefaultConstructor) {
    Array a;
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.size(), 0u);
    EXPECT_EQ(a.capacity(), 0u);
}

TEST(ArrayTest, SizedConstructor) {
    Array a(5);
    EXPECT_EQ(a.size(), 5u);
    for (std::size_t i = 0; i < a.size(); ++i) {
        EXPECT_EQ(a[i], 0);
    }
}

TEST(ArrayTest, SizedConstructorWithValue) {
    Array a(3, 42);
    ASSERT_EQ(a.size(), 3u);
    EXPECT_EQ(a[0], 42);
    EXPECT_EQ(a[1], 42);
    EXPECT_EQ(a[2], 42);
}

TEST(ArrayTest, InitializerList) {
    Array a{1, 2, 3, 4};
    ASSERT_EQ(a.size(), 4u);
    EXPECT_EQ(a[0], 1);
    EXPECT_EQ(a[3], 4);
}

TEST(ArrayTest, PushBackGrows) {
    Array a;
    for (int i = 0; i < 100; ++i) {
        a.push_back(i);
    }
    ASSERT_EQ(a.size(), 100u);
    EXPECT_GE(a.capacity(), 100u);
    for (int i = 0; i < 100; ++i) {
        EXPECT_EQ(a[static_cast<std::size_t>(i)], i);
    }
}

TEST(ArrayTest, PopBack) {
    Array a{1, 2, 3};
    a.pop_back();
    EXPECT_EQ(a.size(), 2u);
    EXPECT_EQ(a[1], 2);
}

TEST(ArrayTest, PopBackEmptyThrows) {
    Array a;
    EXPECT_THROW(a.pop_back(), std::out_of_range);
}

TEST(ArrayTest, AtThrowsOutOfRange) {
    Array a{1, 2, 3};
    EXPECT_THROW(a.at(5), std::out_of_range);
    EXPECT_EQ(a.at(0), 1);
}

TEST(ArrayTest, CopyConstructor) {
    Array a{1, 2, 3};
    Array b(a);
    ASSERT_EQ(b.size(), 3u);
    EXPECT_EQ(b[0], 1);
    b[0] = 100;
    EXPECT_EQ(a[0], 1);
}

TEST(ArrayTest, MoveConstructor) {
    Array a{1, 2, 3};
    Array b(std::move(a));
    EXPECT_EQ(b.size(), 3u);
    EXPECT_TRUE(a.empty());
}

TEST(ArrayTest, CopyAssignment) {
    Array a{1, 2, 3};
    Array b;
    b = a;
    EXPECT_EQ(b.size(), 3u);
    EXPECT_EQ(b[2], 3);
}

TEST(ArrayTest, MoveAssignment) {
    Array a{1, 2, 3};
    Array b;
    b = std::move(a);
    EXPECT_EQ(b.size(), 3u);
    EXPECT_TRUE(a.empty());
}

TEST(ArrayTest, Clear) {
    Array a{1, 2, 3};
    a.clear();
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.size(), 0u);
}

TEST(ArrayTest, InsertAndErase) {
    Array a{1, 2, 4};
    a.insert(2, 3);
    ASSERT_EQ(a.size(), 4u);
    EXPECT_EQ(a[2], 3);
    EXPECT_EQ(a[3], 4);

    a.erase(1);
    ASSERT_EQ(a.size(), 3u);
    EXPECT_EQ(a[0], 1);
    EXPECT_EQ(a[1], 3);
    EXPECT_EQ(a[2], 4);
}

TEST(ArrayTest, InsertEraseOutOfRange) {
    Array a{1, 2, 3};
    EXPECT_THROW(a.insert(10, 0), std::out_of_range);
    EXPECT_THROW(a.erase(10), std::out_of_range);
}

TEST(ArrayTest, InsertAtBeginAndEnd) {
    Array a{2, 3};
    a.insert(0, 1);
    EXPECT_EQ(a[0], 1);
    EXPECT_EQ(a[2], 3);

    a.insert(a.size(), 4);
    EXPECT_EQ(a[a.size() - 1], 4);
}

TEST(ArrayTest, InsertTriggersReallocation) {
    Array a;
    for (int i = 0; i < 10; ++i) {
        a.insert(0, i);
    }
    EXPECT_EQ(a.size(), 10u);
    EXPECT_EQ(a[0], 9);
    EXPECT_EQ(a[9], 0);
}

TEST(ArrayTest, EraseFirstAndLast) {
    Array a{1, 2, 3};
    a.erase(0);
    EXPECT_EQ(a[0], 2);
    a.erase(a.size() - 1);
    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(a[0], 2);
}

TEST(ArrayTest, SelfAssignment) {
    Array a{1, 2, 3};
    a = a;
    EXPECT_EQ(a.size(), 3u);
    EXPECT_EQ(a[0], 1);
}

TEST(ArrayTest, SelfMoveAssignment) {
    Array a{1, 2, 3};
    a = std::move(a);
    EXPECT_NO_THROW(a.size());
}

TEST(ArrayTest, CapacityGrowsOnPushBack) {
    Array a{1, 2, 3};
    std::size_t cap = a.capacity();
    a.push_back(4);
    EXPECT_GE(a.capacity(), cap);
    EXPECT_EQ(a.size(), 4u);
}

TEST(ArrayTest, ConstAccess) {
    const Array a{1, 2, 3};
    EXPECT_EQ(a[0], 1);
    EXPECT_EQ(a.at(2), 3);
    EXPECT_THROW(a.at(10), std::out_of_range);
}

TEST(ArrayTest, SerializationEmpty) {
    Array a;
    std::stringstream ss;
    a.write_text(ss);
    Array b{1, 2, 3};
    b.read_text(ss);
    EXPECT_TRUE(b.empty());
}
