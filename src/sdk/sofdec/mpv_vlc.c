/* CRI MPV: builds the lookup tables for the variable length codes of MPEG-1 video. */
#define NULL 0
#define FALSE 0
#define LONGWORDS(table) (sizeof(table) / 4)
#define WORK_SIZE 1456
#define SMALL_TABLES (sizeof(mpvvlt_run_level_8) + sizeof(mpvvlt_run_level_4) + sizeof(mpvvlt_run_level_2) + \
                      sizeof(mpvvlt_run_level_1) + sizeof(mpvvlt_run_level_0a) + sizeof(mpvvlt_run_level_0b) + \
                      sizeof(mpvvlt_run_level_0c) + sizeof(mpvvlt_y_dcsiz) + sizeof(mpvvlt_c_dcsiz) + \
                      sizeof(mpvvlt_motion_0) + sizeof(mpvvlt_motion_1) + sizeof(mpvvlt_p_mbtype) + \
                      sizeof(mpvvlt_b_mbtype))

/* Macroblock type flags. TYPED means that an address code already holds the type code after it. */
#define INTRA 0x01
#define PATTERN 0x02
#define BACK 0x04
#define FORWARD 0x08
#define QUANT 0x10
#define TYPED 0x20

#define STUFFING 34
#define ESCAPE 35
#define INVALID 36
#define NO_MOTION 0x7f
#define LEVEL_ESCAPE 64

/* Table entries. bits is always the length of the code. */
#define STEP(step) ((step) << 4)
#define ADDRESS(step, bits, flags) ((Sint16)(STEP(step) | (((flags) << 10) | (bits))))
#define TYPE(flags, bits) ((Sint16)(((flags) << 8) | (bits)))
#define MOTION(code, bits) ((Sint16)((Uint8)(code) | ((bits) << 8)))
#define CBP(pattern, bits) ((Sint16)((((((pattern) << 6) | (pattern)) & 0xff) << 8) | (bits)))
#define DC_SIZE(size, bits) ((Sint8)(((size) << 4) | (bits)))
#define LEVEL(run, level) (((level) << 8) | (run))
#define LEVEL_BITS(run, level, bits) (((bits) << 16) | LEVEL(run, level))

#define PUT(entry) *out++ = entry
#define PUT_VALUE(entry) value = entry; *out++ = value
#define REPEAT(i, count) for (i = count; i != 0; i--) { *out++ = value; }
#define FILL(i, count, entry) value = entry; REPEAT(i, count)
#define FILL_ONE(i, entry) value = entry; for (i = 1; i > 0;) { *out++ = value, i--; }
#define FILL_UP(count, entry) for (i = 0; i < count; i++) { *out++ = entry; }
#define FILL_DOWN(count, entry) for (i = count; i > 0; i--) { *out++ = entry; }
#define COPY_DOWN(table, type, src) \
    end -= sizeof(src); \
    table = (const type *)end; \
    UTY_MemcpyDword((Uint32 *)table, (const Uint32 *)src, LONGWORDS(src))

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

/* Run and level by the number of leading zero bits of the code. */
const Uint16 mpvvlt_run_level_0c[16] = {
    LEVEL(1, 18), LEVEL(1, 17), LEVEL(1, 16), LEVEL(1, 15), LEVEL(6, 3), LEVEL(16, 2), LEVEL(15, 2), LEVEL(14, 2),
    LEVEL(13, 2), LEVEL(12, 2), LEVEL(11, 2), LEVEL(31, 1), LEVEL(30, 1), LEVEL(29, 1), LEVEL(28, 1), LEVEL(27, 1),
};
const Uint16 mpvvlt_run_level_0b[16] = {
    LEVEL(0, 40), LEVEL(0, 39), LEVEL(0, 38), LEVEL(0, 37), LEVEL(0, 36), LEVEL(0, 35), LEVEL(0, 34), LEVEL(0, 33),
    LEVEL(0, 32), LEVEL(1, 14), LEVEL(1, 13), LEVEL(1, 12), LEVEL(1, 11), LEVEL(1, 10), LEVEL(1, 9), LEVEL(1, 8),
};
const Uint16 mpvvlt_run_level_0a[16] = {
    LEVEL(0, 31), LEVEL(0, 30), LEVEL(0, 29), LEVEL(0, 28), LEVEL(0, 27), LEVEL(0, 26), LEVEL(0, 25), LEVEL(0, 24),
    LEVEL(0, 23), LEVEL(0, 22), LEVEL(0, 21), LEVEL(0, 20), LEVEL(0, 19), LEVEL(0, 18), LEVEL(0, 17), LEVEL(0, 16),
};
const Uint16 mpvvlt_run_level_1[16] = {
    LEVEL(10, 2), LEVEL(9, 2), LEVEL(5, 3), LEVEL(3, 4), LEVEL(2, 5), LEVEL(1, 7), LEVEL(1, 6), LEVEL(0, 15),
    LEVEL(0, 14), LEVEL(0, 13), LEVEL(0, 12), LEVEL(26, 1), LEVEL(25, 1), LEVEL(24, 1), LEVEL(23, 1), LEVEL(22, 1),
};
const Uint16 mpvvlt_run_level_2[16] = {
    LEVEL(0, 11), LEVEL(8, 2), LEVEL(4, 3), LEVEL(0, 10), LEVEL(2, 4), LEVEL(7, 2), LEVEL(21, 1), LEVEL(20, 1),
    LEVEL(0, 9), LEVEL(19, 1), LEVEL(18, 1), LEVEL(1, 5), LEVEL(3, 3), LEVEL(0, 8), LEVEL(6, 2), LEVEL(17, 1),
};
const Uint16 mpvvlt_run_level_4[8] = {
    LEVEL(16, 1), LEVEL(5, 2), LEVEL(0, 7), LEVEL(2, 3), LEVEL(1, 4), LEVEL(15, 1), LEVEL(14, 1), LEVEL(4, 2),
};

