#include "padding.hpp"
#include <gtest/gtest.h>
#include <stdexcept>

namespace {
const Bytes data{0xAA, 0xBB, 0xCC};
}

TEST(PaddingTest, Zeros) {
    const Bytes expected{0xAA, 0xBB, 0xCC, 0, 0, 0, 0, 0};
    EXPECT_EQ(pad(data, 8, Padding::Zeros), expected);
    EXPECT_EQ(unpad(expected, Padding::Zeros), data);
}

TEST(PaddingTest, PKCS7) {
    const Bytes expected{0xAA, 0xBB, 0xCC, 5, 5, 5, 5, 5};
    EXPECT_EQ(pad(data, 8, Padding::PKCS7), expected);
    EXPECT_EQ(unpad(expected, Padding::PKCS7), data);
}

TEST(PaddingTest, ANSI_X923) {
    const Bytes expected{0xAA, 0xBB, 0xCC, 0, 0, 0, 0, 5};
    EXPECT_EQ(pad(data, 8, Padding::ANSI_X923), expected);
    EXPECT_EQ(unpad(expected, Padding::ANSI_X923), data);
}

TEST(PaddingTest, ISO10126) {
    const Bytes result = pad(data, 8, Padding::ISO10126);
    ASSERT_EQ(result.size(), 8u);
    EXPECT_EQ(result.back(), 5);
    EXPECT_EQ(unpad(result, Padding::ISO10126), data);
}

TEST(PaddingTest, EmptyAndZero) {
    EXPECT_TRUE(pad({}, 8, Padding::Zeros).empty());
    EXPECT_TRUE(unpad({}, Padding::Zeros).empty());
    EXPECT_EQ(unpad(Bytes(8, 0), Padding::Zeros), Bytes{0});
    EXPECT_EQ(unpad(Bytes(16, 0), Padding::Zeros), Bytes{0});
}

TEST(PaddingTest, InvalidPadding) {
    EXPECT_THROW(unpad({0xAA, 0xBB, 0xCC, 0, 0, 0, 4, 5}, Padding::PKCS7), std::runtime_error);
    EXPECT_THROW(unpad({0xAA, 0xBB, 0xCC, 0, 0, 0, 4, 5}, Padding::ANSI_X923), std::runtime_error);
    EXPECT_THROW(unpad({0}, Padding::ISO10126), std::runtime_error);
    EXPECT_THROW(unpad({9}, Padding::ISO10126), std::runtime_error);
}
