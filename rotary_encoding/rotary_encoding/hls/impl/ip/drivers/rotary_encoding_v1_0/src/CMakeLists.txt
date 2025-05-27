# ==============================================================
# Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.2 (64-bit)
# Tool Version Limit: 2024.11
# Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
# Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
# 
# ==============================================================
cmake_minimum_required(VERSION 3.15)
project(rotary_encoding)
find_package(common)
collector_create (PROJECT_LIB_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}")
collect (PROJECT_LIB_SOURCES xrotary_encoding.c)
collect (PROJECT_LIB_SOURCES xrotary_encoding_sinit.c)
collect (PROJECT_LIB_SOURCES xrotary_encoding_linux.c)
collect (PROJECT_LIB_SOURCES xrotary_encoding_g.c)
collector_list (_sources PROJECT_LIB_SOURCES)
collector_create (PROJECT_LIB_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}")
collect (PROJECT_LIB_HEADERS xrotary_encoding.h)
collect (PROJECT_LIB_HEADERS xrotary_encoding_hw.h)
collector_list (_headers PROJECT_LIB_HEADERS)
file(COPY ${_headers} DESTINATION ${CMAKE_BINARY_DIR}/include)
include_directories(${CMAKE_BINARY_DIR}/include)
add_library(rotary_encoding STATIC ${_sources})
set_target_properties(rotary_encoding PROPERTIES LINKER_LANGUAGE C)