/* The decoder reads the tables through these pointers, which can point to a copy in fast memory. */
const Sint16 *mpvvlc_mbai_i_0;
const Sint16 *mpvvlc_mbai_i_1;
const Sint16 *mpvvlc_mbai_p_0;
const Sint16 *mpvvlc_mbai_p_1;
const Sint16 *mpvvlc_mbai_b_0;
const Sint16 *mpvvlc_mbai_b_1;
const Sint16 *mpvvlc_p_mbtype;
const Sint16 *mpvvlc_b_mbtype;
const Sint16 *mpvvlc_motion_0;
const Sint16 *mpvvlc_motion_1;
const Sint16 *mpvvlc_cbp;
const Uint8 *mpvvlc_y_dcsiz;
const Uint8 *mpvvlc_c_dcsiz;
const Uint16 *mpvvlc_run_level_0c;
const Uint16 *mpvvlc_run_level_0b;
const Uint16 *mpvvlc_run_level_0a;
const Uint16 *mpvvlc_run_level_1;
const Uint16 *mpvvlc_run_level_2;
const Uint16 *mpvvlc_run_level_4;
const Uint32 *mpvvlc_run_level_8;

Sint16 mpvvlt_mbai_i_0[256];
Sint16 mpvvlt_mbai_i_1[64];
Sint16 mpvvlt_mbai_p_0[128];
Sint16 mpvvlt_mbai_p_1[32];
Sint16 mpvvlt_mbai_b_0[128];
Sint16 mpvvlt_mbai_b_1[32];
Sint16 mpvvlt_p_mbtype[32];
Sint16 mpvvlt_b_mbtype[64];
Sint16 mpvvlt_motion_0[128];
Sint16 mpvvlt_motion_1[32];
Sint16 mpvvlt_cbp[512];
Sint8 mpvvlt_y_dcsiz[128];
Sint8 mpvvlt_c_dcsiz[128];
Uint32 mpvvlt_run_level_8[128];

void UTY_MemcpyDword(Uint32 *dst, const Uint32 *src, Uint32 count);
void mpvvlc_InitMbaiIpic(void);
void mpvvlc_InitMbaiPpic(void);
void mpvvlc_InitMbaiBpic(void);
void mpvvlc_InitMbTypePpic(void);
void mpvvlc_InitMbTypeBpic(void);
void mpvvlc_InitMotion(void);
void mpvvlc_InitCbp(void);
Sint16 *mpvvlc_InitCbpSub1(Sint16 *out);
Sint16 *mpvvlc_InitCbpSub2(Sint16 *out);
void mpvvlc_InitDcSizY(void);
void mpvvlc_InitDcSizC(void);
void mpvvlc_InitIntRunLevel(void);
void mpvvlc_SetDflPtr(void);
void mpvvlc_SetupVlc(Uint8 *work);
Uint8 *mpvvlc_SetVlcRunLevel(Uint8 *end);
Uint8 *mpvvlc_SetVlcDcSiz(Uint8 *end);
Uint8 *mpvvlc_SetVlcMotion(Uint8 *end);
Uint8 *mpvvlc_SetVlcMbType(Uint8 *end);

