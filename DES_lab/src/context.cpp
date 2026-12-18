#include "context.hpp"
#include "bit_utils.hpp"
#include "constants.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <random>
#include <thread>
#include <filesystem>

namespace {
Bytes readBlock(std::istream& in, size_t n) {
    Bytes b(n);

    in.read(reinterpret_cast<char*>(b.data()), n);
    if (in.bad() || (!in.eof() && in.fail())) {
        throw std::runtime_error("Read error");
    }

    b.resize(in.gcount());
    return b;
}


void writeBlock(std::ostream& out, const Bytes& b) {
    if (!b.empty()) {
        out.write(reinterpret_cast<const char*>(b.data()), b.size());
    }
    if (!out) {
        throw std::runtime_error("Write error");
    }
}


void add(Bytes& a, const Bytes& b) {
    unsigned carry = 0;
    for (size_t i = a.size(); i > 0; --i) {
        unsigned v = a[i - 1] + b[i - 1] + carry;
        a[i - 1] = v & 255;
        carry = v >> 8;
    }
}

} // namespace


CryptoContext::CryptoContext(const ISymmetricCipher& c, const Bytes& key, Mode m, Padding p,
                             Bytes v, std::vector<Bytes> args) : mode(m), padding(p), iv(std::move(v)) {
    
    auto copy = c.clone();
    copy->setKey(key);
    cipher = std::move(copy);
    size_t n = c.blockSize();
    
    if (mode != Mode::ECB && mode != Mode::RandomDelta && iv.size() != n) {
        throw std::invalid_argument("IV size");
    }
    
    if (mode == Mode::RandomDelta) {
        if (!iv.empty() && iv.size() != n) {
            throw std::invalid_argument("IV size");
        }
    
        if (args.size() > 1 || (!args.empty() && args[0].size() != n)) {
            throw std::invalid_argument("Delta size");
        }
    
        if (!args.empty()) {
            delta = args[0];
            if (std::all_of(delta.begin(), delta.end(), [](auto x) { return x == 0; })) {
                throw std::invalid_argument("Zero delta");
            }
        }
    
    } else if (!args.empty()) {
        throw std::invalid_argument("Unexpected mode arguments");
    }
}

