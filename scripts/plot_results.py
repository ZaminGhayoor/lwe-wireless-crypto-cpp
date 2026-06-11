import csv
from pathlib import Path

import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parents[1]
CSV_PATH = ROOT / "results" / "snr_results.csv"
BER_PLOT = ROOT / "results" / "ber_vs_snr.png"
FAILURE_PLOT = ROOT / "results" / "decryption_failure_vs_snr.png"


def read_results(path):
    snr = []
    ber = []
    failure = []

    with path.open("r", newline="") as file:
        reader = csv.DictReader(file)
        for row in reader:
            snr.append(float(row["snr_db"]))
            ber.append(float(row["bit_error_rate"]))
            failure.append(float(row["decryption_failure_rate"]))

    return snr, ber, failure


def main():
    if not CSV_PATH.exists():
        raise FileNotFoundError(
            f"Could not find {CSV_PATH}. Run the C++ simulator first."
        )

    snr, ber, failure = read_results(CSV_PATH)

    plt.figure()
    plt.plot(snr, ber, marker="o")
    plt.xlabel("SNR (dB)")
    plt.ylabel("Bit Error Rate")
    plt.title("Bit Error Rate vs SNR")
    plt.grid(True)
    plt.savefig(BER_PLOT, dpi=200, bbox_inches="tight")

    plt.figure()
    plt.plot(snr, failure, marker="o")
    plt.xlabel("SNR (dB)")
    plt.ylabel("Decryption Failure Rate")
    plt.title("Decryption Failure Rate vs SNR")
    plt.grid(True)
    plt.savefig(FAILURE_PLOT, dpi=200, bbox_inches="tight")

    print(f"Saved {BER_PLOT}")
    print(f"Saved {FAILURE_PLOT}")


if __name__ == "__main__":
    main()
