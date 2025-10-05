/* WARNING: Do not include any other libraries here,
 * otherwise you will get an error while running test.py
 * You can still use printf for debugging without including
 * <stdio.h>, although you might get a compiler warning. In general,
 * it's not good practice to ignore compiler warnings, but in this
 * case it's OK.
 *
 * Using printf will interfere with our script capturing the execution results.
 * At this point, you can only test correctness with ./btest.
 * After confirming everything is correct in ./btest, remove the printf
 * and run the complete tests with test.py.
 */

/*
 * bitAnd - x & y using only ~ and |
 * Example: bitAnd(4, 5) = 4
 * Legal ops: ~ |
 * Max ops: 7
 * Difficulty: 1
 */
int bitAnd(int x, int y) {
    return ~(~x | ~y);
}

/*
 * bitXor - x ^ y using only ~ and &
 *   Example: bitXor(4, 5) = 1
 *   Legal ops: ~ &
 *   Max ops: 7
 *   Difficulty: 1
 */
int bitXor(int x, int y) {
    return (~(~x & ~y)) & (~(x & y));
}

/*
 * samesign - Determines if two integers have the same sign.
 *   0 is not positive, nor negative
 *   Example: samesign(0, 1) = 0, samesign(0, 0) = 1
 *            samesign(-4, -5) = 1, samesign(-4, 5) = 0
 *   Legal ops: >> << ! ^ && if else &
 *   Max ops: 12
 *   Difficulty: 2
 *
 * Parameters:
 *   x - The first integer.
 *   y - The second integer.
 *
 * Returns:
 *   1 if x and y have the same sign , 0 otherwise.
 */
int samesign(int x, int y) {
    if (!x && !y)
        return 1;
    else if (!(x && y))
        return 0;
    return !((x >> 31) ^ (y >> 31));
}

/*
 * logtwo - Calculate the base-2 logarithm of a positive integer using bit
 *   shifting. (Think about bitCount)
 *   Note: You may assume that v > 0
 *   Example: logtwo(32) = 5
 *   Legal ops: > < >> << |
 *   Max ops: 25
 *   Difficulty: 4
 */
int logtwo(int v) {
    int r = 0;
    int shift;

    shift = (v >= (1 << 16)) << 4;  // 如果 v >= 2^16, shift = 16，否则 0
    v >>= shift;
    r |= shift;

    shift = (v >= (1 << 8)) << 3;  // 如果 v >= 2^8, shift = 8，否则 0
    v >>= shift;
    r |= shift;

    shift = (v >= (1 << 4)) << 2;  // 如果 v >= 2^4, shift = 4，否则 0
    v >>= shift;
    r |= shift;

    shift = (v >= (1 << 2)) << 1;  // 如果 v >= 2^2, shift = 2，否则 0
    v >>= shift;
    r |= shift;

    shift = (v >= (1 << 1));  // 如果 v >= 2, shift = 1，否则 0
    v >>= shift;
    r |= shift;
    return r;
}

/*
 *  byteSwap - swaps the nth byte and the mth byte
 *    Examples: byteSwap(0x12345678, 1, 3) = 0x56341278
 *              byteSwap(0xDEADBEEF, 0, 2) = 0xDEEFBEAD
 *    Note: You may assume that 0 <= n <= 3, 0 <= m <= 3
 *    Legal ops: ! ~ & ^ | + << >>
 *    Max ops: 17
 *    Difficulty: 2
 */
int byteSwap(int x, int n, int m) {
    int nshift = n << 3;
    int mshift = m << 3;
    int nbyte = (x >> nshift) & 0xFF;
    int mbyte = (x >> mshift) & 0xFF;
    int mask = ~((0xFF << nshift) | (0xFF << mshift));
    int cleared = x & mask;
    int ans = cleared | (nbyte << mshift) | (mbyte << nshift);
    return ans;
}

