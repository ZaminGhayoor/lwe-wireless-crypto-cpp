#include "QPSK.hpp"

#include <cmath>

std::vector<Complex> qpskModulate(const std::vector<int>& bits) {
    std::vector<int> padded_bits = bits;

    if (padded_bits.size() % 2 != 0) {
        padded_bits.push_back(0);
    }

    std::vector<Complex> symbols;
    symbols.reserve(padded_bits.size() / 2);

    const double scale = 1.0 / std::sqrt(2.0);

    for (std::size_t i = 0; i < padded_bits.size(); i += 2) {
        int b1 = padded_bits[i];
        int b2 = padded_bits[i + 1];

        double real = (b1 == 0) ? 1.0 : -1.0;
        double imag = (b2 == 0) ? 1.0 : -1.0;

        symbols.emplace_back(real * scale, imag * scale);
    }

    return symbols;
}

std::vector<int> qpskDemodulate(const std::vector<Complex>& symbols) {
    std::vector<int> bits;
    bits.reserve(symbols.size() * 2);

    for (const auto& z : symbols) {
        bits.push_back(z.real() >= 0.0 ? 0 : 1);
        bits.push_back(z.imag() >= 0.0 ? 0 : 1);
    }

    return bits;
}
