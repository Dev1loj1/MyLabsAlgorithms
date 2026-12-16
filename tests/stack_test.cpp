#include "Stack.h"

#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

TEST(StackTest, RemovesLastPushedItemFirst) {
  Stack<int> stack;
  EXPECT_TRUE(stack.empty());
  EXPECT_EQ(stack.size(), 0u);

  stack.push(10);
  stack.push(20);
  stack.push(30);
  EXPECT_EQ(stack.size(), 3u);
  EXPECT_EQ(stack.top(), 30);

  stack.pop();
  EXPECT_EQ(stack.top(), 20);
  stack.pop();
  EXPECT_EQ(stack.top(), 10);
  stack.pop();
  EXPECT_TRUE(stack.empty());
  EXPECT_EQ(stack.size(), 0u);
}

TEST(StackTest, RejectsAccessToEmptyStack) {
  const Stack<int> empty_stack;
  EXPECT_THROW(empty_stack.top(), std::out_of_range);

  Stack<int> stack;
  EXPECT_THROW(stack.pop(), std::out_of_range);
}

TEST(StackTest, CanPushAgainAfterRemovingAllItems) {
  Stack<std::string> stack;
  stack.push("first");
  stack.pop();
  stack.push("second");
  EXPECT_EQ(stack.size(), 1u);
  EXPECT_EQ(stack.top(), "second");
}

TEST(StackTest, CopyHasIndependentContents) {
  Stack<std::string> original;
  std::string bottom = "bottom";
  original.push(bottom);
  bottom.clear();
  original.push("top");

  Stack<std::string> copy = original;
  copy.pop();
  EXPECT_EQ(original.top(), "top");
  EXPECT_EQ(copy.top(), "bottom");

  Stack<std::string> assigned;
  assigned = original;
  original.pop();
  EXPECT_EQ(assigned.top(), "top");
}

TEST(StackTest, MovesContentsAndLeavesSourceReusable) {
  Stack<int> original;
  original.push(10);
  original.push(20);

  Stack<int> moved = std::move(original);
  EXPECT_TRUE(original.empty());
  EXPECT_EQ(moved.size(), 2u);
  EXPECT_EQ(moved.top(), 20);

  original.push(30);
  original = std::move(moved);
  EXPECT_TRUE(moved.empty());
  EXPECT_EQ(original.top(), 20);
  original.pop();
  EXPECT_EQ(original.top(), 10);
}

TEST(StackTest, SupportsMoveOnlyValues) {
  Stack<std::unique_ptr<int>> stack;
  stack.push(std::make_unique<int>(42));
  ASSERT_EQ(stack.size(), 1u);
  EXPECT_EQ(*stack.top(), 42);
  stack.pop();
  EXPECT_TRUE(stack.empty());
}