void CryptoContext::process(std::istream& in, std::ostream& out, bool dec) const {
    const size_t n = cipher->blockSize();
    Bytes state = iv;
    Bytes step(n, 0);
    Bytes pending;
    step.back() = 1;
    bool rd = mode == Mode::RandomDelta;

    if (rd) {
        if (dec) {
            auto h = readBlock(in, n);
            if (h.empty()) {
                if (padding == Padding::Zeros) {
                    return;
                }
                throw std::runtime_error("Missing header");
            }

            if (h.size() != n) {
                throw std::runtime_error("Truncated header");
            }
            state = cipher->decrypt(h);

        } else if (state.empty()) {
            std::random_device r;
            state.resize(n);
            for (auto& x : state) {
                x = r() & 255;
            }
            state.back() |= 1;
        }

        step = delta;
        if (step.empty()) {
            step.assign(n, 0);
            std::copy(state.end() - n / 2, state.end(), step.end() - n / 2);
        }

        if (std::all_of(step.begin(), step.end(), [](auto x) { return x == 0; })) {
            throw std::invalid_argument("Zero delta");
        }
    }
    bool done = false;
    bool any = false;
    const size_t workers = std::min(constants::MAX_WORKERS, std::max(1u, std::thread::hardware_concurrency()));
    const bool parallel = mode == Mode::ECB || mode == Mode::CTR || rd ||
                          (dec && (mode == Mode::CBC || mode == Mode::CFB));

    while (!done) {
        std::vector<Bytes> blocks;

        for (size_t i = 0; i < (constants::BUFFER_SIZE / n) && !done; ++i) {
            Bytes b = readBlock(in, n);
            if (b.size() != n) {
                done = true;

                if (dec) {
                    if (!b.empty()) {
                        throw std::runtime_error("Truncated ciphertext");
                    }

                } else {
                    b = pad(std::move(b), n, padding);
                    if (!b.empty()) {
                        blocks.push_back(std::move(b));
                    }
                }

            } else {
                blocks.push_back(std::move(b));
            }
        }

        if (blocks.empty()) {
            continue;
        }

        if (rd && !dec && !any) {
            writeBlock(out, cipher->encrypt(state));
        }

        any = true;
        std::vector<Bytes> result(blocks.size());
        if (parallel) {
            std::vector<Bytes> states(blocks.size());
            for (size_t i = 0; i < blocks.size(); ++i) {
                states[i] = state;
                if (mode == Mode::CTR || rd) {
                    add(state, step);

                } else if (mode == Mode::CBC || mode == Mode::CFB) {
                    state = blocks[i];
                }
            }

            auto work = [&](size_t from, size_t to) {
                for (size_t i = from; i < to; ++i) {
                    const auto& b = blocks[i];
                    const auto& s = states[i];
                    switch (mode) {
                    case Mode::ECB:
                        result[i] = dec ? cipher->decrypt(b) : cipher->encrypt(b);
                        break;
                    case Mode::CTR:
                    case Mode::CFB:
                        result[i] = xorBytes(b, cipher->encrypt(s));
                        break;
                    case Mode::CBC:
                        result[i] = xorBytes(cipher->decrypt(b), s);
                        break;
                    case Mode::RandomDelta:
                        result[i] =
                            dec ? xorBytes(cipher->decrypt(b), s) : cipher->encrypt(xorBytes(b, s));
                        break;
                    default:
                        break;
                    }
                }
            };
            if (blocks.size() < constants::PARALLEL_THRESHOLD || workers == 1) {
                work(0, blocks.size());
            } else {
                std::vector<std::future<void>> jobs;
                for (size_t t = 0; t < workers; ++t) {
                    jobs.push_back(std::async(std::launch::async, work, t * blocks.size() / workers,
                                              (t + 1) * blocks.size() / workers));
                }
                for (auto& j : jobs) {
                    j.get();
                }
            }
        } else {
            for (size_t i = 0; i < blocks.size(); ++i) {
                const auto& b = blocks[i];
                Bytes r;
                switch (mode) {
                case Mode::CBC:
                    r = cipher->encrypt(xorBytes(b, state));
                    state = r;
                    break;
                case Mode::PCBC:
                    r = dec ? xorBytes(cipher->decrypt(b), state)
                            : cipher->encrypt(xorBytes(b, state));
                    state = xorBytes(b, r);
                    break;
                case Mode::CFB:
                    r = xorBytes(b, cipher->encrypt(state));
                    state = r;
                    break;
                case Mode::OFB:
                    state = cipher->encrypt(state);
                    r = xorBytes(b, state);
                    break;
                default:
                    throw std::logic_error("Mode");
                }
                result[i] = std::move(r);
            }
        }
        for (auto& b : result) {
            if (dec) {
                if (!pending.empty()) {
                    writeBlock(out, pending);
                }
                pending = std::move(b);
            } else {
                writeBlock(out, b);
            }
        }
    }

    if (dec) {
        if (!any) {
            if (rd || padding != Padding::Zeros) {
                throw std::runtime_error("Missing ciphertext block");
            }

        } else {
            writeBlock(out, unpad(std::move(pending), padding));
        }
    }
}


void CryptoContext::file(const std::string& a, const std::string& b, bool dec) const {
    namespace fs = std::filesystem;
    if (fs::exists(b) && fs::equivalent(a, b)) {
        throw std::invalid_argument("Input equals output");
    }
    std::ifstream in(a, std::ios::binary);
    if (!in) {
        throw std::runtime_error("Cannot open input");
    }
    std::ofstream out(b, std::ios::binary | std::ios::trunc);
    if (!out) {
        throw std::runtime_error("Cannot open output");
    }
    process(in, out, dec);
    out.close();
    if (!out) {
        throw std::runtime_error("Close error");
    }
}


std::future<void> CryptoContext::encrypt(const Bytes& b, Bytes& out) const {
    return std::async(std::launch::async, [self = *this, b, &out] {
        std::istringstream in(std::string(b.begin(), b.end()), std::ios::binary);
        std::ostringstream s(std::ios::binary);
        self.process(in, s, false);
        auto v = s.str();
        out.assign(v.begin(), v.end());
    });
}


std::future<void> CryptoContext::decrypt(const Bytes& b, Bytes& out) const {
    return std::async(std::launch::async, [self = *this, b, &out] {
        std::istringstream in(std::string(b.begin(), b.end()), std::ios::binary);
        std::ostringstream s(std::ios::binary);
        self.process(in, s, true);
        auto v = s.str();
        out.assign(v.begin(), v.end());
    });
}


std::future<void> CryptoContext::encrypt(const std::string& a, const std::string& b) const {
    return std::async(std::launch::async, [self = *this, a, b] { self.file(a, b, false); });
}


std::future<void> CryptoContext::decrypt(const std::string& a, const std::string& b) const {
    return std::async(std::launch::async, [self = *this, a, b] { self.file(a, b, true); });
}
