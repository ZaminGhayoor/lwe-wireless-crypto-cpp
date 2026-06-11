#pragma once

#include "Types.hpp"

#include <vector>

std::vector<Complex> qpskModulate(const std::vector<int>& bits);
std::vector<int> qpskDemodulate(const std::vector<Complex>& symbols);
