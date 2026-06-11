#pragma once

#include <complex>
#include <vector>

using Vector = std::vector<int>;
using Matrix = std::vector<std::vector<int>>;
using Complex = std::complex<double>;

struct PublicKey {
    Matrix A;
    Vector b;
    int q{};
    int n{};
    int m{};
};

struct SecretKey {
    Vector s;
};

struct Ciphertext {
    Vector u;
    int v{};
};
