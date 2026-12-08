# Rotary Positional Encoding in Vitis HLS

A C++ hardware prototype that generates quantized sine and cosine coefficients for rotary positional encoding. The component takes a sequence length over AXI4-Stream and emits eight signed 8-bit coefficients per position, alternating cosine and sine values. The HLS implementation pipelines the position loop and unrolls the coefficient loop.

## Read the Source

- [HLS implementation](rotary_encoding/rotary_encoding.cpp) defines the streaming interface and coefficient calculation.
- [C++ testbench](rotary_encoding/tb_rotary_encoding.cpp) prints the coefficient arrays for sequence lengths 3, 4, and 5.
- [HLS configuration](rotary_encoding/hls_config.cfg) selects the `rotary_encoding` top function and targets a Zynq UltraScale+ `xczu7ev-ffvc1156-2-e`.

## Run the HLS Flow

With the AMD Vitis 2024.2 environment loaded, run the following from the repository root. The working directory directs new generated output to the ignored `build/` folder.

```bash
cd rotary_encoding
vitis-run --mode hls --csim --config hls_config.cfg --work_dir ../build/rotary_encoding
v++ -c --mode hls --config hls_config.cfg --work_dir ../build/rotary_encoding
vitis-run --mode hls --cosim --config hls_config.cfg --work_dir ../build/rotary_encoding
```

The testbench prints the coefficients for inspection. Numerical accuracy still needs an independent reference check. [AMD Vitis HLS command-line guide](https://docs.amd.com/r/2024.2-English/ug1399-vitis-hls/Creating-HLS-Components-from-the-Command-Line)

## Recorded Results

The checked-in [co-simulation report](rotary_encoding/rotary_encoding/reports/hls_cosim.rpt) records a passing Verilog co-simulation and latency of 94–119 cycles. The [place-and-route report](rotary_encoding/rotary_encoding/reports/hls_impl_pnr.rpt) reports a 7.545 ns post-route period against a 10 ns target, with 2,612 LUTs, 1,338 flip-flops, and 16 DSP blocks. These results describe the coefficient generator and the recorded Vitis 2024.2 run.
