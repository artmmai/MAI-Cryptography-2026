#include "number_theory.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <limits>
#include <numeric>
#include <stdexcept>

using namespace number_theory;

TEST(NumberTheoryTest, PrimeFactors){
    EXPECT_EQ(primeFactors(1), (std::vector<Integer>{}));
    EXPECT_EQ(primeFactors(72), (std::vector<Integer>{2, 3}));
    EXPECT_EQ(primeFactors(97), (std::vector<Integer>{97}));
    EXPECT_THROW(primeFactors(0), std::invalid_argument);
}

TEST(NumberTheoryTest, EulerPhi){
    EXPECT_EQ(eulerPhi(1), 1);
    EXPECT_EQ(eulerPhi(8), 4);
    EXPECT_EQ(eulerPhi(36), 12);
    EXPECT_EQ(eulerPhi(100000), 40000);
    EXPECT_THROW(eulerPhi(0), std::invalid_argument);
}

TEST(NumberTheoryTest, ModularExponentiation){
    EXPECT_EQ(modPow(5, 6, 23), 8);
    EXPECT_EQ(modPow(3, 13, 23), 9);
    EXPECT_EQ(modPow(5, 15, 23), 19);
    EXPECT_EQ(modPow(7, 0, 23), 1);
    EXPECT_EQ(modPow(7, 0, 1), 0);
    const Integer max = std::numeric_limits<Integer>::max();
    EXPECT_EQ(modPow(max - 1, 2, max), 1);
    EXPECT_THROW(modPow(7, 2, 0), std::invalid_argument);
}

TEST(PrimitiveRootsTest, KnownValues){
    EXPECT_EQ(primitiveRoots(2), (std::vector<Integer>{1}));
    EXPECT_EQ(primitiveRoots(4), (std::vector<Integer>{3}));
    EXPECT_EQ(primitiveRoots(7), (std::vector<Integer>{3, 5}));
    EXPECT_EQ(primitiveRoots(9), (std::vector<Integer>{2, 5}));
    EXPECT_EQ(primitiveRoots(14), (std::vector<Integer>{3, 5}));
    EXPECT_EQ(primitiveRoots(23),
              (std::vector<Integer>{5, 7, 10, 11, 14, 15, 17, 19, 20, 21}));
}

TEST(PrimitiveRootsTest, NonCyclicGroups){
    for (Integer n : {8, 12, 15, 16, 24, 100000}){
        EXPECT_FALSE(hasPrimitiveRoots(n));
        EXPECT_TRUE(primitiveRoots(n).empty());
    }

    EXPECT_THROW(primitiveRoots(0), std::invalid_argument);
    EXPECT_THROW(primitiveRoots(1), std::invalid_argument);
}

TEST(PrimitiveRootsTest, CompareWithBruteForce){
    for (Integer n = 2; n <= 200; ++n){
        SCOPED_TRACE(n);
        std::vector<Integer> expected;
        Integer phi = 0;

        for (Integer g = 1; g < n; ++g){
            if (std::gcd(g, n) == 1){
                ++phi;
            }
        }

        for (Integer g = 1; g < n; ++g){
            if (std::gcd(g, n) != 1){
                continue;
            }

            Integer value = 1;
            Integer order = 0;

            do{
                value = (value * g) % n;
                ++order;
            }
            while (value != 1);

            if (order == phi){
                expected.push_back(g);
            }
        }

        EXPECT_EQ(primitiveRoots(n), expected);
    }
}

TEST(PrimitiveRootsTest, LargePrimeAndRootCount){
    const Integer n = 99991;
    const auto roots = primitiveRoots(n);

    EXPECT_EQ(roots.size(), eulerPhi(n - 1));
    ASSERT_FALSE(roots.empty());
    EXPECT_EQ(std::adjacent_find(roots.begin(), roots.end()), roots.end());

    for (Integer g : roots){
        ASSERT_TRUE(isPrimitiveRoot(g, n));
    }
}
