// 数值管理类
class NumberManager;
    // 存储的数值
    int value;

    // 构造函数
    function new(int initial_value);
        value = initial_value;
    endfunction

    // 计算平方
    function int square();
        return value * value;
    endfunction

    // 计算立方
    function int cube();
        return value * value * value;
    endfunction

    // 设置新值
    function void set_value(int new_value);
        value = new_value;
    endfunction

    // 获取保存的值
    function int get_value();
        return value;
    endfunction
endclass

// 嵌套模块示例
module CalculationModule(input logic clk, input logic [7:0] data_in, input logic reset, output logic [15:0] square_out, output logic [15:0] cube_out);
    // 内部NumberManager实例
    NumberManager nm;

    // 初始化NumberManager
    initial begin
        nm = new(data_in);  // 使用初始输入值创建NumberManager实例
    end

    always_ff @(posedge clk or posedge reset) begin
        if (reset) begin
            nm.set_value(0); // 重置数值
            square_out <= 0;
            cube_out <= 0;
        end else begin
            nm.set_value(data_in); // 更新输入值
            square_out <= nm.square(); // 计算平方
            cube_out <= nm.cube(); // 计算立方
        end
    end
endmodule

// 顶层模块
module MainModule(input logic clk, input logic reset, input logic [7:0] data_in);
    logic [15:0] square_result;
    logic [15:0] cube_result;

    // 实例化 CalculationModule
    CalculationModule calc_inst(
        .clk(clk),
        .data_in(data_in),
        .reset(reset),
        .square_out(square_result),
        .cube_out(cube_result)
    );

    // 显示结果
    initial begin
        $monitor("Time: %0t | Input: %0d | Square: %0d | Cube: %0d",
                  $time, data_in, square_result, cube_result);
    end

endmodule

// 测试基准
module Testbench;
    logic clk;
    logic reset;
    logic [7:0] data_in;

    // 实例化主模块
    MainModule main_inst(
        .clk(clk),
        .reset(reset),
        .data_in(data_in)
    );

    // 时钟生成
    initial begin
        clk = 0;
        forever #5 clk = ~clk; // 5时间单位切换一次
    end

    // 测试序列
    initial begin
        reset = 1;
        data_in = 8'd0; // 初始输入

        #10 reset = 0;  // 解除复位
        data_in = 8'd3; // 设置输入值为3
        #10;
        data_in = 8'd4; // 设置输入值为4
        #10;
        data_in = 8'd5; // 设置输入值为5
        #10;

        reset = 1; // 再次复位
        #10;
        $finish; // 结束仿真
    end
endmodule