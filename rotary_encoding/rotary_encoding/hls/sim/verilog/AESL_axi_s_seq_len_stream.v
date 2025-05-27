// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.2 (64-bit)
// Tool Version Limit: 2024.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================

`timescale 1 ns / 1 ps

`define TV_IN_seq_len_stream_TDATA "../tv/cdatafile/c.rotary_encoding.autotvin_seq_len_stream.dat"

`define AUTOTB_TRANSACTION_NUM 3

module AESL_axi_s_seq_len_stream (
    input clk,
    input reset,
    output [8 - 1:0] TRAN_seq_len_stream_TDATA,
    output TRAN_seq_len_stream_TVALID,
    input TRAN_seq_len_stream_TREADY,
    input ready,
    input done,
    output [31:0] transaction);

    wire TRAN_seq_len_stream_TVALID_temp;
    wire seq_len_stream_TDATA_full;
    wire seq_len_stream_TDATA_empty;
    reg seq_len_stream_TDATA_write_en;
    reg [8 - 1:0] seq_len_stream_TDATA_write_data;
    reg seq_len_stream_TDATA_read_en;
    wire [8 - 1:0] seq_len_stream_TDATA_read_data;
    
    fifo #(2, 8) fifo_seq_len_stream_TDATA (
        .reset(1'b0),
        .write_clock(clk),
        .write_en(seq_len_stream_TDATA_write_en),
        .write_data(seq_len_stream_TDATA_write_data),
        .read_clock(clk),
        .read_en(seq_len_stream_TDATA_read_en),
        .read_data(seq_len_stream_TDATA_read_data),
        .full(seq_len_stream_TDATA_full),
        .empty(seq_len_stream_TDATA_empty));
    
    always @ (*) begin
        seq_len_stream_TDATA_write_en <= 0;
        seq_len_stream_TDATA_read_en <= TRAN_seq_len_stream_TREADY & TRAN_seq_len_stream_TVALID;
    end
    
    assign TRAN_seq_len_stream_TDATA = seq_len_stream_TDATA_read_data;
    assign TRAN_seq_len_stream_TVALID = TRAN_seq_len_stream_TVALID_temp;

    
    assign TRAN_seq_len_stream_TVALID_temp = ~(seq_len_stream_TDATA_empty);
    
    function is_blank_char(input [7:0] in_char);
        if (in_char == " " || in_char == "\011" || in_char == "\012" || in_char == "\015") begin
            is_blank_char = 1;
        end else begin
            is_blank_char = 0;
        end
    endfunction
    
    function [191:0] read_token(input integer fp);
        integer ret;
        begin
            read_token = "";
                    ret = 0;
                    ret = $fscanf(fp,"%s",read_token);
        end
    endfunction
    
    function [191:0] rm_0x(input [191:0] token);
        reg [191:0] token_tmp;
        integer i;
        begin
            token_tmp = "";
            for (i = 0; token[15:0] != "0x"; token = token >> 8) begin
                token_tmp = (token[7:0] << (8 * i)) | token_tmp;
                i = i + 1;
            end
            rm_0x = token_tmp;
        end
    endfunction
    
    reg [31:0] transaction_load_seq_len_stream_TDATA;
    
    assign transaction = transaction_load_seq_len_stream_TDATA;
    
    initial begin : AXI_stream_driver_seq_len_stream_TDATA
        integer fp;
        reg [191:0] token;
        reg [8 - 1:0] data;
        reg [191:0] data_integer;
        reg [8 * 5:1] str;
        integer ret;
        
        transaction_load_seq_len_stream_TDATA = 0;
        fifo_seq_len_stream_TDATA.clear();
        wait (reset === 1);
        fp = $fopen(`TV_IN_seq_len_stream_TDATA, "r");
        if (fp == 0) begin
            $display("ERROR: Failed to open file \"%s\"!", `TV_IN_seq_len_stream_TDATA);
            $finish;
        end
        token = read_token(fp);
        if (token != "[[[runtime]]]") begin
            $display("ERROR: token %s != [[[runtime]]]", token);
            $finish;
        end
        token = read_token(fp); // read 1st "[[transaction]]"
        forever begin
            @ (negedge clk);
            if (ready == 1) begin
                if (token != "[[[/runtime]]]") begin
                    if (token != "[[transaction]]") begin
                        $display("ERROR: token %s != [[[transaction]]]", token);
                        $finish;
                    end
                    token = read_token(fp); // skip transaction number
                    fifo_seq_len_stream_TDATA.clear();
                    token = read_token(fp);
                    while (token != "[[/transaction]]") begin
                        if (fifo_seq_len_stream_TDATA.full) begin
                            $display("ERROR: FIFO is full");
                            $finish;
                        end
                        ret = $sscanf(rm_0x(token), "%x", data_integer);
                        data = data_integer;
                        fifo_seq_len_stream_TDATA.push(data);
                        token = read_token(fp);
                    end
                    token = read_token(fp);
                end else begin
                    if (fp != 0) begin
                        $fclose(fp);
                        fp = 0;
                    end
                end
                transaction_load_seq_len_stream_TDATA = transaction_load_seq_len_stream_TDATA + 1;
            end
        end
    end

endmodule
