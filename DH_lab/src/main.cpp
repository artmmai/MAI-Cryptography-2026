#include "number_theory.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace
{
    using number_theory::Integer;

    Integer parseNumber(const std::string& text)
    {
        if (text.empty() || text.find_first_not_of("0123456789") != std::string::npos)
        {
            throw std::invalid_argument("Expected an integer in [2, 100000]");
        }

        const auto value = std::stoul(text);

        if (value < 2 || value > 100000)
        {
            throw std::invalid_argument("Expected an integer in [2, 100000]");
        }

        return static_cast<Integer>(value);
    }

    void printRoots(std::ostream& output, Integer n, const std::vector<Integer>& roots)
    {
        output << n << " (" << roots.size() << "):";

        for (Integer root : roots)
        {
            output << ' ' << root;
        }

        output << '\n';
    }

    void rootsRange(Integer limit, const std::string& filename)
    {
        std::ofstream file;

        if (!filename.empty())
        {
            file.open(filename);

            if (!file)
            {
                throw std::runtime_error("Cannot open output file");
            }
        }

        std::uint64_t total = 0;
        Integer moduliWithRoots = 0;

        for (Integer n = 2; n <= limit; ++n)
        {
            const auto roots = number_theory::primitiveRoots(n);
            total += roots.size();

            if (!roots.empty())
            {
                ++moduliWithRoots;
            }

            if (file.is_open())
            {
                printRoots(file, n, roots);

                if (!file)
                {
                    throw std::runtime_error("Cannot write roots file");
                }
            }
        }

        if (file.is_open())
        {
            file.close();

            if (!file)
            {
                throw std::runtime_error("Cannot finish roots file");
            }
        }

        std::cout << "Moduli checked: " << limit - 1 << '\n'
                  << "Moduli with primitive roots: " << moduliWithRoots << '\n'
                  << "Primitive roots found: " << total << '\n';

        if (!filename.empty())
        {
            std::cout << "Results: " << filename << '\n';
        }
    }

}

int main(int argc, char* argv[])
{
    try
    {
        if (argc >= 2)
        {
            const std::string command = argv[1];

            if (command == "roots" && argc == 3)
            {
                const Integer n = parseNumber(argv[2]);
                printRoots(std::cout, n, number_theory::primitiveRoots(n));
                return 0;
            }

            if (command == "roots-range" && (argc == 3 || argc == 4))
            {
                rootsRange(parseNumber(argv[2]), argc == 4 ? argv[3] : "");
                return 0;
            }
        }

        std::cerr << "Usage:\n"
                  << "  DH_lab roots <n>\n"
                  << "  DH_lab roots-range <limit> [output-file]\n";
        return 1;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
