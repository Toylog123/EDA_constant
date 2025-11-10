module variable_trigger_example (
    input logic [3:0] data_in1,   // 第一个输入信号
    input logic [3:0] data_in2,   // 第二个输入信号
    output logic [4:0] data_out    // 输出信号，如果溢出需要更高位
);

    // 指定变量变化的 always 块
    always @(data_in1, data_in2) begin
        // 当 data_in1 或 data_in2 变化时，data_out 更新为它们的和
        data_out = data_in1 + data_in2; // 计算输入的和
    end

endmodule