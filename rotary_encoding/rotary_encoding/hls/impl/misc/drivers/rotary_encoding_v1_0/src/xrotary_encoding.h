// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.2 (64-bit)
// Tool Version Limit: 2024.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XROTARY_ENCODING_H
#define XROTARY_ENCODING_H

#ifdef __cplusplus
extern "C" {
#endif

/***************************** Include Files *********************************/
#ifndef __linux__
#include "xil_types.h"
#include "xil_assert.h"
#include "xstatus.h"
#include "xil_io.h"
#else
#include <stdint.h>
#include <assert.h>
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stddef.h>
#endif
#include "xrotary_encoding_hw.h"

/**************************** Type Definitions ******************************/
#ifdef __linux__
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
#else
typedef struct {
#ifdef SDT
    char *Name;
#else
    u16 DeviceId;
#endif
    u64 Control_BaseAddress;
} XRotary_encoding_Config;
#endif

typedef struct {
    u64 Control_BaseAddress;
    u32 IsReady;
} XRotary_encoding;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XRotary_encoding_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XRotary_encoding_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XRotary_encoding_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XRotary_encoding_ReadReg(BaseAddress, RegOffset) \
    *(volatile u32*)((BaseAddress) + (RegOffset))

#define Xil_AssertVoid(expr)    assert(expr)
#define Xil_AssertNonvoid(expr) assert(expr)

#define XST_SUCCESS             0
#define XST_DEVICE_NOT_FOUND    2
#define XST_OPEN_DEVICE_FAILED  3
#define XIL_COMPONENT_IS_READY  1
#endif

/************************** Function Prototypes *****************************/
#ifndef __linux__
#ifdef SDT
int XRotary_encoding_Initialize(XRotary_encoding *InstancePtr, UINTPTR BaseAddress);
XRotary_encoding_Config* XRotary_encoding_LookupConfig(UINTPTR BaseAddress);
#else
int XRotary_encoding_Initialize(XRotary_encoding *InstancePtr, u16 DeviceId);
XRotary_encoding_Config* XRotary_encoding_LookupConfig(u16 DeviceId);
#endif
int XRotary_encoding_CfgInitialize(XRotary_encoding *InstancePtr, XRotary_encoding_Config *ConfigPtr);
#else
int XRotary_encoding_Initialize(XRotary_encoding *InstancePtr, const char* InstanceName);
int XRotary_encoding_Release(XRotary_encoding *InstancePtr);
#endif

void XRotary_encoding_Start(XRotary_encoding *InstancePtr);
u32 XRotary_encoding_IsDone(XRotary_encoding *InstancePtr);
u32 XRotary_encoding_IsIdle(XRotary_encoding *InstancePtr);
u32 XRotary_encoding_IsReady(XRotary_encoding *InstancePtr);
void XRotary_encoding_EnableAutoRestart(XRotary_encoding *InstancePtr);
void XRotary_encoding_DisableAutoRestart(XRotary_encoding *InstancePtr);


void XRotary_encoding_InterruptGlobalEnable(XRotary_encoding *InstancePtr);
void XRotary_encoding_InterruptGlobalDisable(XRotary_encoding *InstancePtr);
void XRotary_encoding_InterruptEnable(XRotary_encoding *InstancePtr, u32 Mask);
void XRotary_encoding_InterruptDisable(XRotary_encoding *InstancePtr, u32 Mask);
void XRotary_encoding_InterruptClear(XRotary_encoding *InstancePtr, u32 Mask);
u32 XRotary_encoding_InterruptGetEnabled(XRotary_encoding *InstancePtr);
u32 XRotary_encoding_InterruptGetStatus(XRotary_encoding *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
