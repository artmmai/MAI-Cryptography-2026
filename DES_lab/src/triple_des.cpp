#include "triple_des.hpp"
#include "constants.hpp"
#include <stdexcept>

void TripleDES::setKey(const Bytes& key) {
    const size_t n = constants::DES_MASTER_KEY_SIZE;
    if (key.size() != constants::TRIPLE_DES_KEY_128 &&
        key.size() != constants::TRIPLE_DES_KEY_192) {
        throw std::invalid_argument("TripleDES key: 16 or 24 bytes");
    }

    Bytes k1(key.begin(), key.begin() + n);
    Bytes k2(key.begin() + n, key.begin() + 2 * n);
    Bytes k3 = k1;
    if (key.size() == constants::TRIPLE_DES_KEY_192) {
        k3.assign(key.begin() + 2 * n, key.end());
    }

    first.setKey(k1);
    second.setKey(k2);
    third.setKey(k3);
}

Bytes TripleDES::encrypt(const Bytes& block) const {
    Bytes result = first.encrypt(block);
    result = second.decrypt(result);
    return third.encrypt(result);
}

Bytes TripleDES::decrypt(const Bytes& block) const {
    Bytes result = third.decrypt(block);
    result = second.encrypt(result);
    return first.decrypt(result);
}

size_t TripleDES::blockSize() const {
    return constants::DES_BLOCK_SIZE;
}

std::unique_ptr<ISymmetricCipher> TripleDES::clone() const {
    return std::make_unique<TripleDES>(*this);
}