Bool MPVVLC_IsVlcSizErr(void)
{
    return FALSE;
}

void MPVVLC_Init(Uint8 *work)
{
    mpvvlc_InitMbaiIpic();
    mpvvlc_InitMbaiPpic();
    mpvvlc_InitMbaiBpic();
    mpvvlc_InitMbTypePpic();
    mpvvlc_InitMbTypeBpic();
    mpvvlc_InitMotion();
    mpvvlc_InitCbp();
    mpvvlc_InitDcSizY();
    mpvvlc_InitDcSizC();
    mpvvlc_InitIntRunLevel();
    mpvvlc_SetDflPtr();
    if (SMALL_TABLES > WORK_SIZE) {
        return;
    }
    if (work != NULL) {
        mpvvlc_SetupVlc(work);
    }
}

void mpvvlc_InitMbai(void)
{
    mpvvlc_InitMbaiIpic();
    mpvvlc_InitMbaiPpic();
    mpvvlc_InitMbaiBpic();
}

/* In the address tables, an entry covers the type code too when the index has enough bits for both. */
void mpvvlc_InitMbaiIpic(void)
{
    Sint16 *out = mpvvlt_mbai_i_0;
    Sint16 value;
    Sint32 i;
    Sint32 j;

    FILL(i, 16, ADDRESS(INVALID, 0, 0));
    FILL(i, 2, ADDRESS(ESCAPE, 11, 0));
    FILL(i, 12, ADDRESS(INVALID, 0, 0));
    FILL(i, 2, ADDRESS(STUFFING, 11, 0));
    FILL(i, 16, ADDRESS(INVALID, 0, 0));
    for (i = 33; i >= 22; i--) {
        FILL_ONE(j, ADDRESS(i, 13, QUANT | INTRA));
        FILL_ONE(j, ADDRESS(i, 12, INTRA));
    }
    for (i = 21; i >= 16; i--) {
        FILL(j, 2, ADDRESS(i, 12, QUANT | INTRA));
        FILL(j, 2, ADDRESS(i, 11, INTRA));
    }
    for (i = 15; i >= 10; i--) {
        FILL(j, 8, ADDRESS(i, 10, QUANT | INTRA));
        FILL(j, 8, ADDRESS(i, 9, INTRA));
    }
    for (i = 9; i >= 8; i--) {
        FILL(j, 16, ADDRESS(i, 9, QUANT | INTRA));
        FILL(j, 16, ADDRESS(i, 8, INTRA));
    }

    out = mpvvlt_mbai_i_1;
    FILL(i, 4, ADDRESS(INVALID, 0, 0));
    for (i = 7; i >= 6; i--) {
        FILL_ONE(j, ADDRESS(i, 7, QUANT | INTRA));
        FILL_ONE(j, ADDRESS(i, 6, INTRA));
    }
    for (i = 5; i >= 4; i--) {
        FILL(j, 2, ADDRESS(i, 6, QUANT | INTRA));
        FILL(j, 2, ADDRESS(i, 5, INTRA));
    }
    for (i = 3; i >= 2; i--) {
        FILL(j, 4, ADDRESS(i, 5, QUANT | INTRA));
        FILL(j, 4, ADDRESS(i, 4, INTRA));
    }
    FILL(i, 16, ADDRESS(1, 3, QUANT | INTRA));
    FILL(i, 16, ADDRESS(1, 2, INTRA));
}

