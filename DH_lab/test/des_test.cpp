#include "des.hpp"
#include "constants.hpp"
#include "bit_utils.hpp"
#include <gtest/gtest.h>

namespace {
const Bytes key{0x13, 0x34, 0x57, 0x79, 0x9B, 0xBC, 0xDF, 0xF1};
}

TEST(DesTest, PC1) {
    const Bytes expected{0xF0, 0xCC, 0xAA, 0xF5, 0x56, 0x67, 0x8F};
    EXPECT_EQ(permute(key, tables::PC1), expected);
}

TEST(DesTest, RoundKeys) {
    const Keys keys = DESKeyExpansion().expand(key);
    ASSERT_EQ(keys.size(), constants::DES_ROUNDS_COUNT);
    for (const auto& roundKey : keys) {
        EXPECT_EQ(roundKey.size(), 6u);
    }
    const Bytes first{0x1B, 0x02, 0xEF, 0xFC, 0x70, 0x72};
    const Bytes last{0xCB, 0x3D, 0x8B, 0x0E, 0x17, 0xF5};
    EXPECT_EQ(keys.front(), first);
    EXPECT_EQ(keys.back(), last);
}

TEST(DesTest, ParityBits) {
    Bytes changed = key;
    for (auto& byte : changed) {
        byte ^= 1;
    }
    EXPECT_EQ(DESKeyExpansion().expand(changed), DESKeyExpansion().expand(key));
}

TEST(DesTest, KnownVector) {
    const Bytes plain{0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
    const Bytes expected{0x85, 0xE8, 0x13, 0x54, 0x0F, 0x0A, 0xB4, 0x05};
    DES des;
    des.setKey(key);
    EXPECT_EQ(des.encrypt(plain), expected);
    EXPECT_EQ(des.decrypt(expected), plain);
}
