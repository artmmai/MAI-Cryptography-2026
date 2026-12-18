#pragma once

#include "interfaces.hpp"

class FeistelNetwork : public ISymmetricCipher {
    std::shared_ptr<const IKeyExpansion> expansion;
    std::shared_ptr<const IRoundFunction> round;
    Keys keys;
    size_t size;

protected:
    Bytes run(const Bytes&, bool reverse) const;

public:
    FeistelNetwork(std::shared_ptr<const IKeyExpansion>, std::shared_ptr<const IRoundFunction>,
                   size_t);
    void setKey(const Bytes&) override;
    Bytes encrypt(const Bytes&) const override;
    Bytes decrypt(const Bytes&) const override;
    size_t blockSize() const override {
        return size;
    }
    std::unique_ptr<ISymmetricCipher> clone() const override;
};
