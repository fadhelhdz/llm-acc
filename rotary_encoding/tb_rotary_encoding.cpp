#include "hls_stream.h"
#include <cstdint>
#include <iostream>
#include <cmath>
#include <iomanip>

#define EMBED_DIM 8

// Function declaration
void rotary_encoding(hls::stream<int8_t> &seq_len_stream, hls::stream<int8_t> &output_stream);

void print_output_array(hls::stream<int8_t> &output_stream, int seq_len) {
    std::cout << "Output for seq_len = " << seq_len << ":\narray([" << std::endl;
    for (int pos = 0; pos < seq_len; pos++) {
        std::cout << "  [";
        for (int i = 0; i < EMBED_DIM; ++i) {
            if (output_stream.empty()) {
                std::cerr << "\nERROR: Tried to read from an empty output_stream!\n";
                return;
            }
            int8_t val = output_stream.read();
            std::cout << std::setw(4) << (int)val;
            if (i < EMBED_DIM - 1) std::cout << ", ";
        }
        std::cout << "]";
        if (pos < seq_len - 1) std::cout << "," << std::endl;
        else std::cout << std::endl;
    }
    std::cout << "], dtype=int8)\n" << std::endl;
}


int main() {
    int test_seq_lens[] = {3, 4, 5};

    for (int test_seq_len : test_seq_lens) {
        hls::stream<int8_t> seq_len_stream;
        hls::stream<int8_t> output_stream;

        seq_len_stream.write(static_cast<int8_t>(test_seq_len));
        rotary_encoding(seq_len_stream, output_stream);
        print_output_array(output_stream, test_seq_len);
    }

    return 0;
}

