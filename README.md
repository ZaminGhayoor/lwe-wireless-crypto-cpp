# Post-Quantum Inspired Secure Communication Simulator in C++

This project is an undergraduate cryptography and electrical engineering simulation written in C++17. It combines a toy Learning With Errors-style public key encryption scheme with a digital communication channel model.

The cryptography layer uses modular matrix-vector arithmetic over a finite ring. The electrical engineering layer serializes the ciphertext, modulates it using QPSK, transmits it through an additive white Gaussian noise channel, demodulates it, reconstructs the ciphertext, and attempts decryption.

The experiment measures how signal-to-noise ratio affects:

- bit error rate
- ciphertext corruption
- decryption failure probability

> **Important:** This is not a production cryptography library. It does not implement real ML-KEM, Kyber, or any standardized cryptographic algorithm. It is an educational simulator meant to connect linear algebra, post-quantum cryptography, and signal processing.

## Core Research Question

How does physical channel noise affect the reliability of encrypted ciphertext transmission?

## Why This Project Matters

Modern post-quantum cryptography often relies on hard lattice problems. NIST's FIPS 203 standard specifies ML-KEM, whose security is related to the computational difficulty of the Module Learning With Errors problem. This project uses a simplified toy LWE-style construction to demonstrate the underlying linear algebra idea at an undergraduate level.

Instead of stopping at encryption, this project adds an electrical engineering layer: ciphertext is treated as data that must survive transmission through a noisy communication channel.

## Mathematical Model

The toy cryptographic system is based on noisy linear measurements:

```text
b = A s + e mod q
```

where:

- `A` is a public random matrix
- `s` is the secret vector
- `e` is a small error vector
- `q` is the modulus
- `b` is the public noisy linear measurement

Encryption produces a ciphertext represented as an integer vector modulo `q`. The ciphertext is serialized into bits and transmitted through a simulated communication channel.

## Engineering Pipeline

```text
message bit
    ↓
toy LWE encryption
    ↓
ciphertext vector
    ↓
binary serialization
    ↓
QPSK modulation
    ↓
AWGN noisy channel
    ↓
QPSK demodulation
    ↓
ciphertext reconstruction
    ↓
LWE decryption
    ↓
decryption success/failure analysis
```

## Repository Structure

```text
lwe-wireless-crypto-cpp/
│
├── CMakeLists.txt
├── README.md
├── LICENSE
├── .gitignore
│
├── include/
│   ├── Types.hpp
│   ├── LWE.hpp
│   ├── QPSK.hpp
│   ├── Channel.hpp
│   └── Utils.hpp
│
├── src/
│   ├── main.cpp
│   ├── LWE.cpp
│   ├── QPSK.cpp
│   ├── Channel.cpp
│   └── Utils.cpp
│
├── scripts/
│   └── plot_results.py
│
├── docs/
│   └── project_report.md
│
└── results/
    └── .gitkeep
```

## Build Instructions

### Requirements

- C++17 compiler
- CMake 3.16 or newer

### Build

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Run

From the project root:

```bash
./build/lwe_wireless_crypto results/snr_results.csv
```

Or from the build folder:

```bash
./lwe_wireless_crypto ../results/snr_results.csv
```

The program prints a CSV table and also writes results to `results/snr_results.csv`.

## Example Output

Your exact numbers will vary because the experiment uses random key generation and random channel noise.

```text
snr_db,bit_error_rate,decryption_failure_rate
0,0.156000,0.900000
2,0.102000,0.830000
4,0.058000,0.610000
6,0.023000,0.340000
8,0.007000,0.130000
10,0.002000,0.040000
12,0.000400,0.006000
14,0.000000,0.000000
16,0.000000,0.000000
18,0.000000,0.000000
20,0.000000,0.000000
```

## Plot Results

After generating `results/snr_results.csv`, run:

```bash
python scripts/plot_results.py
```

This creates:

```text
results/ber_vs_snr.png
results/decryption_failure_vs_snr.png
```

## What This Demonstrates

This project connects:

- linear algebra
- modular arithmetic
- toy lattice-based cryptography
- C++ systems programming
- QPSK digital modulation
- AWGN channel modeling
- SNR sweep experiments
- bit error rate analysis
- decryption failure analysis

## Limitations

This project is intentionally educational. It does not provide real cryptographic security.

Major limitations:

- toy parameters are small
- noise distribution is simplified
- only one-bit messages are demonstrated
- no real key encapsulation mechanism is implemented
- no side-channel protection
- no constant-time cryptographic implementation
- no standardized post-quantum algorithm

## Future Improvements

Possible extensions:

- add forward error correction
- compare BPSK, QPSK, and 16-QAM
- add Rayleigh fading channel
- increase LWE dimensions
- add multiple-bit message encoding
- benchmark runtime as parameters grow
- add Python notebooks for deeper visualization
- port the core simulator to embedded hardware

## Resume Bullet

Developed a C++ secure communication simulator combining toy Learning With Errors-style cryptography with QPSK/AWGN channel modeling, implementing modular matrix-vector operations, ciphertext serialization, and SNR sweep experiments to analyze bit error rate and decryption failure probability.

## References

- NIST FIPS 203: Module-Lattice-Based Key-Encapsulation Mechanism Standard  
  https://csrc.nist.gov/pubs/fips/203/final

- CMake target_include_directories documentation  
  https://cmake.org/cmake/help/latest/command/target_include_directories.html
