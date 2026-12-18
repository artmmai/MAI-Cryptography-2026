#include "des.hpp"
#include "bit_utils.hpp"
#include "constants.hpp"
#include <stdexcept>

namespace {
uint64_t number(const Bytes& b) {
    uint64_t x = 0;
    for (auto v : b) {
        x = (x << 8) | v;
    }
    return x;
}

Bytes bytes(uint64_t x, size_t n) {
    Bytes b(n);
    while (n) {
        b[--n] = x & 255;
        x >>= 8;
    }
    return b;
}
} // namespace

Keys DESKeyExpansion::expand(const Bytes& key) const {
    if (key.size() != constants::DES_MASTER_KEY_SIZE) {
        throw std::invalid_argument("DES key: 8 bytes");
    }

    uint64_t v = number(permute(key, tables::PC1));
    uint32_t c = v >> 28;
    uint32_t d = v & 0x0fffffff;
    Keys keys;
    
    keys.reserve(constants::DES_ROUNDS_COUNT);
    for (int s : tables::SHIFTS) {
        c = ((c << s) | (c >> (28 - s))) & 0xfffffff;
        d = ((d << s) | (d >> (28 - s))) & 0xfffffff;
        keys.push_back(permute(bytes((uint64_t(c) << 28) | d, 7), tables::PC2));
    }
    return keys;
}

Bytes DESRoundFunction::transform(const Bytes& b, const Bytes& key) const {
    uint64_t v = number(xorBytes(permute(b, tables::E), key));
    uint32_t out = 0;
    for (int i = 0; i < 8; ++i) {
        int x = (v >> (42 - 6 * i)) & 63;
        int row = ((x & 32) >> 4) | (x & 1);
        int col = (x >> 1) & 15;
        out = (out << 4) | tables::S[i][row * 16 + col];
    }
    return permute(bytes(out, 4), tables::P);
}

DES::DES()
    : FeistelNetwork(std::make_shared<DESKeyExpansion>(), std::make_shared<DESRoundFunction>(),
                     constants::DES_BLOCK_SIZE) {
}

Bytes DES::encrypt(const Bytes& b) const {
    if (b.size() != constants::DES_BLOCK_SIZE) {
        throw std::invalid_argument("DES block");
    }
    return permute(run(permute(b, tables::IP), false), tables::FP);
}

Bytes DES::decrypt(const Bytes& b) const {
    if (b.size() != constants::DES_BLOCK_SIZE) {
        throw std::invalid_argument("DES block");
    }
    return permute(run(permute(b, tables::IP), true), tables::FP);
}

std::unique_ptr<ISymmetricCipher> DES::clone() const {
    return std::make_unique<DES>(*this);
}
