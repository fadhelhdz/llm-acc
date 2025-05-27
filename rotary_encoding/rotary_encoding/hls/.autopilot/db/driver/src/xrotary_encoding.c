// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.2 (64-bit)
// Tool Version Limit: 2024.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
/***************************** Include Files *********************************/
#include "xrotary_encoding.h"

/************************** Function Implementation *************************/
#ifndef __linux__
int XRotary_encoding_CfgInitialize(XRotary_encoding *InstancePtr, XRotary_encoding_Config *ConfigPtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(ConfigPtr != NULL);

    InstancePtr->Control_BaseAddress = ConfigPtr->Control_BaseAddress;
    InstancePtr->IsReady = XIL_COMPONENT_IS_READY;

    return XST_SUCCESS;
}
#endif

void XRotary_encoding_Start(XRotary_encoding *InstancePtr) {
    u32 Data;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XRotary_encoding_ReadReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_AP_CTRL) & 0x80;
    XRotary_encoding_WriteReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_AP_CTRL, Data | 0x01);
}

u32 XRotary_encoding_IsDone(XRotary_encoding *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XRotary_encoding_ReadReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_AP_CTRL);
    return (Data >> 1) & 0x1;
}

u32 XRotary_encoding_IsIdle(XRotary_encoding *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XRotary_encoding_ReadReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_AP_CTRL);
    return (Data >> 2) & 0x1;
}

u32 XRotary_encoding_IsReady(XRotary_encoding *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XRotary_encoding_ReadReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_AP_CTRL);
    // check ap_start to see if the pcore is ready for next input
    return !(Data & 0x1);
}

void XRotary_encoding_EnableAutoRestart(XRotary_encoding *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XRotary_encoding_WriteReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_AP_CTRL, 0x80);
}

void XRotary_encoding_DisableAutoRestart(XRotary_encoding *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XRotary_encoding_WriteReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_AP_CTRL, 0);
}

void XRotary_encoding_InterruptGlobalEnable(XRotary_encoding *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XRotary_encoding_WriteReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_GIE, 1);
}

void XRotary_encoding_InterruptGlobalDisable(XRotary_encoding *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XRotary_encoding_WriteReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_GIE, 0);
}

void XRotary_encoding_InterruptEnable(XRotary_encoding *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XRotary_encoding_ReadReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_IER);
    XRotary_encoding_WriteReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_IER, Register | Mask);
}

void XRotary_encoding_InterruptDisable(XRotary_encoding *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XRotary_encoding_ReadReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_IER);
    XRotary_encoding_WriteReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_IER, Register & (~Mask));
}

void XRotary_encoding_InterruptClear(XRotary_encoding *InstancePtr, u32 Mask) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XRotary_encoding_WriteReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_ISR, Mask);
}

u32 XRotary_encoding_InterruptGetEnabled(XRotary_encoding *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XRotary_encoding_ReadReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_IER);
}

u32 XRotary_encoding_InterruptGetStatus(XRotary_encoding *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XRotary_encoding_ReadReg(InstancePtr->Control_BaseAddress, XROTARY_ENCODING_CONTROL_ADDR_ISR);
}

