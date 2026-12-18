#pragma once

#include <cstdint>
#include <vector>

namespace number_theory
{
    using Integer = std::uint32_t;

    std::vector<Integer> primeFactors(Integer n);
    Integer eulerPhi(Integer n);
    Integer modPow(Integer base, Integer exponent, Integer modulus);
    bool hasPrimitiveRoots(Integer n);
    bool isPrimitiveRoot(Integer g, Integer n);
    std::vector<Integer> primitiveRoots(Integer n);
}
