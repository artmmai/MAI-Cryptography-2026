#include "context.hpp"
#include "des.hpp"
#include "deal.hpp"
#include "triple_des.hpp"
#include "test_utils.hpp"
#include <gtest/gtest.h>

namespace {
void testCipherMode(const ISymmetricCipher& cipher, size_t length, Mode mode) {
    std::mt19937 generator(42);
    const Bytes key = randomBytes(length, generator);
    const size_t n = cipher.blockSize();
    const Bytes iv(n, 3);
    for (auto padding : {Padding::Zeros, Padding::ANSI_X923, Padding::PKCS7, Padding::ISO10126}) {
        CryptoContext ctx(cipher, key, mode, padding, iv);
        for (size_t size : {size_t(0), size_t(1), n - 1, n, n + 1, 3 * n + 2, 40 * n + 1}) {
            SCOPED_TRACE(::testing::Message() << "key bytes=" << length
                << ", padding=" << static_cast<int>(padding) << ", data bytes=" << size);
            Bytes plain = randomBytes(size, generator);
            if (!plain.empty()) {
                plain.back() = 7;
            }
            Bytes encrypted, decrypted;
            ctx.encrypt(plain, encrypted).get();
            ctx.decrypt(encrypted, decrypted).get();
            EXPECT_EQ(decrypted, plain);
        }
        const Bytes zero{0};
        Bytes encrypted, decrypted;
        ctx.encrypt(zero, encrypted).get();
        ctx.decrypt(encrypted, decrypted).get();
        EXPECT_EQ(decrypted, zero) << "key bytes=" << length << ", padding=" << static_cast<int>(padding);
    }
}

void testMode(Mode mode) {
    DES des;
    DEAL deal;
    TripleDES triple;
    testCipherMode(des, 8, mode);
    for (size_t length : {16, 24, 32}) {
        testCipherMode(deal, length, mode);
    }
    for (size_t length : {16, 24}) {
        SCOPED_TRACE("TripleDES");
        testCipherMode(triple, length, mode);
    }
}
}

TEST(ModeTest, ECB) {
    testMode(Mode::ECB);
}

TEST(ModeTest, CBC) {
    testMode(Mode::CBC);
}

TEST(ModeTest, PCBC) {
    testMode(Mode::PCBC);
}

TEST(ModeTest, CFB) {
    testMode(Mode::CFB);
}

TEST(ModeTest, OFB) {
    testMode(Mode::OFB);
}

TEST(ModeTest, CTR) {
    testMode(Mode::CTR);
}

TEST(ModeTest, RandomDelta) {
    testMode(Mode::RandomDelta);
}
