module test_vectorize;
  reg [7:0] g [0:31];
  reg [7:0] k [0:31];
  reg [7:0] h [0:31];
  reg [7:0] result [0:31];
  
  integer i;
  reg clk;
  reg enable;
  
  // 测试用例1：按位与操作
  initial begin
    for (i = 0; i < 32; i = i + 1) begin
      h[i] = g[i] & k[i];
    end
  end
  
  // 测试用例2：按位或操作
  always @(*) begin
    for (i = 0; i < 32; i = i + 1) begin
      result[i] = g[i] | k[i];
    end
  end
  
  // 测试用例3：按位异或操作
  always @(posedge clk) begin
    if (enable) begin
      for (i = 0; i < 32; i = i + 1) begin
        result[i] = g[i] ^ k[i];
      end
    end
  end
  
  // 一些初始值设置
  initial begin
    for (i = 0; i < 32; i = i + 1) begin
      g[i] = i;
      k[i] = 32 - i;
    end
  end
  
endmodule