/* CRI Sofdec: writes MPEG macroblocks as a twiddled 8-bit texture, each value changed by a table. */
#define LEVELS 256
#define HALF 128
#define BLOCKS 64
#define GROUPS 64
#define SIDE 16
#define MACROBLOCK 384
#define SQUARE 256
#define BLOCK 64

typedef signed char Sint8;
typedef short Sint16;
typedef long Sint32;

enum { LUMINANCE, ALPHA3, ALPHA5, ALPHA256 };

void *memcpy(void *dst, const void *src, unsigned long size);
Sint32 mwYuvCombLct(Sint32 column, Sint32 row);
void mwYuvConvMblkToTwdl(Sint8 *out, Sint8 *in, Sint32 mode);
void mwYuvConvBlkToTwdlLumi(Sint8 *out, const Sint8 *in);
void mwYuvConvBlkToTwdl3Alph(Sint8 *out, Sint8 *in);
void mwYuvConvBlkToTwdl5Alph(Sint8 *out, Sint8 *in);
void mwYuvConvBlkToTwdl256Alph(Sint8 *out, const Sint8 *in);

/* The code reads the tables with a signed index, so the upper half of the levels comes first. */
Sint8 yuv_luminance[LEVELS] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 6, 9, 12, 15, 18, 21, 24, 27, 30, 33, 36, 39, 42, 45, 48,
    51, 54, 57, 60, 63, 66, 69, 72, 75, 78, 81, 84, 87, 90, 93, 96, 99, 102, 105, 108, 111, 114, 117, 120,
    123, 126, -127, -124, -121, -118, -115, -112, -109, -106, -103, -100, -97, -94, -91, -88, -85, -82, -79,
    -76, -73, -70, -67, -64, -61, -58, -55, -52, -49, -46, -43, -40, -37, -34, -31, -28, -25, -22, -19, -16,
    -13, -10, -7, -4, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1
};
Sint8 yuv_alpha3[LEVELS] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104, 112, 120, -128, -128, -128, -128,
    -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128,
    -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128,
    -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128,
    -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128,
    -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128,
    -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -1, -1, -1
};
Sint8 yuv_alpha5[LEVELS] = {
    -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64,
    -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -60, -56, -52, -48, -44, -40, -36, -32, -28,
    -24, -20, -16, -12, -8, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 16, 24, 32, 40, 48, 56, 64, 64, 64,
    64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 68, 72, 76, 80, 84, 88, 92, 96, 100, 104, 108,
    112, 116, 120, 124, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128,
    -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128,
    -128, -128, -124, -120, -116, -112, -108, -104, -100, -96, -92, -88, -84, -80, -76, -72, -68, -64, -64,
    -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64, -64,
    -64, -64, -64, -64, -64, -64, -64, -64, -64
};

/* The bits of each index with a zero bit after each one: the twiddled position in one direction. */
Sint16 yuv_spread[BLOCKS] = {
    0, 1, 4, 5, 16, 17, 20, 21, 64, 65, 68, 69, 80, 81, 84, 85, 256, 257, 260, 261, 272, 273, 276, 277, 320,
    321, 324, 325, 336, 337, 340, 341, 1024, 1025, 1028, 1029, 1040, 1041, 1044, 1045, 1088, 1089, 1092,
    1093, 1104, 1105, 1108, 1109, 1280, 1281, 1284, 1285, 1296, 1297, 1300, 1301, 1344, 1345, 1348, 1349,
    1360, 1361, 1364, 1365
};

/* From one group of four macroblocks to the next, in twiddled order, for a picture 16 blocks wide. */
Sint32 yuv_steps[GROUPS] = {
    0, 15, -47, 15, 13, 15, -47, 15, -111, 15, -47, 15, 13, 15, -47, 15, 9, 15, -47, 15, 13, 15, -47, 15,
    -111, 15, -47, 15, 13, 15, -47, 15, -239, 15, -47, 15, 13, 15, -47, 15, -111, 15, -47, 15, 13, 15, -47,
    15, 9, 15, -47, 15, 13, 15, -47, 15, -111, 15, -47, 15, 13, 15, -47, 15
};

