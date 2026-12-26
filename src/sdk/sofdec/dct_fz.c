/* CRI DCT: setup of the inverse DCT that MPV uses; its transforms are hand-written (SA2 keeps dctafz.src). */
#define NULL 0
#define COEFS 64
#define MATRIX 16
#define MATRICES 2
#define ALIGNMENT 32
#define FIRST_BIT 0x80000000
#define BIAS 512

typedef signed char Sint8;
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

extern const char dct_version[];

void DCTAFZ_SparseDc(float *coef, Sint16 *block);
void DCTAFZ_DenseCbp(Param *param);
void dctfz_copy(Uint32 *dst, const Uint32 *src, Uint32 count);

/* Each coefficient is cos(n * pi / 16) / 2. */
static const float even_values[MATRIX] = {
    0.35355339f, 0.35355339f, 0.35355339f, 0.35355339f,
    0.35355339f, -0.35355339f, 0.35355339f, -0.35355339f,
    0.461939766f, -0.19134172f, -0.461939766f, 0.19134172f,
    0.19134172f, 0.461939766f, -0.19134172f, -0.461939766f,
};
static const float odd_values[MATRIX] = {
    0.49039264f, 0.27778512f, -0.097545161f, -0.41573481f,
    0.41573481f, -0.49039264f, 0.27778512f, 0.097545161f,
    0.27778512f, 0.097545161f, -0.41573481f, 0.49039264f,
    0.097545161f, 0.41573481f, 0.49039264f, 0.27778512f,
};
static const Sint8 place[COEFS] = {
    0, 32, 2, 33, 1, 34, 3, 35, 16, 48, 18, 49, 17, 50, 19, 51,
    8, 40, 10, 41, 9, 42, 11, 43, 20, 52, 22, 53, 21, 54, 23, 55,
    4, 36, 6, 37, 5, 38, 7, 39, 24, 56, 26, 57, 25, 58, 27, 59,
    12, 44, 14, 45, 13, 46, 15, 47, 28, 60, 30, 61, 29, 62, 31, 63,
};

static const char *version;
static Uint8 matrix_area[MATRICES * MATRIX * sizeof(float) + ALIGNMENT];
float *dctfz_p_mtx_even;
float *dctfz_p_mtx_odd;

const char *DCT_FzGetVerStr(void)
{
    return dct_version;
}

void DCT_FzInit(void *work)
{
    float *matrix;

    version = DCT_FzGetVerStr();
    if (work != NULL) {
        dctfz_p_mtx_even = work;
        dctfz_p_mtx_odd = (float *)work + MATRIX;
    } else {
        matrix = (float *)(((Uint32)matrix_area + ALIGNMENT - 1) & ~(ALIGNMENT - 1));
        dctfz_p_mtx_even = matrix;
        matrix += MATRIX;
        dctfz_p_mtx_odd = matrix;
    }
    dctfz_copy((Uint32 *)dctfz_p_mtx_even, (const Uint32 *)even_values, MATRIX);
    dctfz_copy((Uint32 *)dctfz_p_mtx_odd, (const Uint32 *)odd_values, MATRIX);
}

/* Changes a scan order into the order in which the transform reads the coefficients. */
void DCT_FzInitScanTbl(const Sint8 *scan, Sint8 *table)
{
    Sint32 i;

    for (i = 0; i < COEFS; i++)
        table[i] = place[scan[i]];
}

void DCT_FzInitPa(Param *param)
{
    param->last[0] = 0;
    param->last[1] = 0;
    param->last[2] = 0;
    param->last[3] = 0;
    param->last[4] = 0;
    param->last[5] = 0;
    param->last[6] = 0;
    param->last[7] = 0;
    param->sparse = DCTAFZ_SparseDc;
    param->dense = DCTAFZ_DenseCbp;
    param->first_bit = FIRST_BIT;
    param->first_keep = ~FIRST_BIT;
    param->count[0] = 0;
    param->count[1] = 0;
    param->round = BIAS + 0.5f;
    param->coef_stride = COEFS * sizeof(float);
    param->pattern = 0;
    param->coef = NULL;
    param->blocks = NULL;
    param->next_block = NULL;
    param->bias = BIAS;
    param->block_stride = COEFS * sizeof(Sint16);
    param->even = dctfz_p_mtx_even;
    param->odd = dctfz_p_mtx_odd;
    param->work = NULL;
    param->left = 0;
    param->work_at = NULL;
}

void dctfz_copy(Uint32 *dst, const Uint32 *src, Uint32 count)
{
    count++;
    while (--count != 0)
        *dst++ = *src++;
}
