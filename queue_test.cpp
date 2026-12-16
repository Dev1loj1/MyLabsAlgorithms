#include "queue.h"

#include <gtest/gtest.h>
#include <stdexcept>

TEST(QueueTest, StartsEmpty) {
    const Queue queue;
    EXPECT_TRUE(queue.empty());
    EXPECT_EQ(queue.size(), 0u);
}

TEST(QueueTest, ReturnsValuesInInsertionOrder) {
    Queue queue;
    queue.push(10);
    queue.push(-5);
    queue.push(10);

    EXPECT_FALSE(queue.empty());
    EXPECT_EQ(queue.size(), 3u);
    EXPECT_EQ(queue.front(), 10);
    EXPECT_EQ(queue.front(), 10);
    EXPECT_EQ(queue.size(), 3u);
    queue.pop();
    EXPECT_EQ(queue.front(), -5);
    queue.pop();
    EXPECT_EQ(queue.front(), 10);
    queue.pop();

    EXPECT_TRUE(queue.empty());
    EXPECT_EQ(queue.size(), 0u);
}

TEST(QueueTest, ThrowsWhenAccessingEmptyQueue) {
    Queue queue;
    EXPECT_THROW(queue.front(), std::out_of_range);
    EXPECT_THROW(queue.pop(), std::out_of_range);
    EXPECT_TRUE(queue.empty());
}

TEST(QueueTest, CanBeReusedAfterRemovingLastElement) {
    Queue queue;
    queue.push(1);
    queue.pop();
    queue.push(2);

    EXPECT_EQ(queue.size(), 1u);
    EXPECT_EQ(queue.front(), 2);
}

TEST(QueueTest, PreservesOrderAcrossManyInsertionsAndRemovals) {
    Queue queue;
    for (int value = 0; value < 4; ++value) {
        queue.push(value);
    }
    queue.pop();
    queue.pop();

    for (int value = 4; value < 12; ++value) {
        queue.push(value);
    }
    EXPECT_EQ(queue.size(), 10u);

    for (int value = 2; value < 12; ++value) {
        ASSERT_FALSE(queue.empty());
        EXPECT_EQ(queue.front(), value);
        queue.pop();
    }
    EXPECT_TRUE(queue.empty());
}

TEST(QueueTest, CopiesHaveIndependentNodes) {
    Queue original;
    original.push(1);
    original.push(2);

    Queue copy(original);
    copy.pop();
    copy.push(3);
    EXPECT_EQ(original.front(), 1);
    EXPECT_EQ(original.size(), 2u);
    EXPECT_EQ(copy.front(), 2);
    EXPECT_EQ(copy.size(), 2u);

    Queue assigned;
    assigned = original;
    original.pop();
    EXPECT_EQ(assigned.front(), 1);
    EXPECT_EQ(assigned.size(), 2u);
}
