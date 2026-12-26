/* Hitachi SH C runtime member _ctype: the class bits of each character. Those from 128 up have none. */
#define U 0x01 /* upper case */
#define L 0x02 /* lower case */
#define D 0x04 /* digit */
#define B 0x08 /* blank */
#define P 0x10 /* punctuation */
#define C 0x20 /* control */
#define S 0x40 /* white space */
#define X 0x80 /* hexadecimal digit */

const unsigned char _ctype[256] = {
    C, C, C, C, C, C, C, C,
    C, S|C, S|C, S|C, S|C, S|C, C, C,
    C, C, C, C, C, C, C, C,
    C, C, C, C, C, C, C, C,
    S|B, P, P, P, P, P, P, P,
    P, P, P, P, P, P, P, P,
    X|D, X|D, X|D, X|D, X|D, X|D, X|D, X|D,
    X|D, X|D, P, P, P, P, P, P,
    P, X|U, X|U, X|U, X|U, X|U, X|U, U,
    U, U, U, U, U, U, U, U,
    U, U, U, U, U, U, U, U,
    U, U, U, P, P, P, P, P,
    P, X|L, X|L, X|L, X|L, X|L, X|L, L,
    L, L, L, L, L, L, L, L,
    L, L, L, L, L, L, L, L,
    L, L, L, P, P, P, P, C
};
