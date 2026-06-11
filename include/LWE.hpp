#pragma once

#include "Types.hpp"

#include <random>

class ToyLWE {
public:
    ToyLWE(int n = 8, int m = 16, int q = 97, int error_bound = 1);

    void keygen(PublicKey& pk, SecretKey& sk);
    Ciphertext encryptBit(int bit, const PublicKey& pk);
    int decryptBit(const Ciphertext& ct, const SecretKey& sk, int q) const;

    static int mod(long long x, int q);

private:
    int n_;
    int m_;
    int q_;
    int error_bound_;
    std::mt19937 rng_;

    int uniformInt(int low, int high);
    int smallNoise();
};