void mpvvlc_InitMbaiPpic(void)
{
    Sint16 *out = mpvvlt_mbai_p_0;
    Sint32 i;
    Sint16 value;

    FILL(i, 8, ADDRESS(INVALID, 0, 0));
    PUT_VALUE(ADDRESS(ESCAPE, 11, 0));
    FILL(i, 6, ADDRESS(INVALID, 0, 0));
    PUT_VALUE(ADDRESS(STUFFING, 11, 0));
    FILL(i, 8, ADDRESS(INVALID, 0, 0));
    i = STEP(33);
    do {
        PUT(i | ADDRESS(0, 11, 0));
        i -= STEP(1);
    } while (i >= STEP(22));
    i = STEP(21);
    do {
        PUT(i | ADDRESS(0, 10, 0));
        PUT(i | ADDRESS(0, 11, TYPED | FORWARD | PATTERN));
        i -= STEP(1);
    } while (i >= STEP(16));
    i = STEP(15);
    do {
        PUT(i | ADDRESS(0, 8, 0));
        PUT(i | ADDRESS(0, 11, TYPED | FORWARD));
        PUT_VALUE(i | ADDRESS(0, 10, TYPED | PATTERN));
        PUT(value);
        PUT_VALUE(i | ADDRESS(0, 9, TYPED | FORWARD | PATTERN));
        PUT(value);
        PUT(value);
        PUT(value);
        i -= STEP(1);
    } while (i >= STEP(10));
    i = STEP(9);
    do {
        PUT(i | ADDRESS(0, 7, 0));
        PUT(i | ADDRESS(0, 7, 0));
        PUT(i | ADDRESS(0, 10, TYPED | FORWARD));
        PUT(i | ADDRESS(0, 10, TYPED | FORWARD));
        PUT(i | ADDRESS(0, 9, TYPED | PATTERN));
        PUT(i | ADDRESS(0, 9, TYPED | PATTERN));
        PUT(i | ADDRESS(0, 9, TYPED | PATTERN));
        PUT(i | ADDRESS(0, 9, TYPED | PATTERN));
        PUT(i | ADDRESS(0, 8, TYPED | FORWARD | PATTERN));
        PUT(i | ADDRESS(0, 8, TYPED | FORWARD | PATTERN));
        PUT(i | ADDRESS(0, 8, TYPED | FORWARD | PATTERN));
        PUT(i | ADDRESS(0, 8, TYPED | FORWARD | PATTERN));
        PUT(i | ADDRESS(0, 8, TYPED | FORWARD | PATTERN));
        PUT(i | ADDRESS(0, 8, TYPED | FORWARD | PATTERN));
        PUT(i | ADDRESS(0, 8, TYPED | FORWARD | PATTERN));
        PUT(i | ADDRESS(0, 8, TYPED | FORWARD | PATTERN));
        i = i - STEP(1);
    } while (i >= STEP(8));

    value = ADDRESS(INVALID, 0, 0);
    out = mpvvlt_mbai_p_1;
    REPEAT(i, 2);
    i = STEP(7);
    do {
        PUT(i | ADDRESS(0, 5, 0));
        i -= STEP(1);
    } while (i >= STEP(6));
    i = STEP(5);
    do {
        PUT(i | ADDRESS(0, 4, 0));
        PUT(i | ADDRESS(0, 5, TYPED | FORWARD | PATTERN));
        i -= STEP(1);
    } while (i >= STEP(4));
    for (i = 3; i >= 2; i--) {
        PUT(ADDRESS(i, 3, 0));
        PUT(ADDRESS(i, 5, TYPED | PATTERN));
        PUT(ADDRESS(i, 4, TYPED | FORWARD | PATTERN));
        PUT(ADDRESS(i, 4, TYPED | FORWARD | PATTERN));
    }
    PUT_VALUE(ADDRESS(1, 1, 0));
    PUT(value);
    PUT_VALUE(ADDRESS(1, 4, TYPED | FORWARD));
    PUT(value);
    PUT_VALUE(ADDRESS(1, 3, TYPED | PATTERN));
    PUT(value);
    PUT(value);
    PUT(value);
    PUT_VALUE(ADDRESS(1, 2, TYPED | FORWARD | PATTERN));
    PUT(value);
    PUT(value);
    PUT(value);
    PUT(value);
    PUT(value);
    PUT(value);
    PUT(value);
}

