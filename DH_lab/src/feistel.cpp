#include "feistel.hpp"
#include "bit_utils.hpp"
#include <stdexcept>
#include <utility>

FeistelNetwork::FeistelNetwork(std::shared_ptr<const IKeyExpansion> e,
                               std::shared_ptr<const IRoundFunction> f, size_t n)
    : expansion(e), round(f), size(n) {
    if (!e || !f || !n || n % 2) {
        throw std::invalid_argument("Feistel parameters");
    }
}

void FeistelNetwork::setKey(const Bytes& k) {
    keys = expansion->expand(k);
}

Bytes FeistelNetwork::run(const Bytes& b, bool reverse) const {
    if (b.size() != size || keys.empty()) {
        throw std::invalid_argument("Block or key");
    }

    Bytes l(b.begin(), b.begin() + size / 2);
    Bytes r(b.begin() + size / 2, b.end());

    for (size_t i = 0; i < keys.size(); ++i) {
        size_t keyIndex = reverse ? keys.size() - 1 - i : i;
        Bytes next = xorBytes(l, round->transform(r, keys[keyIndex]));
        l = std::move(r);
        r = std::move(next);
    }
    r.insert(r.end(), l.begin(), l.end());
    return r;
}

Bytes FeistelNetwork::encrypt(const Bytes& b) const {
    return run(b, false);
}

Bytes FeistelNetwork::decrypt(const Bytes& b) const {
    return run(b, true);
}

std::unique_ptr<ISymmetricCipher> FeistelNetwork::clone() const {
    return std::make_unique<FeistelNetwork>(*this);
}
