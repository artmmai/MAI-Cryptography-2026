#pragma once

#include "types.hpp"

enum class Padding { Zeros, ANSI_X923, PKCS7, ISO10126 };

Bytes pad(Bytes block, size_t blockSize, Padding padding);
Bytes unpad(Bytes block, Padding padding);