void mpvvlc_InitMbaiBpic(void)
{
    Sint16 *out = mpvvlt_mbai_b_0;
    Sint32 i;
    Sint32 j;
    Sint16 value;

    FILL(i, 8, ADDRESS(INVALID, 0, 0));
    PUT_VALUE(ADDRESS(ESCAPE, 11, 0));
    FILL(i, 6, ADDRESS(INVALID, 0, 0));
    PUT_VALUE(ADDRESS(STUFFING, 11, 0));
    FILL(i, 8, ADDRESS(INVALID, 0, 0));
    for (i = 33; i >= 22; i--) {
        PUT(ADDRESS(i, 11, 0));
    }
    for (i = 21; i >= 16; i--) {
        for (j = 1; j > 0; j--) {
            PUT(ADDRESS(i, 10, 0));
        }
        for (j = 1; j > 0; j--) {
            PUT(ADDRESS(i, 10, 0));
        }
    }
    for (i = 15; i >= 10; i--) {
        PUT(ADDRESS(i, 8, 0));
        PUT(ADDRESS(i, 8, 0));
        PUT(ADDRESS(i, 11, TYPED | BACK));
        PUT(ADDRESS(i, 11, TYPED | BACK | PATTERN));
        PUT(ADDRESS(i, 10, TYPED | FORWARD | BACK));
        PUT(ADDRESS(i, 10, TYPED | FORWARD | BACK));
        PUT(ADDRESS(i, 10, TYPED | FORWARD | BACK | PATTERN));
        PUT(ADDRESS(i, 10, TYPED | FORWARD | BACK | PATTERN));
    }
    for (i = 9; i >= 8; i--) {
        PUT(ADDRESS(i, 7, 0));
        PUT(ADDRESS(i, 7, 0));
        PUT(ADDRESS(i, 11, TYPED | FORWARD));
        PUT(ADDRESS(i, 11, TYPED | FORWARD | PATTERN));
        PUT(ADDRESS(i, 10, TYPED | BACK));
        PUT(ADDRESS(i, 10, TYPED | BACK));
        PUT(ADDRESS(i, 10, TYPED | BACK | PATTERN));
        PUT(ADDRESS(i, 10, TYPED | BACK | PATTERN));
        PUT(ADDRESS(i, 9, TYPED | FORWARD | BACK));
        PUT(ADDRESS(i, 9, TYPED | FORWARD | BACK));
        PUT(ADDRESS(i, 9, TYPED | FORWARD | BACK));
        PUT(ADDRESS(i, 9, TYPED | FORWARD | BACK));
        PUT(ADDRESS(i, 9, TYPED | FORWARD | BACK | PATTERN));
        PUT(ADDRESS(i, 9, TYPED | FORWARD | BACK | PATTERN));
        PUT(ADDRESS(i, 9, TYPED | FORWARD | BACK | PATTERN));
        PUT(ADDRESS(i, 9, TYPED | FORWARD | BACK | PATTERN));
    }

    out = mpvvlt_mbai_b_1;
    FILL(i, 2, ADDRESS(INVALID, 0, 0));
    for (i = 7; i >= 6; i--) {
        PUT(ADDRESS(i, 5, 0));
    }
    for (i = 5; i >= 4; i--) {
        for (j = 1; j > 0; j--) {
            PUT(ADDRESS(i, 4, 0));
        }
        for (j = 1; j > 0; j--) {
            PUT(ADDRESS(i, 4, 0));
        }
    }
    for (i = 3; i >= 2; i--) {
        PUT(ADDRESS(i, 3, 0));
        PUT(ADDRESS(i, 3, 0));
        PUT(ADDRESS(i, 5, TYPED | FORWARD | BACK));
        PUT(ADDRESS(i, 5, TYPED | FORWARD | BACK | PATTERN));
    }
    PUT_VALUE(ADDRESS(1, 1, 0));
    PUT(value);
    PUT(ADDRESS(1, 5, TYPED | FORWARD));
    PUT(ADDRESS(1, 5, TYPED | FORWARD | PATTERN));
    PUT_VALUE(ADDRESS(1, 4, TYPED | BACK));
    PUT(value);
    PUT_VALUE(ADDRESS(1, 4, TYPED | BACK | PATTERN));
    PUT(value);
    PUT_VALUE(ADDRESS(1, 3, TYPED | FORWARD | BACK));
    PUT(value);
    PUT(value);
    PUT(value);
    PUT_VALUE(ADDRESS(1, 3, TYPED | FORWARD | BACK | PATTERN));
    PUT(value);
    PUT(value);
    PUT(value);
}

void mpvvlc_InitMbType(void)
{
    mpvvlc_InitMbTypePpic();
    mpvvlc_InitMbTypeBpic();
}

/* Original bug: index 0 is not a valid code, but it decodes as the code before it. */
void mpvvlc_InitMbTypePpic(void)
{
    Sint16 *out = mpvvlt_p_mbtype;
    Sint32 i;
    Sint16 value;

    PUT_VALUE(TYPE(QUANT | INTRA, 6));
    PUT_VALUE(TYPE(QUANT | PATTERN, 5));
    PUT_VALUE(TYPE(QUANT | FORWARD | PATTERN, 5));
    PUT_VALUE(TYPE(INTRA, 5));
    FILL(i, 4, TYPE(FORWARD, 3));
    FILL(i, 8, TYPE(PATTERN, 2));
    FILL(i, 16, TYPE(FORWARD | PATTERN, 1));
}