/* What stays in the source for a second pass with the same picture. */
Sint8 yuv_alpha3_rest[LEVELS] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -3, -5, -7, -10, -12, -14, -17, -19,
    -21, -23, -26, -28, -30, -33, -35, -37, -39, -42, -44, -46, -49, -51, -53, -55, -58, -60, -62, -65, -67,
    -69, -71, -74, -76, -78, -81, -83, -85, -87, -90, -92, -94, -97, -99, -101, -103, -106, -108, -110,
    -113, -115, -117, -119, -122, -124, -126, 127, 125, 123, 121, 118, 116, 114, 111, 109, 107, 105, 102,
    100, 98, 95, 93, 91, 89, 86, 84, 82, 79, 77, 75, 73, 70, 68, 66, 63, 61, 59, 57, 54, 52, 50, 47, 45, 43,
    41, 38, 36, 34, 31, 29, 27, 25, 22, 20, 18, 15, 13, 11, 9, 6, 4, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 2, 4, 6, 9, 11, 13, 15, 18, 20, 22, 24, 27, 29, 31, 33, 36, 38, 40, 43, 45, 47, 49, 52, 54,
    56, 58, 61, 63, 65, 67, 70, 72, 74, 77, 79, 81, 83, 86, 88, 90, 92, 95, 97, 99, 101, 104, 106, 108, 111,
    113, 115, 117, 120, 122, 124, 126, -127, -125, -123, -121, -118, -116, -114, -112, -109, -107, -105,
    -102, -100, -98, -96, -93, -91, -89, -87, -84, -82, -80, -78, -75, -73, -71, -68, -66, -64, -62, -59,
    -57, -55, -53, -50, -48, -46, -44, -41, -39, -37, -34, -32, -30, -28, -25, -23, -21, -19, -16, -14, -12,
    -10, -7, -5, -3
};
Sint8 yuv_alpha5_rest[LEVELS] = {
    96, 99, 102, 105, 108, 111, 114, 117, 120, 123, 126, -127, -124, -121, -118, -115, -112, -109, -106,
    -103, -100, -97, -94, -91, -88, -85, -82, -79, -76, -73, -70, -67, -67, -67, -67, -67, -67, -67, -67,
    -67, 0, 0, 0, 0, 0, 0, 0, 0, 8, 11, 14, 17, 20, 23, 26, 29, 32, 35, 38, 41, 44, 47, 50, 53, 56, 59, 62,
    65, 68, 71, 74, 77, 80, 83, 86, 89, 92, 95, 98, 101, 104, 107, 110, 113, 116, 119, 122, 125, -128, -125,
    -122, -119, -116, -113, -110, -107, -104, -101, -98, -95, -92, -89, -86, -83, -80, -77, -74, -71, -68,
    -65, -62, -59, -56, -53, -50, -47, -44, -41, -38, -35, -32, -29, -26, -23, -20, -17, -14, -11, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 60,
    60, 60, 60, 60, 60, 60, 60, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52,
    56, 60, 64, 68, 72, 76, 80, 84, 88, 92, 96, 100, 104, 108, 112, 116, 120, 124, 124, 124, 124, 124, 124,
    124, 124, 124, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 6, 9, 12, 15, 18, 21, 24, 27, 30, 33, 36, 39, 42, 45, 48,
    51, 54, 57, 60, 63, 66, 69, 72, 75, 78, 81, 84, 87, 90, 93
};

#define STORE_TABLE(name) \
    { \
        table = (name); \
        memcpy(table + HALF, levels, HALF); \
        memcpy(table, levels + HALF, HALF); \
    }

void mwYuvSetPltTbl(const Sint8 *levels, Sint32 mode)
{
    Sint8 *table;

    if (mode == ALPHA3) {
        STORE_TABLE(yuv_alpha3);
    } else if (mode == ALPHA5) {
        STORE_TABLE(yuv_alpha5);
    } else {
        STORE_TABLE(yuv_luminance);
    }
}

void mwYuvGetPltTbl(Sint8 *levels, Sint32 mode)
{
    Sint8 *table;

    if (mode == ALPHA3)
        table = yuv_alpha3;
    else if (mode == ALPHA5)
        table = yuv_alpha5;
    else
        table = yuv_luminance;
    memcpy(levels + HALF, table, HALF);
    memcpy(levels, table + HALF, HALF);
}

void mwYuvConvMblkToTwdlRctngl(Sint8 *out, Sint8 *in, Sint32 pitch, Sint32 x, Sint32 y, Sint32 width,
                               Sint32 height, Sint32 mode)
{
    Sint8 *macroblock;
    Sint8 *square;
    Sint32 column;
    Sint32 first_column;
    Sint32 row;
    Sint32 first_row;
    Sint32 end_column;
    Sint32 end_row;
    Sint32 stride;
    Sint32 line;
    Sint32 spread_x;
    Sint32 spread_y;
    Sint16 *spread = yuv_spread;

    end_column = (x + width) / SIDE;
    end_row = (y + height) / SIDE;
    stride = pitch / SIDE;
    first_column = x / SIDE;
    first_row = y / SIDE;
    for (row = first_row; row < end_row; row++) {
        line = stride * row;
        spread_y = spread[row];
        for (column = first_column; column < end_column; column++) {
            macroblock = in + (column + line) * MACROBLOCK;
            spread_x = spread[column];
            square = out + ((spread_x << 1) | spread_y) * SQUARE;
            mwYuvConvMblkToTwdl(square, macroblock, mode);
        }
    }
}

