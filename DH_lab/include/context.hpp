#pragma once

#include "interfaces.hpp"
#include "padding.hpp"
#include <future>
#include <string>
#include <iosfwd>

enum class Mode { ECB, CBC, PCBC, CFB, OFB, CTR, RandomDelta };
class CryptoContext {
    std::shared_ptr<const ISymmetricCipher> cipher;
    Mode mode;
    Padding padding;
    Bytes iv, delta;
    void process(std::istream&, std::ostream&, bool) const;
    void file(const std::string&, const std::string&, bool) const;

public:
    CryptoContext(const ISymmetricCipher&, const Bytes&, Mode, Padding, Bytes iv = {},
                  std::vector<Bytes> args = {});
    std::future<void> encrypt(const Bytes&, Bytes&) const;
    std::future<void> decrypt(const Bytes&, Bytes&) const;
    std::future<void> encrypt(const std::string&, const std::string&) const;
    std::future<void> decrypt(const std::string&, const std::string&) const;
};