void mpvvlc_InitMbTypeBpic(void)
{
    Sint16 *out = mpvvlt_b_mbtype;
    Sint32 i;
    Sint16 value;

    PUT_VALUE(TYPE(QUANT | FORWARD | BACK | PATTERN | INTRA, 0));
    PUT_VALUE(TYPE(QUANT | INTRA, 6));
    PUT_VALUE(TYPE(QUANT | BACK | PATTERN, 6));
    PUT_VALUE(TYPE(QUANT | FORWARD | PATTERN, 6));
    FILL(i, 2, TYPE(QUANT | FORWARD | BACK | PATTERN, 5));
    FILL(i, 2, TYPE(INTRA, 5));
    FILL(i, 4, TYPE(FORWARD, 4));
    FILL(i, 4, TYPE(FORWARD | PATTERN, 4));
    FILL(i, 8, TYPE(BACK, 3));
    FILL(i, 8, TYPE(BACK | PATTERN, 3));
    FILL(i, 16, TYPE(FORWARD | BACK, 2));
    FILL(i, 16, TYPE(FORWARD | BACK | PATTERN, 2));
}

void mpvvlc_InitMotion(void)
{
    Sint16 *out = mpvvlt_motion_0;
    Sint32 i;
    Sint32 j;
    Sint16 value;
    Sint16 *start;

    FILL(i, 24, MOTION(NO_MOTION, 0));
    i = 16;
    do {
        PUT_VALUE(MOTION(i, 11));
        PUT_VALUE(MOTION(-i, 11));
    } while (--i >= 11);
    i = 10;
    do {
        value = MOTION(i, 10);
        start = out;
        REPEAT(j, 2);
        value = MOTION(-i, 10);
        start = out;
        REPEAT(j, 2);
    } while (--i >= 8);
    i = 7;
    do {
        FILL(j, 8, MOTION(i, 8));
        FILL(j, 8, MOTION(-i, 8));
    } while (--i >= 5);
    FILL(i, 16, MOTION(4, 7));
    FILL(i, 16, MOTION(-4, 7));

    out = mpvvlt_motion_1;
    FILL(i, 2, MOTION(NO_MOTION, 0));
    PUT_VALUE(MOTION(3, 5));
    PUT_VALUE(MOTION(-3, 5));
    FILL(i, 2, MOTION(2, 4));
    FILL(i, 2, MOTION(-2, 4));
    FILL(i, 4, MOTION(1, 3));
    FILL(i, 4, MOTION(-1, 3));
    FILL(i, 16, MOTION(0, 1));
}

void mpvvlc_InitCbp(void)
{
    Sint16 *out = mpvvlc_InitCbpSub1(mpvvlt_cbp);

    out = mpvvlc_InitCbpSub2(out);
}

Sint16 *mpvvlc_InitCbpSub1(Sint16 *out)
{
    Sint32 i;
    Sint16 value;

    FILL(i, 2, CBP(0, 0));
    PUT_VALUE(CBP(39, 9));
    PUT_VALUE(CBP(27, 9));
    PUT_VALUE(CBP(59, 9));
    PUT_VALUE(CBP(55, 9));
    PUT_VALUE(CBP(47, 9));
    PUT_VALUE(CBP(31, 9));
    FILL(i, 2, CBP(58, 8));
    FILL(i, 2, CBP(54, 8));
    FILL(i, 2, CBP(46, 8));
    FILL(i, 2, CBP(30, 8));
    FILL(i, 2, CBP(57, 8));
    FILL(i, 2, CBP(53, 8));
    FILL(i, 2, CBP(45, 8));
    FILL(i, 2, CBP(29, 8));
    FILL(i, 2, CBP(38, 8));
    FILL(i, 2, CBP(26, 8));
    FILL(i, 2, CBP(37, 8));
    FILL(i, 2, CBP(25, 8));
    FILL(i, 2, CBP(43, 8));
    FILL(i, 2, CBP(23, 8));
    FILL(i, 2, CBP(51, 8));
    FILL(i, 2, CBP(15, 8));
    FILL(i, 2, CBP(42, 8));
    FILL(i, 2, CBP(22, 8));
    FILL(i, 2, CBP(50, 8));
    FILL(i, 2, CBP(14, 8));
    FILL(i, 2, CBP(41, 8));
    FILL(i, 2, CBP(21, 8));
    FILL(i, 2, CBP(49, 8));
    FILL(i, 2, CBP(13, 8));
    FILL(i, 2, CBP(35, 8));
    FILL(i, 2, CBP(19, 8));
    FILL(i, 2, CBP(11, 8));
    FILL(i, 2, CBP(7, 8));
    return out;
}

