#pragma once

#include "types.hpp"

enum class BitOrder { MSB, LSB };
Bytes permute(const Bytes&, const std::vector<int>&, BitOrder = BitOrder::MSB, int = 1);
Bytes xorBytes(const Bytes&, const Bytes&);
