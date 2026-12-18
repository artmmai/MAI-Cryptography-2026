#include "deal.hpp"
#include "des.hpp"
#include "test_utils.hpp"
#include <gtest/gtest.h>

TEST(DealTest, KeyExpansionAndBlockRoundtrip) {
    std::mt19937 generator(42);
    for (size_t length : {16, 24, 32}) {
        SCOPED_TRACE(length);
        const Bytes key = randomBytes(length, generator);
        const Keys keys = DEALKeyExpansion().expand(key);
        EXPECT_EQ(keys.size(), length == 32 ? 8u : 6u);
        for (const auto& roundKey : keys) {
            EXPECT_EQ(roundKey.size(), 8u);
        }
        DEAL deal;
        deal.setKey(key);
        const Bytes plain = randomBytes(16, generator);
        EXPECT_EQ(deal.decrypt(deal.encrypt(plain)), plain);
    }
}

TEST(DealTest, DesAdapter) {
    const Bytes key(8, 0x35);
    const Bytes block(8, 0xA7);
    DES des;
    des.setKey(key);
    EXPECT_EQ(DESAdapter().transform(block, key), des.encrypt(block));
}
