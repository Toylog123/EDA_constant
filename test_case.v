module constant_assignment_example;

    // 定义一个 wire 类型的信号
    wire [7:0] output_signal; // 8 位宽度的输出信号

    // 使用 assign 语句将常量赋值给 output_signal
    assign output_signal = 8'hFF; // 将 output_signal 赋值为常量 255 (十六进制)

    // 测试初始值
    initial begin
        // 输出结果
        #1; // 等待一个时间单位，确保赋值生效
        $display("Output Signal: %h", output_signal); // 输出输出信号的值
    end
endmodule