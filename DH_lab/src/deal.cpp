#include "deal.hpp"
#include "des.hpp"
#include "bit_utils.hpp"
#include "constants.hpp"
#include <stdexcept>
#include <algorithm>
Keys DEALKeyExpansion::expand(const Bytes& key) const {
    if (key.size() != constants::DEAL_KEY_128 && key.size() != constants::DEAL_KEY_192 &&
        key.size() != constants::DEAL_KEY_256) {
        throw std::invalid_argument("DEAL key: 16, 24 or 32 bytes");
    }
    DES des;
    des.setKey(tables::DEAL_FIXED_KEY);
    size_t s = key.size() / constants::DES_MASTER_KEY_SIZE, rounds = key.size() == constants::DEAL_KEY_256
                                                              ? constants::DEAL_ROUNDS_COUNT_256
                                                              : constants::DEAL_ROUNDS_COUNT;
    Keys keys;
    Bytes prev(constants::DES_BLOCK_SIZE, 0);
    for (size_t i = 0; i < rounds; ++i) {
        size_t j = (i % s) * constants::DES_MASTER_KEY_SIZE;
        Bytes b(key.begin() + j, key.begin() + j + constants::DES_MASTER_KEY_SIZE);
        b = xorBytes(b, prev);
        if (i >= s) {
            b[7] ^= 1u << (i - s);
        }
        prev = des.encrypt(b);
        keys.push_back(prev);
    }
    return keys;
}
Bytes DESAdapter::transform(const Bytes& b, const Bytes& k) const {
    DES des;
    des.setKey(k);
    return des.encrypt(b);
}
DEAL::DEAL()
    : FeistelNetwork(std::make_shared<DEALKeyExpansion>(), std::make_shared<DESAdapter>(),
                     constants::DEAL_BLOCK_SIZE) {
}
Bytes DEAL::encrypt(const Bytes& b) const {
    auto r = run(b, false);
    std::rotate(r.begin(), r.begin() + constants::DEAL_BLOCK_SIZE / 2, r.end());
    return r;
}
Bytes DEAL::decrypt(const Bytes& b) const {
    if (b.size() != constants::DEAL_BLOCK_SIZE) {
        throw std::invalid_argument("DEAL block");
    }
    Bytes r = b;
    std::rotate(r.begin(), r.begin() + constants::DEAL_BLOCK_SIZE / 2, r.end());
    return run(r, true);
}
std::unique_ptr<ISymmetricCipher> DEAL::clone() const {
    return std::make_unique<DEAL>(*this);
}
