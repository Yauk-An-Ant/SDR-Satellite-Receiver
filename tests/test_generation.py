import math
import struct
import numpy as np

def write_to_bin(filename, num_samples, data_real, data_imag):
    with open(f"data/{filename}", "wb") as f:
        for i in range(num_samples):
            real = data_real[i]
            imag = data_imag[i]
            f.write(struct.pack("ff", real, imag))

    print("Completed file generation.");

def initial_test_data_gen(num_samples):
    frequency = 10.0
    real = []
    imag = []

    for i in range(num_samples):
        t = i / num_samples
        real.append(math.cos(2 * math.pi * frequency * t))
        imag.append(math.sin(2 * math.pi * frequency * t))

    return real, imag

def frequency_to_array(freqs, sample_rate, num_samples, normalize) -> np.ndarray:
    t = np.arange(num_samples, dtype=np.float64) / sample_rate
    signal = np.zeros(num_samples, dtype=np.float64)

    for freq in freqs:
        signal += np.sin(2.0 * np.pi * freq * t)
    
    if normalize and len(freqs) > 0:
        signal /= len(freqs)

    return signal



if __name__ == "__main__":
    num_samples = 16384
    real, imag = initial_test_data_gen(num_samples);
    signal = frequency_to_array([200], 1000, 1000, True)
    print(*signal, sep="f + 0.0f * I, ")