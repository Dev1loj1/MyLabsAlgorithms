#include "Set.h"

#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <utility>

TEST(SetTests, InsertsElements) {
    Set set(10);
    set.insert(2);
    set += 3;
    set += 5;

    EXPECT_TRUE(set.is_member(2));
    EXPECT_TRUE(set.is_member(3));
    EXPECT_TRUE(set.is_member(5));
}

TEST(SetTests, ErasesElement) {
    Set set = Set(10) + 3;
    set.erase(3);

    EXPECT_FALSE(set.is_member(3));
}

TEST(SetTests, Union) {
    const Set left = Set(10) + 2 + 5;
    const Set right = Set(10) + 5 + 7;
    const Set combined = left + right;

    EXPECT_TRUE(combined.is_member(2));
    EXPECT_TRUE(combined.is_member(7));
}

TEST(SetTests, Intersection) {
    const Set left = Set(10) + 2 + 5;
    const Set right = Set(10) + 5 + 7;

    EXPECT_EQ(left * right, Set(10) + 5);
}

TEST(SetTests, Difference) {
    const Set left = Set(10) + 2 + 5;
    const Set right = Set(10) + 5 + 7;

    EXPECT_EQ(left - right, Set(10) + 2);
}

TEST(SetTests, SingleElementIntersection) {
    const Set set = Set(10) + 2 + 5;

    EXPECT_EQ(set * 5, Set(10) + 5);
    EXPECT_EQ(set * 4, Set(10));
}

TEST(SetTests, Complement) {
    const Set set = Set(10) + 2 + 5;
    const Set complement = -set;

    EXPECT_TRUE(complement.is_member(1));
    EXPECT_FALSE(complement.is_member(2));
}

TEST(SetTests, ConvertsToAndFromBitField) {
    const Set set = Set(10) + 2 + 5;
    const BitField bits = static_cast<BitField>(set);

    EXPECT_EQ(Set(bits), set);
}

TEST(SetTests, StreamRoundTrip) {
    const char* text = "{ 2, 3, 4, 6, 8, 10 }";
    std::istringstream input(text);
    Set set(10);
    ASSERT_TRUE(input >> set);

    std::ostringstream output;
    output << set;
    EXPECT_EQ(output.str(), text);
}

TEST(SetTests, InfersUniverseFromInput) {
    std::istringstream input("{ 2, 7 }");
    Set set;
    ASSERT_TRUE(input >> set);

    EXPECT_EQ(set.max_element(), 7);
    EXPECT_TRUE(set.is_member(7));
}

TEST(SetTests, MapsAssignmentSampleFromBitField) {
    std::istringstream input("01110101010011000010010101000010101111");
    BitField field;
    ASSERT_TRUE(input >> field);

    std::ostringstream output;
    output << Set(field);
    EXPECT_EQ(output.str(), "{ 2, 3, 4, 6, 8, 10, 13, 14, 19, 22, 24, 26, 31, 33, 35, 36, 37, 38 }");
}

TEST(SetTests, CopyAndMove) {
    const Set set = Set(10) + 2 + 5;
    Set copy = set;
    EXPECT_EQ(copy, set);

    const Set moved = std::move(copy);
    EXPECT_EQ(moved, set);
}

TEST(SetTests, RejectsElementZero) {
    Set set(10);
    EXPECT_THROW(set.insert(0), std::out_of_range);
}
