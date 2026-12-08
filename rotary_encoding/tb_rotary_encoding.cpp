// Self-checking testbench for rotary_encoding.
//
// The expected coefficients are computed here from the standard RoPE formula
// in double precision; this file does not use the coefficient table. Every
// sequence length from 0 to MAX_SEQ_LEN is checked, plus negative lengths,
// which must produce no output. The testbench returns nonzero on a wrong
// coefficient, a missing value, or an extra value, so C simulation and C/RTL
// co-simulation both fail on a mismatch.
#include "hls_stream.h"
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>

const int EMBED_DIM = 8;
const int MAX_SEQ_LEN = 127;  // largest positive int8 sequence length

void rotary_encoding(hls::stream<int8_t> &seq_len_stream, hls::stream<int8_t> &output_stream);

// cos(theta) for even index, sin(theta) for odd index, scaled by 127 and
// truncated toward zero.
int expected_coefficient(int position, int index) {
    int k = index / 2;
    double theta = position / std::pow(10000.0, 2.0 * k / EMBED_DIM);
    double value = (index % 2 == 0) ? std::cos(theta) : std::sin(theta);
    return static_cast<int>(value * 127.0);
}

// Returns the number of errors found for one call.
int check_length(int seq_len, bool print) {
    hls::stream<int8_t> seq_len_stream;
    hls::stream<int8_t> output_stream;
    seq_len_stream.write(static_cast<int8_t>(seq_len));
    rotary_encoding(seq_len_stream, output_stream);

    int positions = seq_len > 0 ? seq_len : 0;
    int errors = 0;
    if (print) std::cout << "seq_len = " << seq_len << ":" << std::endl;
    for (int p = 0; p < positions; p++) {
        if (print) std::cout << "  [";
        for (int i = 0; i < EMBED_DIM; i++) {
            if (output_stream.empty()) {
                std::cout << "FAIL seq_len=" << seq_len << ": missing value at position " << p
                          << ", index " << i << std::endl;
                return errors + 1;
            }
            int actual = output_stream.read();
            int expected = expected_coefficient(p, i);
            if (print) std::cout << std::setw(4) << actual << (i < EMBED_DIM - 1 ? "," : "]\n");
            if (actual != expected) {
                if (errors < 5) {
                    std::cout << "FAIL seq_len=" << seq_len << ": position " << p << ", index " << i
                              << " expected " << expected << ", got " << actual << std::endl;
                }
                errors++;
            }
        }
    }
    int extra = 0;
    while (!output_stream.empty()) {
        output_stream.read();
        extra++;
    }
    if (extra) {
        std::cout << "FAIL seq_len=" << seq_len << ": " << extra << " extra values" << std::endl;
        errors++;
    }
    return errors;
}

int main() {
    int errors = 0;
    int lengths = 0;
    long values = 0;
    const int negative_lengths[] = {-1, -128};

    for (int seq_len : negative_lengths) {
        errors += check_length(seq_len, false);
        lengths++;
    }
    for (int seq_len = 0; seq_len <= MAX_SEQ_LEN; seq_len++) {
        errors += check_length(seq_len, seq_len == 3);
        lengths++;
        values += static_cast<long>(seq_len) * EMBED_DIM;
    }

    if (errors) {
        std::cout << "TEST FAILED: " << errors << " errors" << std::endl;
        return 1;
    }
    std::cout << "TEST PASSED: " << lengths << " sequence lengths, " << values
              << " coefficients match standard RoPE" << std::endl;
    return 0;
}
