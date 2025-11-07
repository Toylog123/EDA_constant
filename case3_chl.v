// Copyright (c) 2025 by XEPIC Co., Ltd. ALL RIGHTS RESERVED

module top;
    reg[15999999:0] h;
    reg[13456789:0] g;
    reg[10256987:0] k;
    reg clk;

    initial begin
      clk = 0;
      for (int i = 0; i < 10000000; i++) begin
          g[i] = i % 2;
          k[i] = i % 3;
      end
      #800;
      $display("%b", h[99:0]);
      $finish;
    end

    always @ (posedge clk) begin
      int a,b;
      a=50;
      b=a+60;
      for (int i = 0; i < 10000000; i++) begin
          h[i] = g[i] & k[i];
          h[i]=a+b;
      end
    end

    always #1 clk = ~clk;
endmodule