#include "LWE.hpp"

#include <algorithm>
#include <numeric>
#include <stdexcept>

ToyLWE::ToyLWE(int n, int m, int q, int error_bound)
    : n_(n), m_(m), q_(q), error_bound_(error_bound), rng_(std::random_device{}()) {
    if (n_ <= 0 || m_ <= 0 || q_ <= 2 || error_bound_ < 0) {
        throw std::invalid_argument("Invalid ToyLWE parameters.");
    }
}

int ToyLWE::mod(long long x, int q) {
    int r = static_cast<int>(x % q);
    return r < 0 ? r + q : r;
}

int ToyLWE::uniformInt(int low, int high) {
    std::uniform_int_distribution<int> dist(low, high);
    return dist(rng_);
}

int ToyLWE::smallNoise() {
    std::uniform_int_distribution<int> dist(-error_bound_, error_bound_);
    return dist(rng_);
}

void ToyLWE::keygen(PublicKey& pk, SecretKey& sk) {
    pk.q = q_;
    pk.n = n_;
    pk.m = m_;

    pk.A.assign(m_, Vector(n_, 0));
    pk.b.assign(m_, 0);
    sk.s.assign(n_, 0);

    for (int i = 0; i < m_; ++i) {
        for (int j = 0; j < n_; ++j) {
            pk.A[i][j] = uniformInt(0, q_ - 1);
        }
    }

    for (int j = 0; j < n_; ++j) {
        sk.s[j] = uniformInt(0, q_ - 1);
    }

    for (int i = 0; i < m_; ++i) {
        long long value = smallNoise();
        for (int j = 0; j < n_; ++j) {
            value += static_cast<long long>(pk.A[i][j]) * sk.s[j];
        }
        pk.b[i] = mod(value, q_);
    }
}

Ciphertext ToyLWE::encryptBit(int bit, const PublicKey& pk) {
    if (bit != 0 && bit != 1) {
        throw std::invalid_argument("ToyLWE encryptBit only accepts bits 0 or 1.");
    }

    Vector r(pk.m, 0);
    for (int i = 0; i < pk.m; ++i) {
        r[i] = uniformInt(0, 1);
    }

    Ciphertext ct;
    ct.u.assign(pk.n, 0);

    // u = A^T r mod q
    for (int j = 0; j < pk.n; ++j) {
        long long value = 0;
        for (int i = 0; i < pk.m; ++i) {
            value += static_cast<long long>(pk.A[i][j]) * r[i];
        }
        ct.u[j] = mod(value, pk.q);
    }

    // v = b^T r + bit * floor(q/2) mod q
    long long v_value = static_cast<long long>(bit) * (pk.q / 2);
    for (int i = 0; i < pk.m; ++i) {
        v_value += static_cast<long long>(pk.b[i]) * r[i];
    }
    ct.v = mod(v_value, pk.q);

    return ct;
}

int ToyLWE::decryptBit(const Ciphertext& ct, const SecretKey& sk, int q) const {
    long long inner = 0;
    for (std::size_t j = 0; j < ct.u.size(); ++j) {
        inner += static_cast<long long>(sk.s[j]) * ct.u[j];
    }

    int phase = mod(static_cast<long long>(ct.v) - inner, q);

    int distance_to_zero = std::min(phase, q - phase);
    int distance_to_half = std::abs(phase - q / 2);

    return distance_to_zero < distance_to_half ? 0 : 1;
}
