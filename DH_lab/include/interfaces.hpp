#pragma once

#include "types.hpp"
#include <memory>

class IKeyExpansion {
public:
    virtual ~IKeyExpansion() = default;
    virtual Keys expand(const Bytes&) const = 0;
};


class IRoundFunction {
public:
    virtual ~IRoundFunction() = default;
    virtual Bytes transform(const Bytes&, const Bytes&) const = 0;
};


class ISymmetricCipher {
public:
    virtual ~ISymmetricCipher() = default;
    virtual void setKey(const Bytes&) = 0;
    virtual Bytes encrypt(const Bytes&) const = 0;
    virtual Bytes decrypt(const Bytes&) const = 0;
    virtual size_t blockSize() const = 0;
    virtual std::unique_ptr<ISymmetricCipher> clone() const = 0;
};
