/* CRI DCT: the inverse DCT of one macroblock, the part of dct_fz.c that the library keeps in PSGSFD00. */
#define BLOCKS 6

typedef unsigned char Uint8;
typedef short Sint16;
typedef long Sint32;
typedef unsigned long Uint32;

typedef struct Param Param;

struct Param {
    Uint8 last[8];
    void (*sparse)(float *coef, Sint16 *block);
    void (*dense)(Param *param);
    Uint32 first_bit;
    Uint32 first_keep;
    Sint32 count[2];
    float round;
    Sint32 coef_stride;
    Sint32 pattern;
    float *coef;
    Sint16 **blocks;
    Sint16 **next_block;
    Sint32 bias;
    Sint32 block_stride;
    float *even;
    float *odd;
    void *work;
    Sint32 left;
    void *work_at;
};

/* A block whose last value is 0 has only its first coefficient, so the fast routine can fill it. */
void DCT_FzTrans6Blk(Param *param)
{
    float *coef = param->coef;
    Uint32 bit = param->first_bit;
    Sint16 **blocks = param->blocks;
    Uint32 pattern = 0;
    Uint8 *last = param->last;
    Sint32 i;

    for (i = 0; i < BLOCKS; i++) {
        if (*last == 0)
            param->sparse(coef, *blocks);
        else
            pattern |= bit;
        coef = (float *)((Uint8 *)coef + param->coef_stride);
        blocks++;
        bit >>= 1;
        last++;
    }
    if (pattern != 0) {
        param->pattern = pattern;
        param->next_block = param->blocks;
        param->dense(param);
    }
}

void DCT_FzTransCbp(Param *param)
{
    Sint16 **blocks = param->blocks;
    float *coef = param->coef;
    Sint32 pattern = param->pattern;
    Uint32 keep = param->first_keep;
    Uint8 *last = param->last;
    Sint32 i;

    for (i = 0; i < BLOCKS; i++) {
        if (pattern < 0) {
            if (*last == 0) {
                param->sparse(coef, *blocks);
                param->pattern &= keep;
            } else {
            }
        }
        pattern <<= 1;
        coef = (float *)((Uint8 *)coef + param->coef_stride);
        blocks++;
        last++;
        keep = (keep >> 1) | param->first_bit;
    }
    if (param->pattern != 0) {
        param->next_block = param->blocks;
        param->dense(param);
    }
}
