// Copyright (c) 2025 by XEPIC Co., Ltd. ALL RIGHTS RESERVED

module top;
    wire[31:0] res1, res2;
    assign res1 = 2 * 3 + 4 - 5;
    assign res2 = (6 * 7 - 2) / 8;

    initial begin
        automatic int g[10];  // 小数组，便于测试循环剥离
        automatic int i = 0;
        automatic int v1 = 123, v2 = 321, v3 = 789, v4 = 987, v5 = 777, v6 = 555, v7 = 333, v8 = 111, v9 = 666, v10 = 520;

        // 使用 while 循环，便于循环剥离优化
        while (i < 10) begin
            // 简化表达式，避免语法错误
            if (i == 0) begin
                g[i] = v1 + v2;
            end else if (i == 1) begin
                g[i] = v3 - v4;
            end else if (i == 2) begin
                g[i] = v5 * v6;
            end else if (i == 3) begin
                g[i] = v7 / v8;
            end else if (i == 4) begin
                g[i] = v9 & v10;
            end else if (i == 5) begin
                g[i] = v1 | v2;
            end else if (i == 6) begin
                g[i] = v3 ^ v4;
            end else if (i == 7) begin
                g[i] = v5 << 2;
            end else if (i == 8) begin
                g[i] = v6 >> 3;
            end else if (i == 9) begin
                g[i] = v7 % 4;
            end
            i = i + 1;  // 步长
        end
        
        $display("g[0]: %d", g[0]);
        $display("g[9]: %d", g[9]);
    end
endmodule