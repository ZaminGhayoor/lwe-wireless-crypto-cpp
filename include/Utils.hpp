#pragma once

#include "Types.hpp"

#include <string>
#include <vector>

int bitsNeeded(int q);
std::vector<int> intToBits(int value, int width);
int bitsToInt(const std::vector<int>& bits);

std::vector<int> vectorToBits(const Vector& vec, int q);
Vector bitsToVector(const std::vector<int>& bits, int q, int length);

std::vector<int> serializeCiphertext(const Ciphertext& ct, int q);
Ciphertext deserializeCiphertext(const std::vector<int>& bits, int q, int u_length);

double bitErrorRate(const std::vector<int>& original, const std::vector<int>& received);
void writeCsvHeader(const std::string& path);
void appendCsvRow(const std::string& path, int snr_db, double ber, double failure_rate);
