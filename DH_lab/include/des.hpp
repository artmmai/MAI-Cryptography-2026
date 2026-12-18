#pragma once

#include "feistel.hpp"

class DESKeyExpansion : public IKeyExpansion {
public:
    Keys expand(const Bytes&) const override;
};


class DESRoundFunction : public IRoundFunction {
public:
    Bytes transform(const Bytes&, const Bytes&) const override;
};


class DES : public FeistelNetwork {
public:
    DES();
    Bytes encrypt(const Bytes&) const override;
    Bytes decrypt(const Bytes&) const override;
    std::unique_ptr<ISymmetricCipher> clone() const override;
};