/*
 * reverse - Reverse the bit order of a 32-bit unsigned integer.
 *   Example: reverse(0xFFFF0000) = 0x0000FFFF reverse(0x80000000)=0x1 reverse(0xA0000000)=0x5
 *   Note: You may assume that an unsigned integer is 32 bits long.
 *   Legal ops: << | & - + >> for while ! ~ (You can define unsigned in this function)
 *   Max ops: 30
 *   Difficulty: 3
 */
unsigned reverse(unsigned v) {
    unsigned ans = 0;
    for (int i = 0; (32 - i); i++) {
        ans |= ((v >> i) & 1) << (31 - i);
    }
    return ans;
}

/*
 * logicalShift - shift x to the right by n, using a logical shift
 *   Examples: logicalShift(0x87654321,4) = 0x08765432
 *   Note: You can assume that 0 <= n <= 31
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 20
 *   Difficulty: 3
 */
int logicalShift(int x, int n) {
    int mask = ~(((1 << 31) >> n) << 1);  
    return (x >> n) & mask;
}

/*
 * leftBitCount - returns count of number of consective 1's in left-hand (most) end of word.
 *   Examples: leftBitCount(-1) = 32, leftBitCount(0xFFF0F0F0) = 12,
 *             leftBitCount(0xFE00FF0F) = 7
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 50
 *   Difficulty: 4
 */
int leftBitCount(int x) {
    int cnt = 0;
    int shift;
    int x_origin = x;

    // 检查高16位
    shift = !(~x >> 16) << 4;  // 如果高16位全1，shift=16
    cnt += shift;
    x <<= shift;

    // 检查高8位
    shift = !(~x >> 24) << 3;
    cnt += shift;
    x <<= shift;

    // 检查高4位
    shift = !(~x >> 28) << 2;
    cnt += shift;
    x <<= shift;

    // 检查高2位
    shift = !(~x >> 30) << 1;
    cnt += shift;
    x <<= shift;

    // 检查最高1位
    cnt += (x >> 31) & 1;

    cnt += !(~x_origin); 
    return cnt;
}

/*
 * float_i2f - Return bit-level equivalent of expression (float) x
 *   Result is returned as unsigned int, but it is to be interpreted as
 *   the bit-level representation of a single-precision floating point values.
 *   Legal ops: if else while for & | ~ + - >> << < > ! ==
 *   Max ops: 30
 *   Difficulty: 4
 */
unsigned float_i2f(int x) {
    unsigned sign, exp, frac, absx;
    int shift, round_mask, round_part, add_round;

    if (x == 0) return 0;          // 特判 0

    sign = x & 0x80000000;         // 取符号位
    absx = (x < 0) ? -x : x;       // 取绝对值

    // 找最高位 1 的位置（MSB）
    shift = 31;
    while ((absx >> shift) == 0)   // 从高位往下找第一个1
        shift = shift - 1;

    exp = shift + 127;             // 阶码 = 偏移量 + 127

    // 对齐到左侧，使最高位移到 bit31
    absx = absx << (31 - shift);

    // 取出 fraction（去掉最高位1）
    frac = (absx >> 8) & 0x7FFFFF; // 取 23 位

    // rounding 部分：看第 8 位以下的 bits
    round_mask = 0xFF;             // 低 8 位用于判断舍入
    round_part = absx & round_mask;

    // 舍入到偶数（即 IEEE754 round-to-even）
    add_round = 0;
    if (round_part > 0x80)
        add_round = 1;
    else if (round_part == 0x80) {
        if (frac & 1)
            add_round = 1;
    }

    frac = frac + add_round;

    // 进位溢出
    if (frac >> 23) {
        frac = 0;
        exp = exp + 1;
    }

    return sign | (exp << 23) | frac;                         
}


/*
 * floatScale2 - Return bit-level equivalent of expression 2*f for
 *   floating point argument f.
 *   Both the argument and result are passed as unsigned int's, but
 *   they are to be interpreted as the bit-level representation of
 *   single-precision floating point values.
 *   When argument is NaN, return argument
 *   Legal ops: & >> << | if > < >= <= ! ~ else + ==
 *   Max ops: 30
 *   Difficulty: 4
 */
