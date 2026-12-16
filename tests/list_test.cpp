#include "list.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

TEST(ListTest, InsertsAtBothEndsAndIteratesInOrder) {
  List<int> list{2, 3};
  list.push_front(1);
  list.push_back(4);

  EXPECT_EQ(list.size(), 4u);
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 4);
  EXPECT_EQ((std::vector<int>{list.begin(), list.end()}),
            (std::vector<int>{1, 2, 3, 4}));
}

TEST(ListTest, SupportsIteratorOffsetsAndChecksBounds) {
  List<int> list{10, 20, 30};
  auto iterator = list.begin();

  EXPECT_EQ(*iterator++, 10);
  EXPECT_EQ(*(iterator + 1), 30);
  EXPECT_EQ(iterator + 2, list.end());
  EXPECT_THROW(iterator + 3, std::out_of_range);
}

TEST(ListTest, RejectsAccessToEmptyList) {
  List<int> list;
  const List<int>& const_list = list;

  EXPECT_EQ(list.begin(), list.end());
  EXPECT_THROW(list.front(), std::out_of_range);
  EXPECT_THROW(list.back(), std::out_of_range);
  EXPECT_THROW(const_list.front(), std::out_of_range);
  EXPECT_THROW(const_list.back(), std::out_of_range);
  EXPECT_THROW(list.pop_front(), std::out_of_range);
}

TEST(ListTest, CanAppendAfterRemovingLastNodeOrClearing) {
  List<int> list{1};
  list.pop_front();
  EXPECT_TRUE(list.empty());
  list.push_back(2);
  EXPECT_EQ(list.front(), 2);

  list.push_back(3);
  list.clear();
  EXPECT_EQ(list.size(), 0u);
  EXPECT_EQ(list.begin(), list.end());
  list.push_back(4);
  EXPECT_EQ(list.front(), 4);
  EXPECT_EQ(list.back(), 4);
}
