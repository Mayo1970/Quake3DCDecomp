/* CRI utility: a * b / c with a 64-bit product, saturated on overflow and on a zero divisor. */
typedef long Sint32;
typedef unsigned long Uint32;

typedef struct {
    Uint32 high;
    Uint32 low;
} Uint64Pair;

void UTY_Dmulu(Uint32 a, Uint32 b, Uint64Pair *product);
Uint32 UTY_Div64u(Uint32 high, Uint32 low, Uint32 divisor);

Sint32 UTY_MulAbDivC(Sint32 a, Sint32 b, Sint32 c)
{
    Uint64Pair product;
    Sint32 sign = 1;
    Sint32 limit;
    Sint32 quotient;
    Uint32 high;
    Uint32 low;

    if (a < 0) {
        a = -a;
        sign = -1;
    }
    if (b < 0) {
        b = -b;
        sign = -sign;
    }
    if (c < 0) {
        c = -c;
        sign = -sign;
    }
    if (sign > 0) {
        limit = 0x7fffffff;
    } else {
        limit = 0x80000000;
    }
    if (c == 0) {
        return limit;
    }
    UTY_Dmulu(a, b, &product);
    high = product.high;
    low = product.low;
    if (high >= (Uint32)c) {
        return limit;
    }
    quotient = UTY_Div64u(high, low, c);
    if (sign < 0) {
        quotient = -quotient;
    }
    return quotient;
}
