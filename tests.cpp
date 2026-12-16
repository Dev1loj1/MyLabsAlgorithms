#include "DLinkedList.h"
#include <gtest/gtest.h>
#include <stdexcept>
#include <utility>

TEST(DLinkedListTest, EmptyListAndInsertion) {
    DLinkedList<int> list;
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
    EXPECT_EQ(list.begin(), list.end());

    list.push_back(2);
    list.push_front(1);
    list.push_back(3);
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(*list.begin(), 1);
    EXPECT_EQ(*(list.begin() + 1), 2);
    EXPECT_EQ(*--list.end(), 3);
}

TEST(DLinkedListTest, InsertEraseAndRemoveEnds) {
    DLinkedList<int> list;
    list.push_back(1);
    list.push_back(3);
    auto middle = list.insert(list.begin() + 1, 2);
    EXPECT_EQ(*middle, 2);
    EXPECT_EQ(*list.erase(middle), 3);

    list.insert(list.begin(), 0);
    list.insert(list.end(), 4);
    list.pop_front();
    list.pop_back();
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(*list.begin(), 1);
    EXPECT_EQ(*--list.end(), 3);

    list.clear();
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.begin(), list.end());
}

TEST(DLinkedListTest, CopyAndMoveOwnTheirNodes) {
    DLinkedList<int> original;
    original.push_back(1);
    original.push_back(2);
    DLinkedList<int> copy(original);
    *copy.begin() = 10;
    EXPECT_EQ(*original.begin(), 1);

    DLinkedList<int> assigned;
    assigned = original;
    EXPECT_EQ(assigned.size(), 2);
    assigned = assigned;
    EXPECT_EQ(*assigned.begin(), 1);

    DLinkedList<int> moved(std::move(copy));
    EXPECT_TRUE(copy.empty());
    EXPECT_EQ(*moved.begin(), 10);
    assigned = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(*assigned.begin(), 10);
}

TEST(IteratorTest, DereferenceAssignmentAndComparison) {
    DLinkedList<int> list;
    list.push_back(1);
    list.push_back(2);
    auto first = list.begin();
    auto second = list.end();
    second = first;
    EXPECT_TRUE(second == first);
    EXPECT_FALSE(second != first);
    EXPECT_TRUE(second != list.end());
    *second = 5;
    EXPECT_EQ(*list.begin(), 5);
}

TEST(IteratorTest, PrefixAndPostfixIncrementAndDecrement) {
    DLinkedList<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    auto it = list.begin();
    EXPECT_EQ(*it++, 1);
    EXPECT_EQ(*it, 2);
    EXPECT_EQ(*++it, 3);
    EXPECT_EQ(*it--, 3);
    EXPECT_EQ(*it, 2);
    EXPECT_EQ(*--it, 1);
    EXPECT_EQ(*--list.end(), 3);
}

TEST(IteratorTest, OffsetsAndDistance) {
    DLinkedList<int> list;
    for (int value : {1, 2, 3, 4}) list.push_back(value);
    auto it = list.begin();
    it += 2;
    EXPECT_EQ(*it, 3);
    EXPECT_EQ(*(it + 1), 4);
    it -= 1;
    EXPECT_EQ(*it, 2);
    EXPECT_EQ(*(it - 1), 1);
    EXPECT_EQ(*(it + (-1)), 1);
    EXPECT_EQ(*(it - (-1)), 3);
    EXPECT_EQ(list.end() - list.begin(), 4);
    EXPECT_EQ(list.begin() - list.end(), -4);
}

TEST(IteratorTest, InvalidOperationsThrow) {
    DLinkedList<int> list;
    EXPECT_THROW(*list.end(), std::out_of_range);
    EXPECT_THROW(++list.end(), std::out_of_range);
    EXPECT_THROW(--list.begin(), std::out_of_range);
    EXPECT_THROW(list.pop_back(), std::out_of_range);

    DLinkedList<int> other;
    other.push_back(7);
    EXPECT_THROW(list.end() - other.begin(), std::invalid_argument);
    EXPECT_THROW(list.insert(other.begin(), 1), std::invalid_argument);
    EXPECT_THROW(list.erase(list.end()), std::invalid_argument);
}