Sint16 *mpvvlc_InitCbpSub2(Sint16 *out)
{
    Sint32 i;

    FILL_UP(4, CBP(34, 7));
    FILL_UP(4, CBP(18, 7));
    FILL_UP(4, CBP(10, 7));
    FILL_UP(4, CBP(6, 7));
    FILL_UP(4, CBP(33, 7));
    FILL_UP(4, CBP(17, 7));
    FILL_UP(4, CBP(9, 7));
    FILL_UP(4, CBP(5, 7));
    FILL_UP(8, CBP(63, 6));
    FILL_UP(8, CBP(3, 6));
    FILL_UP(8, CBP(36, 6));
    FILL_UP(8, CBP(24, 6));
    FILL_UP(16, CBP(62, 5));
    FILL_UP(16, CBP(2, 5));
    FILL_UP(16, CBP(61, 5));
    FILL_UP(16, CBP(1, 5));
    FILL_UP(16, CBP(56, 5));
    FILL_UP(16, CBP(52, 5));
    FILL_UP(16, CBP(44, 5));
    FILL_UP(16, CBP(28, 5));
    FILL_UP(16, CBP(40, 5));
    FILL_UP(16, CBP(20, 5));
    FILL_UP(16, CBP(48, 5));
    FILL_UP(16, CBP(12, 5));
    FILL_UP(32, CBP(32, 4));
    FILL_UP(32, CBP(16, 4));
    FILL_UP(32, CBP(8, 4));
    FILL_UP(32, CBP(4, 4));
    FILL_UP(64, CBP(60, 3));
    return out;
}

void mpvvlc_InitDcSiz(void)
{
    mpvvlc_InitDcSizY();
    mpvvlc_InitDcSizC();
}

void mpvvlc_InitDcSizY(void)
{
    Sint8 *out = mpvvlt_y_dcsiz;
    Sint32 i;

    FILL_DOWN(32, DC_SIZE(1, 2));
    FILL_DOWN(32, DC_SIZE(2, 2));
    FILL_DOWN(16, DC_SIZE(0, 3));
    FILL_DOWN(16, DC_SIZE(3, 3));
    FILL_DOWN(16, DC_SIZE(4, 3));
    FILL_DOWN(8, DC_SIZE(5, 4));
    FILL_DOWN(4, DC_SIZE(6, 5));
    FILL_DOWN(2, DC_SIZE(7, 6));
    FILL_DOWN(2, DC_SIZE(8, 7));
}

void mpvvlc_InitDcSizC(void)
{
    Sint8 *out = mpvvlt_c_dcsiz;
    Sint32 i;
    Sint8 value;

    FILL(i, 32, DC_SIZE(0, 2));
    FILL(i, 32, DC_SIZE(1, 2));
    FILL(i, 32, DC_SIZE(2, 2));
    FILL(i, 16, DC_SIZE(3, 3));
    FILL(i, 8, DC_SIZE(4, 4));
    FILL(i, 4, DC_SIZE(5, 5));
    FILL(i, 2, DC_SIZE(6, 6));
    PUT_VALUE(DC_SIZE(7, 7));
    PUT_VALUE(DC_SIZE(8, 8));
}

/* Here the code length includes the sign bit. */
void mpvvlc_InitIntRunLevel(void)
{
    Uint32 *out = mpvvlt_run_level_8;
    Sint32 i;
    Uint32 value;

    FILL(i, 4, 0);
    FILL(i, 4, LEVEL_BITS(LEVEL_ESCAPE, LEVEL_ESCAPE, 6));
    FILL(i, 2, LEVEL_BITS(2, 2, 8));
    FILL(i, 2, LEVEL_BITS(9, 1, 8));
    FILL(i, 2, LEVEL_BITS(0, 4, 8));
    FILL(i, 2, LEVEL_BITS(8, 1, 8));
    FILL(i, 4, LEVEL_BITS(7, 1, 7));
    FILL(i, 4, LEVEL_BITS(6, 1, 7));
    FILL(i, 4, LEVEL_BITS(1, 2, 7));
    FILL(i, 4, LEVEL_BITS(5, 1, 7));
    PUT_VALUE(LEVEL_BITS(13, 1, 9));
    PUT_VALUE(LEVEL_BITS(0, 6, 9));
    PUT_VALUE(LEVEL_BITS(12, 1, 9));
    PUT_VALUE(LEVEL_BITS(11, 1, 9));
    PUT_VALUE(LEVEL_BITS(3, 2, 9));
    PUT_VALUE(LEVEL_BITS(1, 3, 9));
    PUT_VALUE(LEVEL_BITS(0, 5, 9));
    PUT_VALUE(LEVEL_BITS(10, 1, 9));
    FILL(i, 8, LEVEL_BITS(0, 3, 6));
    FILL(i, 8, LEVEL_BITS(4, 1, 6));
    FILL(i, 8, LEVEL_BITS(3, 1, 6));
    FILL(i, 16, LEVEL_BITS(0, 2, 5));
    FILL(i, 16, LEVEL_BITS(2, 1, 5));
    FILL(i, 32, LEVEL_BITS(1, 1, 4));
}

