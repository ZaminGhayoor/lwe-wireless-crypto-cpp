#include "Utils.hpp"

#include <algorithm>
#include <fstream>
#include <stdexcept>

int bitsNeeded(int q) {
    if (q <= 1) {
        throw std::invalid_argument("q must be greater than 1.");
    }

    int width = 0;
    int value = 1;

    while (value < q) {
        value <<= 1;
        ++width;
    }

    return width;
}

std::vector<int> intToBits(int value, int width) {
    std::vector<int> bits(width, 0);

    for (int i = width - 1; i >= 0; --i) {
        bits[width - 1 - i] = (value >> i) & 1;
    }

    return bits;
}

int bitsToInt(const std::vector<int>& bits) {
    int value = 0;

    for (int bit : bits) {
        value = (value << 1) | (bit & 1);
    }

    return value;
}

std::vector<int> vectorToBits(const Vector& vec, int q) {
    int width = bitsNeeded(q);
    std::vector<int> output;
    output.reserve(vec.size() * width);

    for (int value : vec) {
        auto bits = intToBits(value, width);
        output.insert(output.end(), bits.begin(), bits.end());
    }

    return output;
}

Vector bitsToVector(const std::vector<int>& bits, int q, int length) {
    int width = bitsNeeded(q);

    if (static_cast<int>(bits.size()) < width * length) {
        throw std::invalid_argument("Not enough bits to reconstruct vector.");
    }

    Vector vec(length, 0);

    for (int i = 0; i < length; ++i) {
        int start = i * width;
        int end = start + width;
        std::vector<int> chunk(bits.begin() + start, bits.begin() + end);
        vec[i] = bitsToInt(chunk) % q;
    }

    return vec;
}

std::vector<int> serializeCiphertext(const Ciphertext& ct, int q) {
    int width = bitsNeeded(q);

    std::vector<int> bits = vectorToBits(ct.u, q);
    auto v_bits = intToBits(ct.v, width);

    bits.insert(bits.end(), v_bits.begin(), v_bits.end());

    return bits;
}

Ciphertext deserializeCiphertext(const std::vector<int>& bits, int q, int u_length) {
    int width = bitsNeeded(q);
    int u_bits_length = u_length * width;
    int total_needed = u_bits_length + width;

    if (static_cast<int>(bits.size()) < total_needed) {
        throw std::invalid_argument("Not enough bits to reconstruct ciphertext.");
    }

    std::vector<int> u_bits(bits.begin(), bits.begin() + u_bits_length);
    std::vector<int> v_bits(bits.begin() + u_bits_length, bits.begin() + total_needed);

    Ciphertext ct;
    ct.u = bitsToVector(u_bits, q, u_length);
    ct.v = bitsToInt(v_bits) % q;

    return ct;
}

double bitErrorRate(const std::vector<int>& original, const std::vector<int>& received) {
    int n = static_cast<int>(std::min(original.size(), received.size()));
    if (n == 0) {
        return 0.0;
    }

    int errors = 0;

    for (int i = 0; i < n; ++i) {
        if (original[i] != received[i]) {
            ++errors;
        }
    }

    return static_cast<double>(errors) / static_cast<double>(n);
}

void writeCsvHeader(const std::string& path) {
    std::ofstream file(path);
    if (!file) {
        throw std::runtime_error("Could not open CSV file for writing: " + path);
    }
    file << "snr_db,bit_error_rate,decryption_failure_rate\n";
}

void appendCsvRow(const std::string& path, int snr_db, double ber, double failure_rate) {
    std::ofstream file(path, std::ios::app);
    if (!file) {
        throw std::runtime_error("Could not open CSV file for appending: " + path);
    }
    file << snr_db << "," << ber << "," << failure_rate << "\n";
}
