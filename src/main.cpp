#include "Channel.hpp"
#include "LWE.hpp"
#include "QPSK.hpp"
#include "Utils.hpp"

#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    const int n = 8;
    const int m = 16;
    const int q = 97;
    const int error_bound = 1;
    const int trials = 500;
    const std::string output_path = (argc > 1) ? argv[1] : "results/snr_results.csv";

    ToyLWE lwe(n, m, q, error_bound);

    PublicKey pk;
    SecretKey sk;
    lwe.keygen(pk, sk);

    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> bit_dist(0, 1);

    writeCsvHeader(output_path);

    std::cout << "snr_db,bit_error_rate,decryption_failure_rate\n";

    for (int snr_db = 0; snr_db <= 20; snr_db += 2) {
        int total_bit_errors = 0;
        int total_bits = 0;
        int decryption_failures = 0;

        for (int t = 0; t < trials; ++t) {
            int message_bit = bit_dist(rng);

            Ciphertext ct = lwe.encryptBit(message_bit, pk);
            std::vector<int> tx_bits = serializeCiphertext(ct, q);

            std::vector<Complex> symbols = qpskModulate(tx_bits);
            std::vector<Complex> noisy_symbols = awgnChannel(symbols, static_cast<double>(snr_db), rng);
            std::vector<int> rx_bits = qpskDemodulate(noisy_symbols);

            rx_bits.resize(tx_bits.size());

            for (std::size_t i = 0; i < tx_bits.size(); ++i) {
                if (tx_bits[i] != rx_bits[i]) {
                    ++total_bit_errors;
                }
            }

            total_bits += static_cast<int>(tx_bits.size());

            Ciphertext recovered_ct = deserializeCiphertext(rx_bits, q, n);
            int recovered_bit = lwe.decryptBit(recovered_ct, sk, q);

            if (recovered_bit != message_bit) {
                ++decryption_failures;
            }
        }

        double ber = static_cast<double>(total_bit_errors) / static_cast<double>(total_bits);
        double failure_rate = static_cast<double>(decryption_failures) / static_cast<double>(trials);

        appendCsvRow(output_path, snr_db, ber, failure_rate);

        std::cout << std::fixed << std::setprecision(6)
                  << snr_db << "," << ber << "," << failure_rate << "\n";
    }

    return 0;
}
