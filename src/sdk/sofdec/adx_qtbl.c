/* ADX: the sample values of the 4-bit codes, with 16 bits of fraction. */
#define VALUE(x) ((x) * 65536.0F)
#define ROW(x) VALUE(x), VALUE(x), VALUE(x), VALUE(x)
#define SAME(x) ROW(x), ROW(x), ROW(x), ROW(x)
#define ALL \
    VALUE(0), VALUE(1), VALUE(2), VALUE(3), VALUE(4), VALUE(5), VALUE(6), VALUE(7), VALUE(-8), VALUE(-7), VALUE(-6), \
        VALUE(-5), VALUE(-4), VALUE(-3), VALUE(-2), VALUE(-1)

const float AdxQtblFloat[16] = { ALL };

/* The value of the high half of a byte. */
const float AdxQtblFloat0[256] = {
    SAME(0), SAME(1), SAME(2), SAME(3), SAME(4), SAME(5), SAME(6), SAME(7),
    SAME(-8), SAME(-7), SAME(-6), SAME(-5), SAME(-4), SAME(-3), SAME(-2), SAME(-1),
};

/* The value of the low half of a byte. */
const float AdxQtblFloat1[256] = {
    ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL,
};
