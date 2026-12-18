#pragma once

#include "des.hpp"

class TripleDES : public ISymmetricCipher {
private:
    DES first;
    DES second;
    DES third;

public:
    void setKey(const Bytes& key) override;
    Bytes encrypt(const Bytes& block) const override;
    Bytes decrypt(const Bytes& block) const override;
    size_t blockSize() const override;
    std::unique_ptr<ISymmetricCipher> clone() const override;
};
