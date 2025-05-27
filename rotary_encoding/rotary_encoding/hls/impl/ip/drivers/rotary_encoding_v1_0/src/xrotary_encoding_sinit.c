// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.2 (64-bit)
// Tool Version Limit: 2024.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef __linux__

#include "xstatus.h"
#ifdef SDT
#include "xparameters.h"
#endif
#include "xrotary_encoding.h"

extern XRotary_encoding_Config XRotary_encoding_ConfigTable[];

#ifdef SDT
XRotary_encoding_Config *XRotary_encoding_LookupConfig(UINTPTR BaseAddress) {
	XRotary_encoding_Config *ConfigPtr = NULL;

	int Index;

	for (Index = (u32)0x0; XRotary_encoding_ConfigTable[Index].Name != NULL; Index++) {
		if (!BaseAddress || XRotary_encoding_ConfigTable[Index].Control_BaseAddress == BaseAddress) {
			ConfigPtr = &XRotary_encoding_ConfigTable[Index];
			break;
		}
	}

	return ConfigPtr;
}

int XRotary_encoding_Initialize(XRotary_encoding *InstancePtr, UINTPTR BaseAddress) {
	XRotary_encoding_Config *ConfigPtr;

	Xil_AssertNonvoid(InstancePtr != NULL);

	ConfigPtr = XRotary_encoding_LookupConfig(BaseAddress);
	if (ConfigPtr == NULL) {
		InstancePtr->IsReady = 0;
		return (XST_DEVICE_NOT_FOUND);
	}

	return XRotary_encoding_CfgInitialize(InstancePtr, ConfigPtr);
}
#else
XRotary_encoding_Config *XRotary_encoding_LookupConfig(u16 DeviceId) {
	XRotary_encoding_Config *ConfigPtr = NULL;

	int Index;

	for (Index = 0; Index < XPAR_XROTARY_ENCODING_NUM_INSTANCES; Index++) {
		if (XRotary_encoding_ConfigTable[Index].DeviceId == DeviceId) {
			ConfigPtr = &XRotary_encoding_ConfigTable[Index];
			break;
		}
	}

	return ConfigPtr;
}

int XRotary_encoding_Initialize(XRotary_encoding *InstancePtr, u16 DeviceId) {
	XRotary_encoding_Config *ConfigPtr;

	Xil_AssertNonvoid(InstancePtr != NULL);

	ConfigPtr = XRotary_encoding_LookupConfig(DeviceId);
	if (ConfigPtr == NULL) {
		InstancePtr->IsReady = 0;
		return (XST_DEVICE_NOT_FOUND);
	}

	return XRotary_encoding_CfgInitialize(InstancePtr, ConfigPtr);
}
#endif

#endif