void mwYuvConvMblkToTwdlRctngl2(Sint8 *out, Sint8 *in, Sint32 pitch, Sint32 x, Sint32 y, Sint32 width,
                                Sint32 height, Sint32 mode)
{
    Sint8 *macroblock;
    Sint8 *square;
    Sint32 column;
    Sint32 first_column;
    Sint32 row;
    Sint32 first_row;
    Sint32 end_column;
    Sint32 end_row;
    Sint32 stride;
    Sint32 line;

    end_column = (x + width) / SIDE;
    end_row = (y + height) / SIDE;
    stride = pitch / SIDE;
    first_column = x / SIDE;
    first_row = y / SIDE;
    for (row = first_row; row < end_row; row++) {
        line = stride * row;
        for (column = first_column; column < end_column; column++) {
            macroblock = in + (column + line) * MACROBLOCK;
            square = out + mwYuvCombLct(column, row) * SQUARE;
            mwYuvConvMblkToTwdl(square, macroblock, mode);
        }
    }
}

void mwYuvConvMblkToTwdl256(Sint8 *out, Sint8 *in, Sint32 mode)
{
    Sint32 i;

    for (i = 0; i < GROUPS; i++) {
        in += yuv_steps[i] * MACROBLOCK;
        mwYuvConvMblkToTwdl(out, in, mode);
        in += SIDE * MACROBLOCK;
        out += SQUARE;
        mwYuvConvMblkToTwdl(out, in, mode);
        in -= (SIDE - 1) * MACROBLOCK;
        out += SQUARE;
        mwYuvConvMblkToTwdl(out, in, mode);
        in += SIDE * MACROBLOCK;
        out += SQUARE;
        mwYuvConvMblkToTwdl(out, in, mode);
        out += SQUARE;
    }
}

/* The two color blocks come first; then the four luminance blocks go out as top, bottom, top, bottom. */
#define CONVERT_BLOCKS(convert) \
    { \
        in += 2 * BLOCK; \
        convert(out, in); \
        in += 2 * BLOCK; \
        out += BLOCK; \
        convert(out, in); \
        in -= BLOCK; \
        out += BLOCK; \
        convert(out, in); \
        in += 2 * BLOCK; \
        out += BLOCK; \
        convert(out, in); \
    }

void mwYuvConvMblkToTwdl(Sint8 *out, Sint8 *in, Sint32 mode)
{
    if (mode == ALPHA3) {
        CONVERT_BLOCKS(mwYuvConvBlkToTwdl3Alph);
    } else if (mode == ALPHA5) {
        CONVERT_BLOCKS(mwYuvConvBlkToTwdl5Alph);
    } else if (mode == ALPHA256) {
        CONVERT_BLOCKS(mwYuvConvBlkToTwdl256Alph);
    } else {
        CONVERT_BLOCKS(mwYuvConvBlkToTwdlLumi);
    }
}

/* One block of 8 by 8 values in twiddled order, from the last value back to the first. */
#define WALK_2(put) \
    put; \
    in -= 8; \
    put; \
    in += 7; \
    put; \
    in -= 8; \
    put
#define WALK_4(put) \
    WALK_2(put); \
    in -= 7; \
    WALK_2(put); \
    in += 23; \
    WALK_2(put); \
    in -= 7; \
    WALK_2(put)
#define WALK_8(put) \
    in += BLOCK - 1; \
    out += BLOCK; \
    WALK_4(put); \
    in -= 5; \
    WALK_4(put); \
    in += 55; \
    WALK_4(put); \
    in -= 5; \
    WALK_4(put)

void mwYuvConvBlkToTwdlLumi(Sint8 *out, const Sint8 *in)
{
    const Sint8 *table = yuv_luminance;

    table += HALF;
    WALK_8(*--out = table[*in]);
}

void mwYuvConvBlkToTwdl3Alph(Sint8 *out, Sint8 *in)
{
    const Sint8 *table = yuv_alpha3;
    const Sint8 *rest = yuv_alpha3_rest;

    table += HALF;
    rest += HALF;
    WALK_8((*--out = table[*in], *in = rest[*in]));
}

void mwYuvConvBlkToTwdl5Alph(Sint8 *out, Sint8 *in)
{
    const Sint8 *table = yuv_alpha5;
    const Sint8 *rest = yuv_alpha5_rest;

    table += HALF;
    rest += HALF;
    WALK_8((*--out = table[*in], *in = rest[*in]));
}

void mwYuvConvBlkToTwdl256Alph(Sint8 *out, const Sint8 *in)
{
    WALK_8(*--out = *in);
}
