set SynModuleInfo {
  {SRCNAME sin_or_cos<float> MODELNAME sin_or_cos_float_s RTLNAME rotary_encoding_sin_or_cos_float_s
    SUBMODULES {
      {MODELNAME rotary_encoding_mul_23s_22ns_45_1_0 RTLNAME rotary_encoding_mul_23s_22ns_45_1_0 BINDTYPE op TYPE mul IMPL auto LATENCY 0 ALLOW_PRAGMA 1}
      {MODELNAME rotary_encoding_mul_30s_29ns_58_1_0 RTLNAME rotary_encoding_mul_30s_29ns_58_1_0 BINDTYPE op TYPE mul IMPL auto LATENCY 0 ALLOW_PRAGMA 1}
      {MODELNAME rotary_encoding_mul_80s_24ns_80_1_0 RTLNAME rotary_encoding_mul_80s_24ns_80_1_0 BINDTYPE op TYPE mul IMPL auto LATENCY 0 ALLOW_PRAGMA 1}
      {MODELNAME rotary_encoding_ctlz_30_30_1_0 RTLNAME rotary_encoding_ctlz_30_30_1_0 BINDTYPE op TYPE ctlz IMPL auto}
      {MODELNAME rotary_encoding_sparsemux_17_3_1_1_0 RTLNAME rotary_encoding_sparsemux_17_3_1_1_0 BINDTYPE op TYPE sparsemux IMPL compactencoding_dontcare}
      {MODELNAME rotary_encoding_sparsemux_33_4_1_1_0 RTLNAME rotary_encoding_sparsemux_33_4_1_1_0 BINDTYPE op TYPE sparsemux IMPL compactencoding_dontcare}
      {MODELNAME rotary_encoding_mul_15ns_15ns_30_1_0 RTLNAME rotary_encoding_mul_15ns_15ns_30_1_0 BINDTYPE op TYPE mul IMPL auto LATENCY 0 ALLOW_PRAGMA 1}
      {MODELNAME rotary_encoding_mul_15ns_15s_30_1_0 RTLNAME rotary_encoding_mul_15ns_15s_30_1_0 BINDTYPE op TYPE mul IMPL auto LATENCY 0 ALLOW_PRAGMA 1}
      {MODELNAME rotary_encoding_ctlz_32_32_1_0 RTLNAME rotary_encoding_ctlz_32_32_1_0 BINDTYPE op TYPE ctlz IMPL auto}
      {MODELNAME rotary_encoding_sin_or_cos_float_s_ref_4oPi_table_100_ROM_1P_LUTRAM_1R RTLNAME rotary_encoding_sin_or_cos_float_s_ref_4oPi_table_100_ROM_1P_LUTRAM_1R BINDTYPE storage TYPE rom_1p IMPL lutram LATENCY 2 ALLOW_PRAGMA 1}
      {MODELNAME rotary_encoding_sin_or_cos_float_s_second_order_float_sin_cos_K0_ROM_1P_LUTRAM_1R RTLNAME rotary_encoding_sin_or_cos_float_s_second_order_float_sin_cos_K0_ROM_1P_LUTRAM_1R BINDTYPE storage TYPE rom_1p IMPL lutram LATENCY 2 ALLOW_PRAGMA 1}
      {MODELNAME rotary_encoding_sin_or_cos_float_s_second_order_float_sin_cos_K1_ROM_1P_LUTRAM_1R RTLNAME rotary_encoding_sin_or_cos_float_s_second_order_float_sin_cos_K1_ROM_1P_LUTRAM_1R BINDTYPE storage TYPE rom_1p IMPL lutram LATENCY 2 ALLOW_PRAGMA 1}
      {MODELNAME rotary_encoding_sin_or_cos_float_s_second_order_float_sin_cos_K2_ROM_1P_LUTRAM_1R RTLNAME rotary_encoding_sin_or_cos_float_s_second_order_float_sin_cos_K2_ROM_1P_LUTRAM_1R BINDTYPE storage TYPE rom_1p IMPL lutram LATENCY 2 ALLOW_PRAGMA 1}
    }
  }
  {SRCNAME __hls_fptosi_float_i8 MODELNAME p_hls_fptosi_float_i8 RTLNAME rotary_encoding_p_hls_fptosi_float_i8}
  {SRCNAME rotary_encoding_Pipeline_VITIS_LOOP_18_1 MODELNAME rotary_encoding_Pipeline_VITIS_LOOP_18_1 RTLNAME rotary_encoding_rotary_encoding_Pipeline_VITIS_LOOP_18_1
    SUBMODULES {
      {MODELNAME rotary_encoding_fmul_32ns_32ns_32_3_max_dsp_1 RTLNAME rotary_encoding_fmul_32ns_32ns_32_3_max_dsp_1 BINDTYPE op TYPE fmul IMPL maxdsp LATENCY 2 ALLOW_PRAGMA 1}
      {MODELNAME rotary_encoding_fdiv_32ns_32ns_32_9_no_dsp_1 RTLNAME rotary_encoding_fdiv_32ns_32ns_32_9_no_dsp_1 BINDTYPE op TYPE fdiv IMPL fabric LATENCY 8 ALLOW_PRAGMA 1}
      {MODELNAME rotary_encoding_sitofp_32ns_32_4_no_dsp_1 RTLNAME rotary_encoding_sitofp_32ns_32_4_no_dsp_1 BINDTYPE op TYPE sitofp IMPL auto LATENCY 3 ALLOW_PRAGMA 1}
      {MODELNAME rotary_encoding_flow_control_loop_pipe_sequential_init RTLNAME rotary_encoding_flow_control_loop_pipe_sequential_init BINDTYPE interface TYPE internal_upc_flow_control INSTNAME rotary_encoding_flow_control_loop_pipe_sequential_init_U}
    }
  }
  {SRCNAME rotary_encoding_Pipeline_VITIS_LOOP_36_3 MODELNAME rotary_encoding_Pipeline_VITIS_LOOP_36_3 RTLNAME rotary_encoding_rotary_encoding_Pipeline_VITIS_LOOP_36_3}
  {SRCNAME rotary_encoding MODELNAME rotary_encoding RTLNAME rotary_encoding IS_TOP 1
    SUBMODULES {
      {MODELNAME rotary_encoding_fifo_w8_d64_S RTLNAME rotary_encoding_fifo_w8_d64_S BINDTYPE storage TYPE fifo IMPL srl ALLOW_PRAGMA 1 INSTNAME internal_stream_U}
      {MODELNAME rotary_encoding_control_s_axi RTLNAME rotary_encoding_control_s_axi BINDTYPE interface TYPE interface_s_axilite}
      {MODELNAME rotary_encoding_regslice_both RTLNAME rotary_encoding_regslice_both BINDTYPE interface TYPE adapter IMPL reg_slice}
    }
  }
}
