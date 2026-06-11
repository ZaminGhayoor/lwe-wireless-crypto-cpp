#include "Channel.hpp"

#include <cmath>
#include <stdexcept>

std::vector<Complex> awgnChannel(
    const std::vector<Complex>& symbols,
    double snr_db,
    std::mt19937& rng
) {
    if (symbols.empty()) {
        return {};
    }

    double signal_power = 0.0;
    for (const auto& s : symbols) {
        signal_power += std::norm(s);
    }
    signal_power /= static_cast<double>(symbols.size());

    double snr_linear = std::pow(10.0, snr_db / 10.0);
    if (snr_linear <= 0.0) {
        throw std::invalid_argument("SNR must be positive after conversion to linear scale.");
    }

    double noise_power = signal_power / snr_linear;
    double stddev = std::sqrt(noise_power / 2.0);

    std::normal_distribution<double> noise_dist(0.0, stddev);

    std::vector<Complex> noisy_symbols;
    noisy_symbols.reserve(symbols.size());

    for (const auto& s : symbols) {
        noisy_symbols.emplace_back(
            s.real() + noise_dist(rng),
            s.imag() + noise_dist(rng)
        );
    }

    return noisy_symbols;
}