void mpvvlc_InitRunLevel(void)
{
    mpvvlc_InitIntRunLevel();
}

void mpvvlc_SetDflPtr(void)
{
    mpvvlc_mbai_i_0 = mpvvlt_mbai_i_0;
    mpvvlc_mbai_i_1 = mpvvlt_mbai_i_1;
    mpvvlc_mbai_p_0 = mpvvlt_mbai_p_0;
    mpvvlc_mbai_p_1 = mpvvlt_mbai_p_1;
    mpvvlc_mbai_b_0 = mpvvlt_mbai_b_0;
    mpvvlc_mbai_b_1 = mpvvlt_mbai_b_1;
    mpvvlc_p_mbtype = mpvvlt_p_mbtype;
    mpvvlc_b_mbtype = mpvvlt_b_mbtype;
    mpvvlc_motion_0 = mpvvlt_motion_0;
    mpvvlc_motion_1 = mpvvlt_motion_1;
    mpvvlc_cbp = mpvvlt_cbp;
    mpvvlc_y_dcsiz = (const Uint8 *)mpvvlt_y_dcsiz;
    mpvvlc_c_dcsiz = (const Uint8 *)mpvvlt_c_dcsiz;
    mpvvlc_run_level_0c = mpvvlt_run_level_0c;
    mpvvlc_run_level_0b = mpvvlt_run_level_0b;
    mpvvlc_run_level_0a = mpvvlt_run_level_0a;
    mpvvlc_run_level_1 = mpvvlt_run_level_1;
    mpvvlc_run_level_2 = mpvvlt_run_level_2;
    mpvvlc_run_level_4 = mpvvlt_run_level_4;
    mpvvlc_run_level_8 = mpvvlt_run_level_8;
}

/* Copies the small tables to the work area, from its end down. */
void mpvvlc_SetupVlc(Uint8 *work)
{
    Uint8 *end = work + WORK_SIZE;

    end = mpvvlc_SetVlcRunLevel(end);
    end = mpvvlc_SetVlcDcSiz(end);
    end = mpvvlc_SetVlcMotion(end);
    end = mpvvlc_SetVlcMbType(end);
}

Uint8 *mpvvlc_SetVlcRunLevel(Uint8 *end)
{
    Uint8 **address = &end;

    (void)address;
    COPY_DOWN(mpvvlc_run_level_8, Uint32, mpvvlt_run_level_8);
    COPY_DOWN(mpvvlc_run_level_4, Uint16, mpvvlt_run_level_4);
    COPY_DOWN(mpvvlc_run_level_2, Uint16, mpvvlt_run_level_2);
    COPY_DOWN(mpvvlc_run_level_1, Uint16, mpvvlt_run_level_1);
    COPY_DOWN(mpvvlc_run_level_0a, Uint16, mpvvlt_run_level_0a);
    COPY_DOWN(mpvvlc_run_level_0b, Uint16, mpvvlt_run_level_0b);
    COPY_DOWN(mpvvlc_run_level_0c, Uint16, mpvvlt_run_level_0c);
    return end;
}

Uint8 *mpvvlc_SetVlcDcSiz(Uint8 *end)
{
    Uint8 **address = &end;

    (void)address;
    COPY_DOWN(mpvvlc_y_dcsiz, Uint8, mpvvlt_y_dcsiz);
    COPY_DOWN(mpvvlc_c_dcsiz, Uint8, mpvvlt_c_dcsiz);
    return end;
}

Uint8 *mpvvlc_SetVlcMotion(Uint8 *end)
{
    Uint8 **address = &end;

    (void)address;
    COPY_DOWN(mpvvlc_motion_0, Sint16, mpvvlt_motion_0);
    COPY_DOWN(mpvvlc_motion_1, Sint16, mpvvlt_motion_1);
    return end;
}

Uint8 *mpvvlc_SetVlcMbType(Uint8 *end)
{
    Uint8 **address = &end;

    (void)address;
    COPY_DOWN(mpvvlc_p_mbtype, Sint16, mpvvlt_p_mbtype);
    COPY_DOWN(mpvvlc_b_mbtype, Sint16, mpvvlt_b_mbtype);
    return end;
}
