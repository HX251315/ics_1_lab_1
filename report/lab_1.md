# datalab 报告

姓名：胡翔
学号：2024201464
| 总分 | bitAnd | bitXor | samesign | logtwo | byteSwap | reverse | logicalShift | leftBitCount | float_i2f | floatScale2 | float64_f2i | floatPower2 |
|37     | 1     | 1     | 2     | 4     | 4     | 3     | 3     | 4     | 4     | 4     | 3     | 4     |
test 截图：

![image-20230501161052617](img/testpass_1.png)

## 解题报告

### 亮点

1. samesign

    将0这个特殊情况进行处理，巧妙运用^符号，通过适当分类将问题简化。

2. reverse

    将转换过程一般化，进而用for循环解决问题

3. logicalShift

    适当运用&和>>位运算符，将问题简化

### bitAnd

```c
int bitAnd(int x, int y) {
    return ~(~x | ~y);
}

```
根据德摩根律得出

### bitXor

```c
int bitXor(int x, int y) {
    return (~(~x & ~y)) & (~(x & y));
}
```
x^y = (x&~y) | (~x&y)
    = (x|~x)&(x|y)&(~y|~x)&(~y|y)
    = (x|y)&(~x|~y)
    = ~(~x & ~y) & (~(x & y))

### samesign

```c
int samesign(int x, int y) {
    if (!x && !y)
        return 1;
    else if (!(x && y))
        return 0;
    return !((x >> 31) ^ (y >> 31));
}
```
分为x=0,y=0;x,y有一个为0，另一个非0；x,y都不为0三种情况，第一种情况，!x和!y都为1，且另两种情况不符合所以return 1;仅有一个为0时，x&&y为0，但必须排除全为0的情况，所以放第二个;都不为0时，可以通过符号位判断；

### logtwo

```c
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
```
该问题可转化为除符号位外最左边的1是哪一位，找n就是找x使得2^n<=2^x<2^(n+1),利用二分法不断右移可得到答案，由于最后会考虑shift = (v >= (1 << 1))，因此奇数也是可以得到正确答案的。

### byteSwap

```c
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
```
由于1个字节有8位，所以将n和m乘以8，然后将要移动的部分通过0xFF摘取出来，再填充到一个新框架中即可。

### reverse

```c
unsigned reverse(unsigned v) {
    unsigned ans = 0;
    for (int i = 0; (32 - i); i++) {
        ans |= ((v >> i) & 1) << (31 - i);
    }
    return ans;
}
```
利用for循环，自右向左逐一取出x的最后一位，并再左移对称位数，将结果加到ans中即可。

### logicalShift

```c
int logicalShift(int x, int n) {
    int mask = ~(((1 << 31) >> n) << 1);  
    return (x >> n) & mask;
}
``` 
问题关键在于解决有符号数x右移过程中符号位复制重复的问题，通过构造mask模拟x右移过程中符号位的变化，再取反，再与x进行&运算即可。

### leftBitCount

```c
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
```
总的思路像二分法，每次检查较高位的一半，若全是1则移除这一部分，直到最后一位，但这样会漏掉-1这种全是1的情况，因此最后要加上!(~x_origin)，由于x在这个过程中改变了，所以需要保存初始值x_origin。


### float_i2f

```c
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

    exp = shift + 127;             // 阶码 = 偏移量 + 127（bias）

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
```
首先判断x是否为0，若为0则直接返回0；然后取符号位和绝对值；得到指数E,接着找到最高位1的位置，将最高位左移到32位处的位置；然后取出fraction部分，通过后8位（一共32位，化为科学计数法后，除去整数部分1位，尾数部分需要23位，故取最后8位判断）并判断是否需要舍入，若需要舍入则加1；最后判断是否溢出，若溢出则将fraction置为0，并加1到exp中。

### float_f2i

```c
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
```
首先由于uf在计算机中已经是位表示，所以*2只需调整s,exp,frac即可，且它们可以直接取出，通过exp判断uf是否为NaN或Infinity，若是则直接返回uf；然后判断uf是否为规格化数，若是则直接将指数加1，若溢出则将fraction置为0；若uf为非规格化数，则将fraction左移1位，若左移后溢出到第24位，变成规格化，则将exp置为1，并将frac取余下部分即可。

### float_f2i

```c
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
```
首先判断uf1,uf2是否为NaN或Inf，若是则直接返回0x80000000；然后判断uf1,uf2是否为非规格化数或小于1，若是则直接返回0；然后拼接尾数，取uf2尾数部分的20位和uf1的高11位模拟52位尾数，并加上整数部分的1（已是规格化数）；然后判断是否溢出，若溢出则将val左移(E-31)位，否则将val右移(31-E)位(E为指数)；最后根据符号位正负转化即可。

### floatPower2

```c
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
```
2^x^ = 1.0 * 2^x^,E = x因此指数部分直接加x即可，若x大于127(规格化数最大指数127)，则溢出，返回+INF；若x小于-149则小于最小非规格化数，返回0；若为规格化数，frac = 0,只需exp即可。若x在-126到-149之间（非规格化数），则将1左移(x+149)位（frac = 小数部分*(2^23^) *(2^(1-bias)^)），放在尾数部分即可。
## 总结
花费了很多时间，刚开始非常吃力，建议设置一些难度递进更慢的题组
## 参考资料
[参考网址](https://arthals.ink/blog/data-lab#leftbitcount)