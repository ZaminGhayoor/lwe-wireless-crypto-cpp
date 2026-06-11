#pragma once

#include "Types.hpp"

#include <random>
#include <vector>

std::vector<Complex> awgnChannel(
    const std::vector<Complex>& symbols,
    double snr_db,
    std::mt19937& rng
);
