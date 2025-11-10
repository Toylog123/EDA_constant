module euclidean_distance_example;

    // 定义函数，输入两个点的坐标，返回计算出的距离
    function real euclidean_distance(input real x1, input real y1, input real x2, input real y2);
        begin
            // 计算欧几里得距离
            euclidean_distance = sqrt((x2 - x1)**2 + (y2 - y1)**2);
        end
    endfunction

    // 测试代码
    initial begin
        real dist;

        // 调用函数并获取结果
        dist = euclidean_distance(1.0, 2.0, 4.0, 6.0);

        // 显示结果
        $display("The distance between (1.0, 2.0) and (4.0, 6.0) is: %0f", dist); // 输出: The distance between (1.0, 2.0) and (4.0, 6.0) is: 5.000000
    end
endmodule