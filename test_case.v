module traffic_light_controller (
    input logic [1:0] signal,  // 2-bit input signal
    output logic red,          // Red light output
    output logic yellow,       // Yellow light output
    output logic green         // Green light output
);

always_comb begin
    // 默认状态为全灯熄灭
    red = 0;
    yellow = 0;
    green = 0;

    case (signal)
        2'b00: begin
            red = 1;     // 信号为 00 时，红灯亮
        end
        2'b01: begin
            yellow = 1;  // 信号为 01 时，黄灯亮
        end
        2'b10: begin
            green = 1;   // 信号为 10 时，绿灯亮
        end
        default: begin
            // 未定义的信号状态，红灯亮
            red = 1;     
        end
    endcase
end

endmodule