#include "context.hpp"
#include "constants.hpp"
#include "des.hpp"
#include "deal.hpp"
#include "triple_des.hpp"
#include "bit_utils.hpp"
#include "test_utils.hpp"
#include <gtest/gtest.h>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <random>
#include <stdexcept>

namespace {
Bytes tripleFileKey() {
    return {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF,
            0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10,
            0x89, 0xAB, 0xCD, 0xEF, 0x01, 0x23, 0x45, 0x67};
}
}

TEST(FileTest, ZeroAndEmpty) {
    DES des;
    DEAL deal;
    TripleDES triple;
    const Bytes dk = {0x13, 0x34, 0x57, 0x79, 0x9b, 0xbc, 0xdf, 0xf1};
    namespace fs = std::filesystem;
    fs::create_directories("test_output");
    auto path = std::string("test_output/");
    {
        std::ofstream f(path + "zero.bin", std::ios::binary);
        f.put(0);
    }
    
    {
        std::ofstream f(path + "empty.bin", std::ios::binary);
    }
    for (const ISymmetricCipher* cipher : std::vector<const ISymmetricCipher*>{&des, &deal, &triple}) {
        Bytes key = cipher == &des ? dk : (cipher == &triple ? tripleFileKey() : Bytes(16, 5));
        CryptoContext z(*cipher, key, Mode::ECB, Padding::Zeros);
        for (auto name : {"zero", "empty"}) {
            std::string a = path + name;
            z.encrypt(a + ".bin", a + ".enc").get();
            z.decrypt(a + ".enc", a + ".dec").get();
            EXPECT_EQ(fs::file_size(a + ".enc"), std::string(name) == "zero" ? cipher->blockSize() : 0);
            EXPECT_EQ(fs::file_size(a + ".dec"), fs::file_size(a + ".bin"));
            EXPECT_TRUE(compareFiles(a + ".bin", a + ".dec"));
        }
    }
}

TEST(FileTest, MultipleBuffers) {
    DES des;
    DEAL deal;
    TripleDES triple;
    std::mt19937 gen(42);
    const Bytes dk{0x13, 0x34, 0x57, 0x79, 0x9B, 0xBC, 0xDF, 0xF1};
    std::filesystem::create_directories("test_output");
    const std::string path = "test_output/";
    {
        std::ofstream f(path + "large.bin", std::ios::binary);
        for (size_t i = 0; i < 2 * constants::BUFFER_SIZE + 17; ++i) {
            f.put(char(gen() & 255));
        }
    }
    for (const ISymmetricCipher* c : std::vector<const ISymmetricCipher*>{&des, &deal, &triple}) {
        for (auto m : {Mode::ECB, Mode::CBC, Mode::PCBC, Mode::CFB, Mode::OFB, Mode::CTR,
                       Mode::RandomDelta}) {
            CryptoContext ctx(*c, c == &des ? dk : (c == &triple ? tripleFileKey() : Bytes(16, 5)), m, Padding::PKCS7,
                              Bytes(c->blockSize(), 3));
            ctx.encrypt(path + "large.bin", path + "large.enc").get();
            ctx.decrypt(path + "large.enc", path + "large.dec").get();
            EXPECT_TRUE(compareFiles(path + "large.bin", path + "large.dec")) << "block size=" << c->blockSize() << ", mode=" << static_cast<int>(m);
        }
    }
}

TEST(FileTest, BufferBoundaries) {
    DES des;
    DEAL deal;
    TripleDES triple;
    const std::string path = "test_output/";
    std::filesystem::create_directories(path);

    for (const ISymmetricCipher* cipher :
         std::vector<const ISymmetricCipher*>{&des, &deal, &triple}) {
        const size_t block = cipher->blockSize();
        CryptoContext ctx(*cipher, cipher == &triple ? tripleFileKey() : Bytes(block, 5), Mode::CBC,
                          Padding::PKCS7, Bytes(block, 3));

        for (size_t size : {constants::BUFFER_SIZE - 1,
                            constants::BUFFER_SIZE,
                            constants::BUFFER_SIZE + 1}) {
            SCOPED_TRACE(::testing::Message() << "block=" << block
                         << ", file size=" << size);
            {
                std::ofstream file(path + "boundary.bin", std::ios::binary);
                ASSERT_TRUE(file.is_open());
                for (size_t i = 0; i < size; ++i) {
                    file.put(static_cast<char>(i % 256));
                }
                ASSERT_TRUE(file.good());
            }
            ctx.encrypt(path + "boundary.bin", path + "boundary.enc").get();
            EXPECT_EQ(std::filesystem::file_size(path + "boundary.enc"),
                      (size / block + 1) * block);
            ctx.decrypt(path + "boundary.enc", path + "boundary.dec").get();
            EXPECT_TRUE(compareFiles(path + "boundary.bin", path + "boundary.dec"));
        }
    }
}

TEST(FileTest, TripleDesAllPaddings) {
    TripleDES cipher;
    const std::string path = "test_output/";
    std::filesystem::create_directories(path);
    std::mt19937 generator(42);
    for (size_t keySize : {16, 24}) {
        const Bytes key = randomBytes(keySize, generator);

        for (Mode mode : {Mode::ECB, Mode::CBC, Mode::PCBC, Mode::CFB,
                          Mode::OFB, Mode::CTR, Mode::RandomDelta}) {

            for (Padding padding : {Padding::Zeros, Padding::ANSI_X923,
                                    Padding::PKCS7, Padding::ISO10126}) {
                SCOPED_TRACE(::testing::Message() << "key=" << keySize
                    << ", mode=" << static_cast<int>(mode)
                    << ", padding=" << static_cast<int>(padding));
                Bytes data = randomBytes(321, generator);
                if (padding == Padding::Zeros) {
                    data.back() = 0xA7;
                } else {
                    data.back() = 0;
                }
                {
                    std::ofstream file(path + "triple.bin", std::ios::binary);
                    file.write(reinterpret_cast<const char*>(data.data()), data.size());
                    ASSERT_TRUE(file.good());
                }
                CryptoContext ctx(cipher, key, mode, padding, Bytes(8, 3));
                ctx.encrypt(path + "triple.bin", path + "triple.enc").get();
                ctx.decrypt(path + "triple.enc", path + "triple.dec").get();
                EXPECT_TRUE(compareFiles(path + "triple.bin", path + "triple.dec"));
            }
        }
    }
}
