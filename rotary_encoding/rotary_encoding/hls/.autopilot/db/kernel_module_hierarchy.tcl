set ModuleHierarchy {[{
"Name" : "rotary_encoding","ID" : "0","Type" : "sequential",
"SubInsts" : [
	{"Name" : "grp_rotary_encoding_Pipeline_VITIS_LOOP_18_1_fu_64","ID" : "1","Type" : "sequential",
		"SubLoops" : [
		{"Name" : "VITIS_LOOP_18_1","ID" : "2","Type" : "pipeline",
		"SubInsts" : [
		{"Name" : "grp_sin_or_cos_float_s_fu_79","ID" : "3","Type" : "pipeline"},
		{"Name" : "grp_p_hls_fptosi_float_i8_fu_95","ID" : "4","Type" : "pipeline"},]},]},
	{"Name" : "grp_rotary_encoding_Pipeline_VITIS_LOOP_36_3_fu_79","ID" : "5","Type" : "sequential",
		"SubLoops" : [
		{"Name" : "VITIS_LOOP_36_3","ID" : "6","Type" : "pipeline"},]},]
}]}