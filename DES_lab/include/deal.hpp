#pragma once

#include "feistel.hpp"

class DEALKeyExpansion : public IKeyExpansion {
public:
    Keys expand(const Bytes&) const override;
};
class DESAdapter : public IRoundFunction {
public:
    Bytes transform(const Bytes&, const Bytes&) const override;
};
class DEAL : public FeistelNetwork {
public:
    DEAL();
    Bytes encrypt(const Bytes&) const override;
    Bytes decrypt(const Bytes&) const override;
    std::unique_ptr<ISymmetricCipher> clone() const override;
};