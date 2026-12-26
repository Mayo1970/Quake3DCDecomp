/* CRI MPV: tables of the block decoder, with the zigzag order adapted to the input order of the inverse DCT. */
#define NULL 0
#define COEFS 64
#define LONGWORDS(table) (sizeof(table) / 4)

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;

typedef struct {
    Uint16 mask[16];
    Sint8 zigzag[COEFS];
} FastTables;

Sint8 mpvbdec_zigzag[COEFS];
Uint8 mpvbdec_dfl_iqm[COEFS];

void UTY_MemcpyDword(Uint32 *dst, const Uint32 *src, Uint32 count);
void mpvbdec_SetupIxa(FastTables *fast);

static const Uint16 low_bits[16] = {
    0xffff, 0x7fff, 0x3fff, 0x1fff, 0xfff, 0x7ff, 0x3ff, 0x1ff,
    0xff, 0x7f, 0x3f, 0x1f, 0xf, 7, 3, 1,
};
/* The MPEG-1 zigzag scan. */
static const Sint8 scan[COEFS] = {
    0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5,
    12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6, 7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63,
};
static const Sint8 place[COEFS] = {
    0, 32, 2, 33, 1, 34, 3, 35, 16, 48, 18, 49, 17, 50, 19, 51,
    8, 40, 10, 41, 9, 42, 11, 43, 20, 52, 22, 53, 21, 54, 23, 55,
    4, 36, 6, 37, 5, 38, 7, 39, 24, 56, 26, 57, 25, 58, 27, 59,
    12, 44, 14, 45, 13, 46, 15, 47, 28, 60, 30, 61, 29, 62, 31, 63,
};
/* The MPEG-1 default matrix for intra blocks. */
static const Uint8 intra[COEFS] = {
    8, 16, 19, 22, 26, 27, 29, 34, 16, 16, 22, 24, 27, 29, 34, 37,
    19, 22, 26, 27, 29, 34, 34, 38, 22, 22, 26, 27, 29, 34, 37, 40,
    22, 26, 27, 29, 32, 35, 40, 48, 26, 27, 29, 32, 35, 40, 48, 58,
    26, 27, 29, 34, 38, 46, 56, 69, 27, 29, 35, 38, 46, 56, 69, 83,
};

void MPVBDEC_Init(FastTables *fast)
{
    Sint32 i;

    for (i = 0; i < COEFS; i++) {
        mpvbdec_zigzag[i] = place[scan[i]];
        mpvbdec_dfl_iqm[place[i]] = intra[i];
    }
    mpvbdec_SetupIxa(fast);
    return;  /* Keeps SHC from making the call a jump. */
}

void mpvbdec_SetupIxa(FastTables *fast)
{
    Uint32 *dst;

    dst = (Uint32 *)fast->zigzag;
    if (dst != NULL) {
        UTY_MemcpyDword(dst, (const Uint32 *)mpvbdec_zigzag, LONGWORDS(mpvbdec_zigzag));
    }
    dst = (Uint32 *)fast->mask;
    if (dst != NULL) {
        UTY_MemcpyDword(dst, (const Uint32 *)low_bits, LONGWORDS(low_bits));
    }
}
