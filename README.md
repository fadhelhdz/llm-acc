# RoPE Coefficient Generator in Vitis HLS

An HLS component that streams quantized rotary positional encoding (RoPE) coefficients. It reads a sequence length over AXI4-Stream and emits eight signed 8-bit coefficients for each position. For position `p` and pair `k = 0..3`, it emits `cos(θ)` and `sin(θ)` with `θ = p / 10000^(2k/8)`, scaled by 127 and truncated toward zero. The int8 length input limits a call to 127 positions. A length of zero or less produces no output.

The coefficients come from a prequantized table, so C simulation and RTL produce identical values. The testbench computes its expected values independently from the RoPE formula and fails on any mismatch.

## Read the Source

- [HLS implementation](rotary_encoding/rotary_encoding.cpp) defines the streaming interface and writes one coefficient per clock cycle.
- [Coefficient table](rotary_encoding/rope_coefficients.h) holds the quantized values for positions 0–126. [The generator script](rotary_encoding/gen_rope_coefficients.py) computes the table in double precision.
- [Self-checking testbench](rotary_encoding/tb_rotary_encoding.cpp) computes the expected coefficients with `<cmath>` without using the table. It checks every sequence length from 0 to 127, plus lengths −1 and −128. Any wrong coefficient, missing value, or extra value makes the test return nonzero.
- [HLS configuration](rotary_encoding/hls_config.cfg) selects the `rotary_encoding` top function and targets a Zynq UltraScale+ `xczu7ev-ffvc1156-2-e`.

## Run the HLS Flow

With the AMD Vitis 2024.2 environment loaded, run the following from the repository root. The work directory keeps generated output in the ignored `build/` folder.

```bash
cd rotary_encoding
vitis-run --mode hls --csim --config hls_config.cfg --work_dir ../build/rotary_encoding
v++ -c --mode hls --config hls_config.cfg --work_dir ../build/rotary_encoding
vitis-run --mode hls --cosim --config hls_config.cfg --work_dir ../build/rotary_encoding
```

To regenerate the coefficient table after you change the formula or the scale, run `python gen_rope_coefficients.py` in `rotary_encoding/`. [AMD Vitis HLS command-line guide](https://docs.amd.com/r/2024.2-English/ug1399-vitis-hls/Creating-HLS-Components-from-the-Command-Line)

## Verification Results

Results are from a Vitis 2024.2 run with a 10 ns clock target.

- **C simulation.** The testbench passed: all 65,024 coefficients for the 130 tested sequence lengths matched standard RoPE.
- **Synthesis.** The output loop met its initiation interval target of 1. It writes one coefficient per cycle, so each position takes 8 cycles. The estimated clock period is 2.461 ns. The estimated resources are one 18K block RAM, 68 flip-flops, 190 LUTs, and no DSP blocks.
- **C/RTL co-simulation.** The Verilog co-simulation passed. The testbench checked the RTL output against the same independent reference. Measured latency was 16–1,037 cycles per call (519 on average across the 130 calls), and the interval between calls was 16–1,025 cycles. A 127-position call takes 1,037 cycles.
