#include "MultiStack.h"

#include <gtest/gtest.h>
#include <initializer_list>
#include <stdexcept>

TEST(MultiStackTest, PreservesStackContentsWhenRepacking) {
    MultiStack<int> multistack(3, 14);
    multistack.push(0, 3);
    multistack.push(0, 7);
    multistack.push(2, 4);
    multistack.push(2, 9);
    multistack.push(2, 8);
    multistack.push(2, 4);

    EXPECT_EQ(multistack.pop(0), 7);
    multistack.push(0, 4);
    multistack.push(2, 5);

    EXPECT_TRUE(multistack.empty(1));
    EXPECT_EQ(multistack.top(0), 4);
    for (int value : {4, 3}) {
        EXPECT_EQ(multistack.pop(0), value);
    }
    for (int value : {5, 4, 8, 9, 4}) {
        EXPECT_EQ(multistack.pop(2), value);
    }
    EXPECT_TRUE(multistack.empty(0));
    EXPECT_TRUE(multistack.empty(2));
}

TEST(MultiStackTest, RejectsAccessToAnEmptyStack) {
    MultiStack<int> multistack(2, 2);

    EXPECT_TRUE(multistack.empty(0));
    EXPECT_THROW(multistack.top(0), std::underflow_error);
    EXPECT_THROW(multistack.pop(0), std::underflow_error);
}

TEST(MultiStackTest, ReusesSpaceAfterPoppingFromFullStorage) {
    MultiStack<int> multistack(2, 2);
    multistack.push(0, 1);
    multistack.push(1, 2);

    EXPECT_THROW(multistack.push(0, 3), std::overflow_error);
    EXPECT_EQ(multistack.pop(1), 2);
    multistack.push(0, 3);
    EXPECT_EQ(multistack.pop(0), 3);
    EXPECT_EQ(multistack.pop(0), 1);
}
