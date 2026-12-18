#include "number_theory.hpp"

#include <algorithm>
#include <numeric>
#include <stdexcept>

namespace number_theory
{
    std::vector<Integer> primeFactors(Integer n){
        if (n == 0){
            throw std::invalid_argument("Factorization of zero is undefined");
        }

        std::vector<Integer> factors;

        for (Integer p = 2; p <= n / p; ++p){
            if (n % p == 0){
                factors.push_back(p);

                while (n % p == 0){
                    n /= p;
                }
            }
        }

        if (n > 1){
            factors.push_back(n);
        }

        return factors;
    }

    Integer eulerPhi(Integer n){
        Integer result = n;

        for (Integer p : primeFactors(n)){
            result -= result / p;
        }

        return result;
    }

    Integer modPow(Integer base, Integer exponent, Integer modulus){
        if (modulus == 0){
            throw std::invalid_argument("Modulus must be positive");
        }

        if (exponent == 0){
            return 1 % modulus;
        }

        base %= modulus;
        const auto squared = static_cast<Integer>(
            (static_cast<std::uint64_t>(base) * base) % modulus);

        if (exponent % 2 == 1){
            return static_cast<Integer>(
                (static_cast<std::uint64_t>(base) *
                 modPow(squared, (exponent - 1) / 2, modulus)) % modulus);
        }
        else{
            return modPow(squared, exponent / 2, modulus);
        }
    }

    bool hasPrimitiveRoots(Integer n){
        if (n < 2){
            throw std::invalid_argument("n must be at least 2");
        }

        if (n == 2 || n == 4){
            return true;
        }

        if (n % 2 == 0){
            n /= 2;
        }

        if (n % 2 == 0){
            return false;
        }

        return primeFactors(n).size() == 1;
    }

    namespace{
        bool checkGenerator(Integer g, Integer n, Integer phi, const std::vector<Integer>& factors){
            
            if (modPow(g, phi, n) != 1){
                return false;
            }

            for (Integer p : factors){
                if (modPow(g, phi / p, n) == 1){
                    return false;
                }
            }

            return true;
        }
    }

    bool isPrimitiveRoot(Integer g, Integer n){
        if (!hasPrimitiveRoots(n) || g == 0 || g >= n){
            return false;
        }

        const Integer phi = eulerPhi(n);
        return checkGenerator(g, n, phi, primeFactors(phi));
    }

    std::vector<Integer> primitiveRoots(Integer n){
        if (!hasPrimitiveRoots(n)){
            return {};
        }

        const Integer phi = eulerPhi(n);
        const auto factors = primeFactors(phi);
        Integer g = 1;

        while (g < n && !checkGenerator(g, n, phi, factors)){
            ++g;
        }

        if (g == n){
            throw std::logic_error("Primitive root was not found");
        }

        std::vector<Integer> roots;
        roots.reserve(eulerPhi(phi));

        Integer power = 1;

        for (Integer i = 0; i < phi; ++i){
            if (std::gcd(i, phi) == 1){
                roots.push_back(power);
            }

            power = static_cast<Integer>((static_cast<std::uint64_t>(power) * g) % n);
        }

        std::sort(roots.begin(), roots.end());
        return roots;
    }
}
