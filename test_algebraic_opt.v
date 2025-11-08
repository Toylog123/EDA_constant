// SystemVerilog test file for algebraic optimization
// This file tests various algebraic optimizations
// Each test case should be optimized by the algebraic optimizer

module test_algebraic_optimization;
    // Test variables
    logic [31:0] a, b, c, d;
    logic [15:0] e, f;
    logic [7:0] g, h;
    logic [63:0] i, j;
    
    // Results - organized by optimization category
    // Shift operations
    logic [31:0] shift_result1, shift_result2, shift_result3, shift_result4;
    logic [15:0] shift_result5, shift_result6;
    logic [7:0] shift_result7, shift_result8;
    logic [63:0] shift_result9, shift_result10;
    logic [31:0] shift_result11, shift_result12;  // For arithmetic shift
    
    // Arithmetic operations
    logic [31:0] arith_result1, arith_result2, arith_result3, arith_result4;
    logic [31:0] arith_result5, arith_result6, arith_result7, arith_result8;
    logic [31:0] arith_result9, arith_result10, arith_result11, arith_result12;
    logic [31:0] arith_result13, arith_result14, arith_result15, arith_result16;
    logic [31:0] arith_result17, arith_result18, arith_result19, arith_result20;
    
    // Bitwise operations
    logic [31:0] bitwise_result1, bitwise_result2, bitwise_result3;
    logic [31:0] bitwise_result4, bitwise_result5, bitwise_result6;
    logic [31:0] bitwise_result10, bitwise_result11, bitwise_result12;  // For XOR with same variable
    
    // Comparison operations
    logic compare_result1, compare_result2, compare_result3, compare_result4;
    
    // Complex cases
    logic [31:0] complex_result1, complex_result2, complex_result3;
    
    // Logical operations
    logic [31:0] logical_result1, logical_result2, logical_result3, logical_result4;
    
    // Additional bitwise operations
    logic [31:0] bitwise_result7, bitwise_result8, bitwise_result9;
    
    // Unary operations
    logic [31:0] unary_result1, unary_result2, unary_result3, unary_result4;
    logic [31:0] unary_result5, unary_result6, unary_result7, unary_result8;
    
    // Ternary operations
    logic [31:0] ternary_result1, ternary_result2, ternary_result3, ternary_result4;
    logic [31:0] ternary_result5, ternary_result6;
    
    // Complex unary and ternary
    logic [31:0] complex_unary_result1, complex_unary_result2;
    logic [31:0] complex_ternary_result1, complex_ternary_result2;
    
    // ========== Shift Operations ==========
    // Test: a << 0 -> a
    always_comb begin
        shift_result1 = a << 0;  // Should be optimized to: shift_result1 = a;
    end
    
    // Test: a >> 0 -> a
    always_comb begin
        shift_result2 = a >> 0;  // Should be optimized to: shift_result2 = a;
    end
    
    // Test: a << 32 (32-bit integer multiple) -> 0
    always_comb begin
        shift_result3 = a << 32;  // Should be optimized to: shift_result3 = 0;
    end
    
    // Test: a >> 32 (32-bit integer multiple) -> 0
    always_comb begin
        shift_result4 = a >> 32;  // Should be optimized to: shift_result4 = 0;
    end
    
    // Test: e << 16 (16-bit integer multiple) -> 0
    always_comb begin
        shift_result5 = e << 16;  // Should be optimized to: shift_result5 = 0;
    end
    
    // Test: e >> 16 (16-bit integer multiple) -> 0
    always_comb begin
        shift_result6 = e >> 16;  // Should be optimized to: shift_result6 = 0;
    end
    
    // Test: g << 8 (8-bit integer multiple) -> 0
    always_comb begin
        shift_result7 = g << 8;  // Should be optimized to: shift_result7 = 0;
    end
    
    // Test: g >> 8 (8-bit integer multiple) -> 0
    always_comb begin
        shift_result8 = g >> 8;  // Should be optimized to: shift_result8 = 0;
    end
    
    // Test: i << 64 (64-bit integer multiple) -> 0
    always_comb begin
        shift_result9 = i << 64;  // Should be optimized to: shift_result9 = 0;
    end
    
    // Test: i >> 64 (64-bit integer multiple) -> 0
    always_comb begin
        shift_result10 = i >> 64;  // Should be optimized to: shift_result10 = 0;
    end
    
    // Test: Arithmetic shift - a <<< 0 -> a
    always_comb begin
        shift_result11 = a <<< 0;  // Should be optimized to: shift_result11 = a;
    end
    
    // Test: Arithmetic shift - a >>> 0 -> a
    always_comb begin
        shift_result12 = a >>> 0;  // Should be optimized to: shift_result12 = a;
    end
    
    // ========== Arithmetic Operations ==========
    // Test: a + 0 -> a
    always_comb begin
        arith_result1 = a + 0;  // Should be optimized to: arith_result1 = a;
    end
    
    // Test: 0 + a -> a
    always_comb begin
        arith_result2 = 0 + a;  // Should be optimized to: arith_result2 = a;
    end
    
    // Test: a - 0 -> a
    always_comb begin
        arith_result3 = a - 0;  // Should be optimized to: arith_result3 = a;
    end
    
    // Test: a - a -> 0
    always_comb begin
        arith_result4 = a - a;  // Should be optimized to: arith_result4 = 0;
    end
    
    // Test: a * 0 -> 0
    always_comb begin
        arith_result5 = a * 0;  // Should be optimized to: arith_result5 = 0;
    end
    
    // Test: 0 * a -> 0
    always_comb begin
        arith_result6 = 0 * a;  // Should be optimized to: arith_result6 = 0;
    end
    
    // Test: a * 1 -> a
    always_comb begin
        arith_result7 = a * 1;  // Should be optimized to: arith_result7 = a;
    end
    
    // Test: 1 * a -> a
    always_comb begin
        arith_result8 = 1 * a;  // Should be optimized to: arith_result8 = a;
    end
    
    // Test: a / 1 -> a
    always_comb begin
        arith_result9 = a / 1;  // Should be optimized to: arith_result9 = a;
    end
    
    // Test: a / a -> 1
    always_comb begin
        arith_result10 = a / a;  // Should be optimized to: arith_result10 = 1;
    end
    
    // Test: a % 1 -> a
    always_comb begin
        arith_result11 = a % 1;  // Should be optimized to: arith_result11 = a;
    end
    
    // Test: a % a -> 0
    always_comb begin
        arith_result12 = a % a;  // Should be optimized to: arith_result12 = 0;
    end
    
    // ========== Logical Operations ==========
    // Test: Logical OR - 1 || expr -> 1
    always_comb begin
        logical_result1 = 1 || a;  // Should be optimized to: logical_result1 = 1;
    end
    
    // Test: Logical OR - expr || 1 -> 1
    always_comb begin
        logical_result2 = a || 1;  // Should be optimized to: logical_result2 = 1;
    end
    
    // Test: Logical AND - 0 && expr -> 0
    always_comb begin
        logical_result3 = 0 && a;  // Should be optimized to: logical_result3 = 0;
    end
    
    // Test: Logical AND - expr && 0 -> 0
    always_comb begin
        logical_result4 = a && 0;  // Should be optimized to: logical_result4 = 0;
    end
    
    // ========== Bitwise Operations ==========
    // Test: a ^ a -> 0
    always_comb begin
        bitwise_result1 = a ^ a;  // Should be optimized to: bitwise_result1 = 0;
    end
    
    // Test: a ^ 0 -> a
    always_comb begin
        bitwise_result2 = a ^ 0;  // Should be optimized to: bitwise_result2 = a;
    end
    
    // Test: 0 ^ a -> a
    always_comb begin
        bitwise_result3 = 0 ^ a;  // Should be optimized to: bitwise_result3 = a;
    end
    
    // Test: Bitwise AND - 0 & a -> 0
    always_comb begin
        bitwise_result4 = 0 & a;  // Should be optimized to: bitwise_result4 = 0;
    end
    
    // Test: Bitwise AND - a & 0 -> 0
    always_comb begin
        bitwise_result5 = a & 0;  // Should be optimized to: bitwise_result5 = 0;
    end
    
    // Test: Bitwise AND - (-1) & a -> a (全1 & expr -> expr)
    always_comb begin
        bitwise_result6 = (-1) & a;  // Should be optimized to: bitwise_result6 = a;
    end
    
    // Test: Bitwise AND - a & (-1) -> a (expr & 全1 -> expr)
    always_comb begin
        bitwise_result7 = a & (-1);  // Should be optimized to: bitwise_result7 = a;
    end
    
    // Test: Bitwise OR - (-1) | a -> -1 (全1 | expr -> 全1)
    always_comb begin
        bitwise_result8 = (-1) | a;  // Should be optimized to: bitwise_result8 = -1;
    end
    
    // Test: Bitwise OR - a | (-1) -> -1 (expr | 全1 -> 全1)
    always_comb begin
        bitwise_result9 = a | (-1);  // Should be optimized to: bitwise_result9 = -1;
    end
    
    // Test: 0 | a -> a (currently commented out in code)
    // always_comb begin
    //     bitwise_result1 = 0 | a;  // Should be optimized to: bitwise_result1 = a;
    // end
    
    // Test: a | 0 -> a (currently commented out in code)
    // always_comb begin
    //     bitwise_result2 = a | 0;  // Should be optimized to: bitwise_result2 = a;
    // end
    
    // ========== Comparison Operations ==========
    // Test: a == a -> 1 (direct comparison)
    always_comb begin
        compare_result1 = a == a;  // Should be optimized to: compare_result1 = 1;
    end
    
    // Test: a != a -> 0 (direct comparison)
    always_comb begin
        compare_result2 = a != a;  // Should be optimized to: compare_result2 = 0;
    end
    
    // Test: b == b -> 1
    always_comb begin
        compare_result3 = b == b;  // Should be optimized to: compare_result3 = 1;
    end
    
    // Test: b != b -> 0
    always_comb begin
        compare_result4 = b != b;  // Should be optimized to: compare_result4 = 0;
    end
    
    // ========== Complex Cases ==========
    // Test: Multiple optimizations in one expression
    // (a + 0) * 1 -> a
    always_comb begin
        complex_result1 = (a + 0) * 1;  // Should be optimized to: complex_result1 = a;
    end
    
    // Test: Nested optimizations
    // ((a - a) + 0) * 1 -> 0
    always_comb begin
        complex_result2 = ((a - a) + 0) * 1;  // Should be optimized to: complex_result2 = 0;
    end
    
    // Test: Mixed operations
    // (a << 0) + (b * 1) -> a + b
    always_comb begin
        complex_result3 = (a << 0) + (b * 1);  // Should be optimized to: complex_result3 = a + b;
    end
    
    // Test: Multiple same operations in one block
    always_comb begin
        arith_result13 = a - a;     // Should be optimized to: arith_result13 = 0;
        arith_result14 = b - b;     // Should be optimized to: arith_result14 = 0;
        arith_result15 = c - c;     // Should be optimized to: arith_result15 = 0;
    end
    
    // Test: Division and modulo with same variable
    always_comb begin
        arith_result16 = a / a;     // Should be optimized to: arith_result16 = 1;
        arith_result17 = a % a;     // Should be optimized to: arith_result17 = 0;
        arith_result18 = b / b;     // Should be optimized to: arith_result18 = 1;
        arith_result19 = b % b;     // Should be optimized to: arith_result19 = 0;
    end
    
    // Test: XOR with same variable
    always_comb begin
        bitwise_result10 = a ^ a;     // Should be optimized to: bitwise_result10 = 0;
        bitwise_result11 = b ^ b;     // Should be optimized to: bitwise_result11 = 0;
        bitwise_result12 = c ^ c;     // Should be optimized to: bitwise_result12 = 0;
    end
    
    // ========== Unary Operations ==========
    // Test: Logical NOT - !1 -> 0
    always_comb begin
        unary_result1 = !1;  // Should be optimized to: unary_result1 = 0;
    end
    
    // Test: Logical NOT - !0 -> 1
    always_comb begin
        unary_result2 = !0;  // Should be optimized to: unary_result2 = 1;
    end
    
    // Test: Bitwise NOT - ~0 -> -1 (all ones)
    always_comb begin
        unary_result3 = ~0;  // Should be optimized to: unary_result3 = -1;
    end
    
    // Test: Bitwise NOT - ~(-1) -> 0
    always_comb begin
        unary_result4 = ~(-1);  // Should be optimized to: unary_result4 = 0;
    end
    
    // Test: Unary minus - -0 -> 0
    always_comb begin
        unary_result5 = -0;  // Should be optimized to: unary_result5 = 0;
    end
    
    // Test: Unary plus - +a -> a
    always_comb begin
        unary_result6 = +a;  // Should be optimized to: unary_result6 = a;
    end
    
    // Test: Logical NOT with variable - !(a == a) -> 0
    always_comb begin
        unary_result7 = !(a == a);  // Should be optimized to: unary_result7 = 0;
    end
    
    // Test: Logical NOT with variable - !(a != a) -> 1
    always_comb begin
        unary_result8 = !(a != a);  // Should be optimized to: unary_result8 = 1;
    end
    
    // ========== Ternary Operations ==========
    // Test: 1 ? a : b -> a
    always_comb begin
        ternary_result1 = 1 ? a : b;  // Should be optimized to: ternary_result1 = a;
    end
    
    // Test: 0 ? a : b -> b
    always_comb begin
        ternary_result2 = 0 ? a : b;  // Should be optimized to: ternary_result2 = b;
    end
    
    // Test: 1 ? (a + 0) : (b * 0) -> a
    always_comb begin
        ternary_result3 = 1 ? (a + 0) : (b * 0);  // Should be optimized to: ternary_result3 = a;
    end
    
    // Test: 0 ? (a + 0) : (b * 0) -> 0
    always_comb begin
        ternary_result4 = 0 ? (a + 0) : (b * 0);  // Should be optimized to: ternary_result4 = 0;
    end
    
    // Test: (a == a) ? b : c -> b
    always_comb begin
        ternary_result5 = (a == a) ? b : c;  // Should be optimized to: ternary_result5 = b;
    end
    
    // Test: (a != a) ? b : c -> c
    always_comb begin
        ternary_result6 = (a != a) ? b : c;  // Should be optimized to: ternary_result6 = c;
    end
    
    // ========== Complex Unary and Ternary ==========
    // Test: Nested unary operations
    always_comb begin
        complex_unary_result1 = !(!1);  // Should be optimized to: complex_unary_result1 = 1;
        complex_unary_result2 = ~(~0);  // Should be optimized to: complex_unary_result2 = 0;
    end
    
    // Test: Ternary with optimized conditions
    always_comb begin
        complex_ternary_result1 = (a - a) ? b : c;  // Should be optimized to: complex_ternary_result1 = c;
        complex_ternary_result2 = (a / a) ? b : c;  // Should be optimized to: complex_ternary_result2 = b;
    end
    
endmodule

