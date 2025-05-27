create_project prj -part xczu7ev-ffvc1156-2-e -force
set_property target_language verilog [current_project]
set vivado_ver [version -short]
set COE_DIR "../../syn/verilog"
source "E:/projects/LLM_acc/rotary_encoding/rotary_encoding/hls/syn/verilog/rotary_encoding_fdiv_32ns_32ns_32_9_no_dsp_1_ip.tcl"
source "E:/projects/LLM_acc/rotary_encoding/rotary_encoding/hls/syn/verilog/rotary_encoding_fmul_32ns_32ns_32_3_max_dsp_1_ip.tcl"
source "E:/projects/LLM_acc/rotary_encoding/rotary_encoding/hls/syn/verilog/rotary_encoding_sitofp_32ns_32_4_no_dsp_1_ip.tcl"
