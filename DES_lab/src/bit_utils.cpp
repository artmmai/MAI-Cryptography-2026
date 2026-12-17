#include "bit_utils.hpp"
#include <stdexcept>

Bytes permute(const Bytes& input, const std::vector<int>& rule, BitOrder order, int base) {
    if (base != 0 && base != 1) {
        throw std::invalid_argument("Bit index base");
    }
    
    Bytes result((rule.size() + 7) / 8, 0);
    for (size_t i = 0; i < rule.size(); ++i) {
        int p = rule[i] - base;
        if (p < 0 || size_t(p) >= input.size() * 8) {
            throw std::invalid_argument("P-box index");
        }
        int shift = order == BitOrder::MSB ? 7 - p % 8 : p % 8;
        int out = order == BitOrder::MSB ? 7 - i % 8 : i % 8;
        result[i / 8] |= ((input[p / 8] >> shift) & 1) << out;
    }
    
    return result;
}

Bytes xorBytes(const Bytes& a, const Bytes& b) {
    if (a.size() != b.size()) {
        throw std::invalid_argument("XOR size");
    }

    Bytes r = a;
    for (size_t i = 0; i < a.size(); ++i) {
        r[i] ^= b[i];
    }

    return r;
}
