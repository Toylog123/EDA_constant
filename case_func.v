module global_variable_example;

    // 声明全局变量
    int global_counter;  // 全局计数器，初始值为 0，默认为整型

    // 计算平方的函数
    function int square(int x);
        return x * x;  // 返回 x 的平方
    endfunction

    // 局部变量
    int a, b, c;

    // 初始化过程
    initial begin
        global_counter = 0;  // 初始化全局变量

        a = 10;

        // 初始 b 和 c 的计算将转移到 always_comb
        //c = 0;  // 初始化 c

        $display("Initial Global Counter: %d", global_counter);

        // 调用 square 函数并更新全局变量
        global_counter = square(5);
        $display("Global Counter after square(5): %d", global_counter);

        // 通过一个简单的循环来增加计数器
        for (int i = 1; i <= 3; i++) begin
            global_counter += i; // 更新全局变量
            // 确保在 cycle 之后计算 c 的新值
            // 这个地方计算在循环中，但显示不需要处理
        end

        // 这里添加延迟和显示的代码
        #10;
        $display("Global Counter : %d", global_counter);
    end

    // 使用 always_comb 计算组合逻辑
    always_comb begin
        // 计算 b 和 c，根据 current global_counter 输出
        b = 20 + global_counter; // b 根据 global_counter 计算
        c = b + a;               // c 的值依赖于 b 和 a
    end

    // 始终过程 (用于模拟其他信号或行为)
    always begin
        #10;  // 每 10 时间单位
        global_counter++;  // 每次在此过程内增加全局计数器
        // 由于全局变量在此处改变，意味着 b 和 c 的值也会在 always_comb 中自动更新
        $display("Global Counter in always block: %d", global_counter);
    end

endmodule