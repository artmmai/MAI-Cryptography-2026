#pragma once
#include "types.hpp"
#include "constants.hpp"
#include <algorithm>
#include <fstream>
#include <random>
#include <stdexcept>
#include <string>

inline Bytes randomBytes(size_t size, std::mt19937& generator) {
    Bytes result(size);
    std::uniform_int_distribution<int> distribution(0, 255);
    for (auto& byte : result) {
        byte = static_cast<uint8_t>(distribution(generator));
    }
    return result;
}

inline bool compareFiles(const std::string& first, const std::string& second) {
    std::ifstream a(first, std::ios::binary);
    std::ifstream b(second, std::ios::binary);
    if (!a || !b) {
        return false;
    }
    Bytes x(constants::BUFFER_SIZE);
    Bytes y(constants::BUFFER_SIZE);
    while (true) {
        a.read(reinterpret_cast<char*>(x.data()), x.size());
        b.read(reinterpret_cast<char*>(y.data()), y.size());
        if (a.bad() || b.bad() || a.gcount() != b.gcount()) {
            return false;
        }
        if (!std::equal(x.begin(), x.begin() + a.gcount(), y.begin())) {
            return false;
        }
        if (a.eof() || b.eof()) {
            return a.eof() && b.eof();
        }
        if (!a || !b) {
            return false;
        }
    }
}
