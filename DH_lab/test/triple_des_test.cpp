#include "triple_des.hpp"
#include "constants.hpp"
#include "test_utils.hpp"
#include <gtest/gtest.h>

namespace {
const Bytes key128{0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF,
                   0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};
const Bytes plain{0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
}

TEST(TripleDesTest, KnownVectorTwoKeys) {
    TripleDES cipher;
    cipher.setKey(key128);
    const Bytes expected{0x1A, 0x4D, 0x67, 0x2D, 0xCA, 0x6C, 0xB3, 0x35};
    EXPECT_EQ(cipher.encrypt(plain), expected);
    EXPECT_EQ(cipher.decrypt(expected), plain);
}

TEST(TripleDesTest, KnownVectorThreeKeys) {
    TripleDES cipher;
    Bytes key = key128;
    const Bytes third{0x89, 0xAB, 0xCD, 0xEF, 0x01, 0x23, 0x45, 0x67};
    key.insert(key.end(), third.begin(), third.end());
    cipher.setKey(key);
    const Bytes expected{0x69, 0x17, 0x47, 0xFD, 0x88, 0xB6, 0xD2, 0x28};
    EXPECT_EQ(cipher.encrypt(plain), expected);
    EXPECT_EQ(cipher.decrypt(expected), plain);
}

TEST(TripleDesTest, TwoKeysEqualThreeKeysWithRepeatedFirst) {
    TripleDES twoKeys;
    TripleDES threeKeys;
    Bytes key = key128;
    key.insert(key.end(), key128.begin(), key128.begin() + 8);
    twoKeys.setKey(key128);
    threeKeys.setKey(key);
    EXPECT_EQ(twoKeys.encrypt(plain), threeKeys.encrypt(plain));
}

TEST(TripleDesTest, EqualKeysReduceToDES) {
    DES des;
    TripleDES triple;
    const Bytes key{0x13, 0x34, 0x57, 0x79, 0x9B, 0xBC, 0xDF, 0xF1};
    Bytes tripleKey;
    for (int i = 0; i < 3; ++i) {
        tripleKey.insert(tripleKey.end(), key.begin(), key.end());
    }
    des.setKey(key);
    triple.setKey(tripleKey);
    EXPECT_EQ(triple.encrypt(plain), des.encrypt(plain));
    EXPECT_EQ(triple.decrypt(des.encrypt(plain)), plain);
}

TEST(TripleDesTest, InvalidSizesAndUnsetKey) {
    TripleDES cipher;
    EXPECT_THROW(cipher.encrypt(plain), std::invalid_argument);
    for (size_t size : {0, 8, 15, 17, 23, 25, 32}) {
        EXPECT_THROW(cipher.setKey(Bytes(size, 1)), std::invalid_argument);
    }
    cipher.setKey(key128);
    EXPECT_EQ(cipher.blockSize(), constants::DES_BLOCK_SIZE);
    EXPECT_THROW(cipher.encrypt(Bytes(7, 1)), std::invalid_argument);
    EXPECT_THROW(cipher.decrypt(Bytes(9, 1)), std::invalid_argument);
}

TEST(TripleDesTest, RandomBlocksAndClone) {
    std::mt19937 generator(42);
    for (size_t length : {16, 24}) {
        TripleDES cipher;
        cipher.setKey(randomBytes(length, generator));
        auto copy = cipher.clone();
        for (int i = 0; i < 100; ++i) {
            const Bytes block = randomBytes(8, generator);
            const Bytes encrypted = cipher.encrypt(block);
            EXPECT_EQ(cipher.decrypt(encrypted), block);
            EXPECT_EQ(copy->encrypt(block), encrypted);
        }
    }
}
