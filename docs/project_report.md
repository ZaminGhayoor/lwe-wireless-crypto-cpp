# Project Report: Post-Quantum Inspired Secure Communication Simulator in C++

## Abstract

This project studies the reliability of encrypted ciphertext transmission over a noisy communication channel. A toy Learning With Errors-style cryptographic construction is used to generate ciphertext through modular matrix-vector arithmetic. The ciphertext is serialized into bits, modulated using QPSK, transmitted through an additive white Gaussian noise channel, demodulated, reconstructed, and decrypted. The experiment measures bit error rate and decryption failure probability as functions of signal-to-noise ratio.

## Motivation

Cryptography is often studied as an abstract mathematical object, while electrical engineering studies the physical and signal-processing limits of communication. This project connects the two. It treats ciphertext not merely as a secure object, but as data that must survive transmission across a noisy channel.

## Cryptographic Layer

The toy cryptographic layer uses a simplified LWE-style public key construction.

The public key is generated from:

```text
b = A s + e mod q
```

where `A` is a public matrix, `s` is a secret vector, `e` is small noise, and `q` is a modulus.

Encryption uses a random binary vector `r` to produce:

```text
u = A^T r mod q
v = b^T r + bit * floor(q/2) mod q
```

Decryption computes:

```text
phase = v - s^T u mod q
```

The phase is decoded depending on whether it is closer to `0` or `q/2`.

## Electrical Engineering Layer

The ciphertext is serialized into bits and transmitted using QPSK modulation. Every two bits are mapped onto one complex symbol. The symbols are then passed through an AWGN channel.

The AWGN channel adds complex Gaussian noise based on the selected SNR value.

## Experiment

The simulator sweeps SNR values from 0 dB to 20 dB. For each SNR level, it repeatedly:

1. generates a random message bit
2. encrypts the bit
3. serializes the ciphertext
4. modulates the bitstream using QPSK
5. adds channel noise
6. demodulates the received symbols
7. reconstructs the ciphertext
8. decrypts the recovered ciphertext
9. records bit errors and decryption failures

## Expected Result

At low SNR, the channel introduces many bit errors. These bit errors corrupt the ciphertext and cause frequent decryption failures.

As SNR increases, the received constellation becomes cleaner, bit error rate decreases, and the decryption failure rate should approach zero.

## Educational Value

This project demonstrates how abstract linear algebra can be used inside a cryptographic system and how communication noise can affect the reliability of encrypted data transmission.

It is designed for an undergraduate student interested in cryptography, electrical engineering, signal processing, and systems programming.
