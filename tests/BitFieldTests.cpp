#include "BitField.h"

#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <utility>

TEST(BitFieldTests, SetsAndReadsBitsAcrossWords) {
    BitField field(35);
    field.set(0);
    field.set(31);
    field.set(34);

    EXPECT_TRUE(field.get(0));
    EXPECT_TRUE(field.get(31));
    EXPECT_TRUE(field.get(34));
}

TEST(BitFieldTests, ResetsBit) {
    BitField field(35);
    field.set(31);
    field.reset(31);

    EXPECT_FALSE(field.get(31));
}

TEST(BitFieldTests, RejectsOutOfRangeIndex) {
    BitField field(35);
    EXPECT_THROW(field.set(35), std::out_of_range);
}

TEST(BitFieldTests, StreamRoundTrip) {
    const char* text = "01110101010011000010010101000010101111";
    std::istringstream input(text);
    BitField field;
    ASSERT_TRUE(input >> field);

    std::ostringstream output;
    output << field;
    EXPECT_EQ(output.str(), text);
}

TEST(BitFieldTests, Intersection) {
    BitField left(5), right(5);
    left.set(0);
    left.set(2);
    right.set(2);
    right.set(3);

    const BitField intersection = left & right;
    EXPECT_TRUE(intersection.get(2));
    EXPECT_FALSE(intersection.get(0));
}

TEST(BitFieldTests, Union) {
    BitField left(5), right(5);
    left.set(0);
    left.set(2);
    right.set(2);
    right.set(3);

    const BitField combined = left | right;
    EXPECT_TRUE(combined.get(0));
    EXPECT_TRUE(combined.get(3));
}

TEST(BitFieldTests, Complement) {
    BitField field(5);
    field.set(0);
    field.set(2);

    const BitField complement = ~field;
    EXPECT_TRUE(complement.get(1));
    EXPECT_FALSE(complement.get(0));
}

TEST(BitFieldTests, CopyConstructor) {
    BitField field(5);
    field.set(0);
    field.set(2);

    const BitField copy = field;
    EXPECT_EQ(copy, field);
}

TEST(BitFieldTests, MoveConstructor) {
    BitField field(5);
    field.set(0);
    field.set(2);

    BitField copy = field;
    const BitField moved = std::move(copy);
    EXPECT_EQ(moved, field);
}

TEST(BitFieldTests, CopyAssignment) {
    BitField field(5);
    field.set(0);
    field.set(2);

    BitField assigned;
    assigned = field;
    EXPECT_EQ(assigned, field);
}

TEST(BitFieldTests, RejectsDifferentSizes) {
    BitField field(5);
    EXPECT_THROW(field |= BitField(6), std::invalid_argument);
}
