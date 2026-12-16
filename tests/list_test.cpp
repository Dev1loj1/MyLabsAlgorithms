#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include "list.h"

TEST(ListTest, EmptyList) {
  List<int> list;

  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
  EXPECT_EQ(list.begin(), list.end());
  EXPECT_THROW(list.front(), std::out_of_range);
  EXPECT_THROW(list.back(), std::out_of_range);
  EXPECT_THROW(list.pop_front(), std::out_of_range);
}

TEST(ListTest, InsertRemoveAndClear) {
  List<int> list;
  list.push_back(2);
  list.push_front(1);
  list.push_back(3);

  EXPECT_EQ(list.size(), 3);
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 3);

  list.pop_front();
  EXPECT_EQ(list.front(), 2);
  list.pop_front();
  list.pop_front();
  EXPECT_TRUE(list.empty());

  list.push_back(4);
  EXPECT_EQ(list.front(), 4);
  EXPECT_EQ(list.back(), 4);
  list.clear();
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.begin(), list.end());
}

TEST(ListTest, IteratorOperators) {
  List<int> list{1, 2, 3};
  auto it = list.begin();
  auto copy = it;

  EXPECT_EQ(it, copy);
  EXPECT_EQ(*it++, 1);
  EXPECT_EQ(*it, 2);
  EXPECT_EQ(*(++it), 3);
  EXPECT_NE(it, list.end());
  EXPECT_EQ(it + 1, list.end());
  EXPECT_EQ(list.begin() + 2, it);

  it = list.begin();
  it += 2;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(it, list.end());
  EXPECT_THROW(it += 1, std::out_of_range);
}

TEST(ListTest, IteratorCanChangeElements) {
  List<int> list{1, 2, 3};
  *list.begin() = 10;

  std::vector<int> values;
  for (int& value : list) {
    value *= 2;
    values.push_back(value);
  }

  EXPECT_EQ(values, (std::vector<int>{20, 4, 6}));
  EXPECT_EQ(list.front(), 20);
  EXPECT_EQ(list.back(), 6);
}

TEST(ListTest, CopyAndMove) {
  List<std::string> original{"one", "two"};
  List<std::string> copied(original);
  copied.front() = "changed";
  EXPECT_EQ(original.front(), "one");
  EXPECT_EQ(copied.front(), "changed");

  List<std::string> assigned;
  assigned = original;
  EXPECT_EQ(assigned.size(), 2);
  EXPECT_EQ(assigned.back(), "two");

  List<std::string> moved(std::move(assigned));
  EXPECT_TRUE(assigned.empty());
  EXPECT_EQ(moved.size(), 2);
  assigned = std::move(moved);
  EXPECT_TRUE(moved.empty());
  EXPECT_EQ(assigned.back(), "two");
}

TEST(ListTest, ConstAccess) {
  const List<std::string> list{"one", "two"};
  EXPECT_EQ(list.front(), "one");
  EXPECT_EQ(list.back(), "two");
  EXPECT_EQ(list.size(), 2);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
