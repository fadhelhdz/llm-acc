#include <cmath>
#include "hls_stream.h"
#include <cstdint>

#define EMBED_DIM 8

void rotary_encoding(hls::stream<int8_t> &seq_len_stream, hls::stream<int8_t> &output_stream) {
    #pragma HLS INTERFACE axis port=seq_len_stream
    #pragma HLS INTERFACE axis port=output_stream
    #pragma HLS INTERFACE s_axilite port=return

    // Internal stream buffer with pragma applied here (NOT on function argument)
    hls::stream<int8_t> internal_stream;
    #pragma HLS STREAM variable=internal_stream depth=64

    int8_t seq_len = seq_len_stream.read();

    for (int pos = 0; pos < seq_len; pos++) {
        #pragma HLS PIPELINE II=1
        for (int i = 0; i < EMBED_DIM; i += 2) {
            #pragma HLS UNROLL

            float theta = static_cast<float>(pos) / std::pow(10000.0f, 2.0f * i / EMBED_DIM);
            float cos_val = std::cos(theta);
            float sin_val = std::sin(theta);

            int8_t cos_int8 = static_cast<int8_t>(cos_val * 127.0f);
            int8_t sin_int8 = static_cast<int8_t>(sin_val * 127.0f);

            internal_stream.write(cos_int8);
            internal_stream.write(sin_int8);
        }
    }

    // Drain the internal stream to the output stream port
    while (!internal_stream.empty()) {
        output_stream.write(internal_stream.read());
    }
}
