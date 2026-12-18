#include "context.hpp"
#include "des.hpp"
#include "triple_des.hpp"
#include "deal.hpp"
#include "bit_utils.hpp"
#include <iostream>
#include <stdexcept>
#include <map>

Bytes hex(const std::string& s) {
    if (s.size() % 2) {
        throw std::invalid_argument("Odd hex length");
    }

    Bytes b;
    for (size_t i = 0; i < s.size(); i += 2) {
        auto t = s.substr(i, 2);

        if (t.find_first_not_of("0123456789abcdefABCDEF") != std::string::npos) {
            throw std::invalid_argument("Bad hex");
        }

        b.push_back(std::stoul(t, nullptr, 16));
    }

    return b;
}


int main(int argc, char** argv) {
    try {
        if (argc < 8 || argc > 10) {
            std::cerr
                << "Usage: DES_lab DES|TripleDES|DEAL enc|dec ECB|CBC|PCBC|CFB|OFB|CTR|RandomDelta "
                   "Zeros|ANSI_X923|PKCS7|ISO10126 KEY_HEX INPUT OUTPUT [IV_HEX] [DELTA_HEX]\n";
            return 1;
        }

        std::string alg = argv[1], op = argv[2];
        DES des;
        DEAL deal;
        TripleDES tripleDes;
        const ISymmetricCipher* c = nullptr;
        if (alg == "DES") {
            c = &des;
        } else if (alg == "TripleDES") {
            c = &tripleDes;
        } else if (alg == "DEAL") {
            c = &deal;
        } else {
            throw std::invalid_argument("Algorithm");
        }

        std::map<std::string, Mode> modes = {{"ECB", Mode::ECB},
                                             {"CBC", Mode::CBC},
                                             {"PCBC", Mode::PCBC},
                                             {"CFB", Mode::CFB},
                                             {"OFB", Mode::OFB},
                                             {"CTR", Mode::CTR},
                                             {"RandomDelta", Mode::RandomDelta}};

        std::map<std::string, Padding> pads = {{"Zeros", Padding::Zeros},
                                               {"ANSI_X923", Padding::ANSI_X923},
                                               {"PKCS7", Padding::PKCS7},
                                               {"ISO10126", Padding::ISO10126}};

        CryptoContext ctx(*c, hex(argv[5]), modes.at(argv[3]), pads.at(argv[4]),
                          argc >= 9 ? hex(argv[8]) : Bytes{},
                          argc == 10 ? std::vector<Bytes>{hex(argv[9])} : std::vector<Bytes>{});

        if (op == "enc") {
            ctx.encrypt(std::string(argv[6]), std::string(argv[7])).get();
        } else if (op == "dec") {
            ctx.decrypt(std::string(argv[6]), std::string(argv[7])).get();
        } else {
            throw std::invalid_argument("Operation");
        }
        std::cout << "OK\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
