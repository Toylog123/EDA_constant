module test_simple_vectorize;
  reg [7:0] g [0:31];
  reg [7:0] k [0:31];
  reg [7:0] h [0:31];
  
  integer i;
  
  // 简单测试：位与操作
  initial begin
    for (i = 0; i < 32; i = i + 1) begin
      h[i] = g[i] & k[i];
    end
  end
endmodule