unsigned floatScale2(unsigned uf) {
    unsigned sign = uf & 0x80000000;
    unsigned exp  = (uf >> 23) & 0xFF;
    unsigned frac = uf & 0x7FFFFF;

    // 1. NaN or Infinity → return uf
    if (exp == 0xFF)
        return uf;

    // 2. Denormalized number → shift frac
    if (exp == 0) {
        frac = frac << 1;
        // 如果左移后溢出到第24位，变成规格化
        if (frac & 0x800000) {
            exp = 1;
            frac = frac & 0x7FFFFF;
        }
    } else {
        // 3. Normalized number → exponent + 1
        exp = exp + 1;
        // 如果溢出到255，表示∞
        if (exp == 0xFF)
            frac = 0;
    }

    return sign | (exp << 23) | frac;
}

/*
 * float64_f2i - Convert a 64-bit IEEE 754 floating-point number to a 32-bit signed integer.
 *   The conversion rounds towards zero.
 *   Note: Assumes IEEE 754 representation and standard two's complement integer format.
 *   Parameters:
 *     uf1 - The lower 32 bits of the 64-bit floating-point number.
 *     uf2 - The higher 32 bits of the 64-bit floating-point number.
 *   Returns:
 *     The converted integer value, or 0x80000000 on overflow, or 0 on underflow.
 *   Legal ops: >> << | & ~ ! + - > < >= <= if else
 *   Max ops: 60
 *   Difficulty: 3
 */
int float64_f2i(unsigned uf1, unsigned uf2) {
    unsigned sign = uf2 >> 31;
    unsigned exp  = (uf2 >> 20) & 0x7FF;    // 11位指数
    unsigned frac_hi = uf2 & 0xFFFFF;
    unsigned frac_lo = uf1;
    int bias = 1023;
    int e = exp + (~bias + 1);              // e = exp - bias

    // 检查是否为 NaN 或 Inf
    int is_nan_inf = !(exp + (~0x7FF + 1)); // exp == 0x7FF
    if (is_nan_inf) return 0x80000000;

    // 非规格化或 <1
    if (!exp | (e < 0)) return 0;

    // 拼接尾数：取高 32 位模拟 52 位尾数
    unsigned frac = (frac_hi << 11) | (frac_lo >> 21);
    frac = frac | (1 << 31);  

    // 溢出判断
    if (e > 31) return 0x80000000;

    unsigned val;
    if (e > 31)
        val = frac << (e - 31);
    else
        val = frac >> (31 - e);

    // 加上符号
    if (sign)
        return ~val + 1;
    return val;
}

/*
 * floatPower2 - Return bit-level equivalent of the expression 2.0^x
 *   (2.0 raised to the power x) for any 32-bit integer x.
 *
 *   The unsigned value that is returned should have the identical bit
 *   representation as the single-precision floating-point number 2.0^x.
 *   If the result is too small to be represented as a denorm, return
 *   0. If too large, return +INF.
 *
 *   Legal ops: < > <= >= << >> + - & | ~ ! if else &&
 *   Max ops: 30
 *   Difficulty: 4
 */
unsigned floatPower2(int x) {
    int exp, frac;
    unsigned result;

    // 太大：超过最大指数 127 → 返回 +INF
    if (x > 127)
        return 0x7F800000;

    // 太小：小于最小非规格化指数 -149 → 返回 0
    if (x < -149)
        return 0;

    // 规格化数
    if (x >= -126) {
        exp = x + 127;           // 加上偏移
        result = exp << 23;      // 放到 exponent 位
    } 
    // 非规格化数（-149 <= x < -126）
    else {
        frac = 1 << (x + 149);   // 在尾数部分放1
        result = frac;
    }

    return result;
}
