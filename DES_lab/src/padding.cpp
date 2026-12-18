#include "padding.hpp"
#include <algorithm>
#include <random>
#include <stdexcept>

Bytes pad(Bytes b, size_t n, Padding p) {
    if (n == 0 || n > 255 || b.size() >= n) {
        throw std::invalid_argument("Expected an incomplete block");
    }

    size_t k = n - b.size();
    if (p == Padding::Zeros) {

        if (b.empty()) {
            return b;
        }

        b.resize(n, 0);
        return b;
    }

    b.resize(n, 0);

    if (p == Padding::PKCS7) {
        std::fill(b.end() - k, b.end(), k);
    }

    if (p == Padding::ISO10126) {
        std::random_device rnd;
        for (size_t i = n - k; i + 1 < n; ++i) {
            b[i] = rnd() & 255;
        }
    }

    b.back() = k;
    return b;
}


Bytes unpad(Bytes b, Padding p) {
    if (b.empty()) {
        if (p == Padding::Zeros) {
            return b;
        }

        throw std::runtime_error("Empty padded block");
    }

    if (p == Padding::Zeros) {
        while (!b.empty() && b.back() == 0) {
            b.pop_back();
        }

        if (b.empty()) {
            b.push_back(0);
        }

        return b;
    }

    size_t k = b.back();
    if (!k || k > b.size()) {
        throw std::runtime_error("Invalid padding length");
    }

    if (p != Padding::ISO10126) {
        for (size_t i = b.size() - k; i + 1 < b.size(); ++i) {
            if (b[i] != (p == Padding::PKCS7 ? k : 0)) {
                throw std::runtime_error("Invalid padding bytes");
            }
        }
    }
    
    b.resize(b.size() - k);
    return b;
}
