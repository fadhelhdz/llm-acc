#include "hls_stream.h"
#include <cstdint>

#include "rope_coefficients.h"

// Streams standard RoPE coefficients for positions 0 .. seq_len-1.
// Each position emits EMBED_DIM int8 values: cos(theta_k), sin(theta_k) for
// k = 0 .. EMBED_DIM/2-1, with theta_k = p / 10000^(2k/EMBED_DIM), scaled by
// 127 and truncated toward zero. The coefficients come from a prequantized
// table (rope_coefficients.h), so C simulation and RTL produce identical values.
// A seq_len of zero or less emits nothing; the int8 input caps seq_len at 127.
void rotary_encoding(hls::stream<int8_t> &seq_len_stream, hls::stream<int8_t> &output_stream) {
    #pragma HLS INTERFACE axis port=seq_len_stream
    #pragma HLS INTERFACE axis port=output_stream
    #pragma HLS INTERFACE s_axilite port=return

    int8_t seq_len = seq_len_stream.read();
    int value_count = (seq_len > 0) ? seq_len * EMBED_DIM : 0;

    // The table is stored position by position, so the first
    // seq_len * EMBED_DIM entries are exactly the coefficients to emit.
    for (int n = 0; n < value_count; n++) {
        #pragma HLS PIPELINE II=1
        #pragma HLS LOOP_TRIPCOUNT min=0 max=1016
        output_stream.write(ROPE_COEFFICIENTS[n]);
    }
}
