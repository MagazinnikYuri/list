#include <gtest/gtest.h>
#include <stdexcept>
#include <utility>
#include "List.hpp"
#include "Task3.hpp"

TEST(ListTest, Empty) {
    List<int> list;
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.get_size(), 0);
    EXPECT_EQ(list.get_head(), nullptr);
}

TEST(ListTest, Push) {
    List<int> list;
    list.push_back(20);
    list.push_front(10);
    list.push_back(30);

    EXPECT_EQ(list.get_size(), 3);
    EXPECT_EQ(list.front(), 10);
    EXPECT_EQ(list.back(), 30);
    EXPECT_EQ(list[1], 20);
}

TEST(ListTest, Pop) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    list.pop_front();
    list.pop_back();

    EXPECT_EQ(list.get_size(), 1);
    EXPECT_EQ(list.front(), 20);
    EXPECT_EQ(list.back(), 20);

    list.pop_back();
    EXPECT_TRUE(list.empty());
}

TEST(ListTest, Insert) {
    List<int> list;
    list.insert(0, 10);
    list.insert(1, 30);
    list.insert(1, 20);

    EXPECT_EQ(list.get_size(), 3);
    EXPECT_EQ(list[0], 10);
    EXPECT_EQ(list[1], 20);
    EXPECT_EQ(list[2], 30);
}

TEST(ListTest, Erase) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    list.erase(1);
    EXPECT_EQ(list[1], 30);

    list.erase(0);
    list.erase(0);
    EXPECT_TRUE(list.empty());
}

TEST(ListTest, Clear) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);

    list.clear();
    list.clear();

    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.get_size(), 0);

    list.push_back(30);
    EXPECT_EQ(list.front(), 30);
}

TEST(ListTest, InvalidOperations) {
    List<int> list;

    EXPECT_THROW(list.front(), std::out_of_range);
    EXPECT_THROW(list.back(), std::out_of_range);
    EXPECT_THROW(list.pop_front(), std::out_of_range);
    EXPECT_THROW(list.pop_back(), std::out_of_range);
    EXPECT_THROW(list[0], std::out_of_range);
    EXPECT_THROW(list.erase(0), std::out_of_range);
    EXPECT_THROW(list.insert(1, 10), std::out_of_range);
}

TEST(ListTest, InvalidIndex) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);

    EXPECT_THROW(list[2], std::out_of_range);
    EXPECT_THROW(list.erase(2), std::out_of_range);
    EXPECT_THROW(list.insert(3, 30), std::out_of_range);

    EXPECT_EQ(list.get_size(), 2);
}

TEST(ListTest, ConstAccess) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);

    const List<int>& ref = list;
    EXPECT_EQ(ref.front(), 10);
    EXPECT_EQ(ref.back(), 20);
    EXPECT_EQ(ref[1], 20);
}

TEST(ListTest, CopyConstructor) {
    List<int> a;
    a.push_back(10);

    List<int> b(a);
    b[0] = 20;

    EXPECT_EQ(a[0], 10);
    EXPECT_EQ(b[0], 20);
}

TEST(ListTest, CopyAssignment) {
    List<int> a;
    a.push_back(10);

    List<int> b;
    b.push_back(99);
    b = a;
    b[0] = 20;

    EXPECT_EQ(a[0], 10);
    EXPECT_EQ(b[0], 20);

    b = b;
    EXPECT_EQ(b[0], 20);
}

TEST(ListTest, MoveConstructor) {
    List<int> a;
    a.push_back(10);

    List<int> b(std::move(a));

    EXPECT_TRUE(a.empty());
    EXPECT_EQ(b.front(), 10);
}

TEST(ListTest, MoveAssignment) {
    List<int> a;
    a.push_back(10);

    List<int> b;
    b.push_back(99);
    b = std::move(a);

    EXPECT_TRUE(a.empty());
    EXPECT_EQ(b.front(), 10);
}

TEST(ListTest, Iterator) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    int expected[] = { 10, 20, 30 };
    int i = 0;

    for (int x : list) {
        ASSERT_LT(i, 3);
        EXPECT_EQ(x, expected[i++]);
    }

    EXPECT_EQ(i, 3);
}

TEST(ListTest, EmptyIterator) {
    List<int> list;
    EXPECT_FALSE(list.begin() != list.end());
}

TEST(ListTest, DoubleType) {
    List<double> list;
    list.push_back(1.5);
    list.push_back(-2.75);
    list.insert(1, 0.25);

    EXPECT_DOUBLE_EQ(list[0], 1.5);
    EXPECT_DOUBLE_EQ(list[1], 0.25);
    EXPECT_DOUBLE_EQ(list[2], -2.75);

    list.pop_front();
    EXPECT_DOUBLE_EQ(list.front(), 0.25);
}

TEST(Task3Test, Middle) {
    List<int> list;
    for (int i = 1; i <= 5; i++) {
        list.push_back(i);
    }

    EXPECT_EQ(find_from_end(list, 2), 4);
    EXPECT_EQ(find_from_end(list, 3), 3);
}

TEST(Task3Test, FirstAndLast) {
    List<int> list;
    for (int i = 1; i <= 5; i++) {
        list.push_back(i);
    }

    EXPECT_EQ(find_from_end(list, 1), 5);
    EXPECT_EQ(find_from_end(list, 5), 1);
}

TEST(Task3Test, SingleElement) {
    List<int> list;
    list.push_back(42);

    EXPECT_EQ(find_from_end(list, 1), 42);
    EXPECT_THROW(find_from_end(list, 2), std::out_of_range);
}

TEST(Task3Test, InvalidIndex) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);

    EXPECT_THROW(find_from_end(list, 0), std::out_of_range);
    EXPECT_THROW(find_from_end(list, -1), std::out_of_range);
    EXPECT_THROW(find_from_end(list, 3), std::out_of_range);
}

TEST(Task3Test, EmptyList) {
    List<int> list;

    EXPECT_THROW(find_from_end(list, 1), std::out_of_range);
}

TEST(Task3Test, DoubleType) {
    List<double> list;
    list.push_back(1.5);
    list.push_back(2.75);
    list.push_back(-3.25);

    EXPECT_DOUBLE_EQ(find_from_end(list, 1), -3.25);
    EXPECT_DOUBLE_EQ(find_from_end(list, 2), 2.75);
    EXPECT_DOUBLE_EQ(find_from_end(list, 3), 1.5);
}
