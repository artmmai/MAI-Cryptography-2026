#include "bit_utils.hpp"
#include <gtest/gtest.h>
#include <stdexcept>

TEST(BitPermutationTest, IdentityMSB1) {
    const Bytes input{0xA7};
    const std::vector<int> rule{1, 2, 3, 4, 5, 6, 7, 8};
    EXPECT_EQ(permute(input, rule), input);
}

TEST(BitPermutationTest, ReverseMSB0) {
    const Bytes expected{0xE5};
    EXPECT_EQ(permute({0xA7}, {7, 6, 5, 4, 3, 2, 1, 0}, BitOrder::MSB, 0), expected);
}

TEST(BitPermutationTest, ReverseLSB1) {
    const Bytes expected{0xE5};
    EXPECT_EQ(permute({0xA7}, {8, 7, 6, 5, 4, 3, 2, 1}, BitOrder::LSB, 1), expected);
}

TEST(BitPermutationTest, ReverseLSB0) {
    const Bytes expected{0xE5};
    EXPECT_EQ(permute({0xA7}, {7, 6, 5, 4, 3, 2, 1, 0}, BitOrder::LSB, 0), expected);
}

TEST(BitPermutationTest, IndexDirection) {
    EXPECT_EQ(permute({0x81}, {1, 2, 3, 4}, BitOrder::MSB, 1), Bytes{0x80});
    EXPECT_EQ(permute({0x81}, {1, 2, 3, 4}, BitOrder::LSB, 1), Bytes{0x01});
    EXPECT_EQ(permute({0xA7}, {1, 2, 3, 4, 5, 6}), Bytes{0xA4});
}

TEST(BitPermutationTest, RepeatedAndCrossByteIndices) {
    const Bytes expected{0xF0, 0x80};
    EXPECT_EQ(permute({0x80, 0x01}, {1, 16, 1, 16, 2, 3, 4, 5, 16}), expected);
}

TEST(BitPermutationTest, InvalidIndices) {
    EXPECT_THROW(permute({0}, {9}), std::invalid_argument);
    EXPECT_THROW(permute({0}, {0}), std::invalid_argument);
    EXPECT_THROW(permute({0}, {8}, BitOrder::LSB, 0), std::invalid_argument);
    EXPECT_THROW(permute({0}, {1}, BitOrder::MSB, 2), std::invalid_argument);
}
