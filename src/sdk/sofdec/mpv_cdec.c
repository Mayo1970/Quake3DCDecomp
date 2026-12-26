/* CRI MPV: decodes the six blocks of a color macroblock. The library keeps this code in PSGSFD00. */
#define BLOCKS 6
#define COEFS 64
#define PATTERN_SHIFT 2

typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;

typedef struct {
    Sint32 unknown[7];
    float *coef;
    const Uint8 *matrix;
    Sint32 quantizer;
    Sint32 *predictor;
    const Uint8 *size_codes;
    Sint32 level_add;
} BlockParams;

typedef struct {
    Uint8 last[8];
    Uint8 setup[32];
    Sint32 pattern;
    Uint8 pointers[40];
} DctParams;

typedef struct {
    Uint8 head[60];
    BlockParams block;
    DctParams dct;
    Uint8 middle[408];
    Sint32 quantizer;
    Uint8 motion[84];
    Sint32 pattern;
    Sint32 predict_y;
    Sint32 predict_cb;
    Sint32 predict_cr;
    Uint8 output[796];
    float coef[BLOCKS][COEFS];
    Uint8 intra_matrix[COEFS];
    Uint8 nonintra_matrix[COEFS];
} Decoder;

extern const Uint8 *mpvvlc_y_dcsiz;
extern const Uint8 *mpvvlc_c_dcsiz;

void MPVABDEC_EraseBlock6(float *coef);
Sint32 MPVABDEC_IntraBlock(Decoder *mpv, BlockParams *block);
Sint32 MPVABDEC_NintraBlock(Decoder *mpv, BlockParams *block);
void DCT_FzTrans6Blk(DctParams *dct);
void DCT_FzTransCbp(DctParams *dct);

Sint32 MPVCDEC_IntraBlocks(Decoder *mpv)
{
    BlockParams *block;
    DctParams *dct;
    Uint8 *last;

    MPVABDEC_EraseBlock6(mpv->coef[0]);
    dct = &mpv->dct;
    block = &mpv->block;
    last = dct->last;
    block->quantizer = mpv->quantizer;
    block->matrix = mpv->intra_matrix;
    block->level_add = 0;
    block->size_codes = mpvvlc_y_dcsiz;
    block->predictor = &mpv->predict_y;
    block->coef = mpv->coef[0];
    last[0] = MPVABDEC_IntraBlock(mpv, block);
    block->coef = mpv->coef[1];
    last[1] = MPVABDEC_IntraBlock(mpv, block);
    block->coef = mpv->coef[2];
    last[2] = MPVABDEC_IntraBlock(mpv, block);
    block->coef = mpv->coef[3];
    last[3] = MPVABDEC_IntraBlock(mpv, block);
    block->size_codes = mpvvlc_c_dcsiz;
    block->predictor = &mpv->predict_cb;
    block->coef = mpv->coef[4];
    last[4] = MPVABDEC_IntraBlock(mpv, block);
    block->predictor = &mpv->predict_cr;
    block->coef = mpv->coef[5];
    last[5] = MPVABDEC_IntraBlock(mpv, block);
    DCT_FzTrans6Blk(dct);
    return 0;
}

/* The top bits of the pattern show which blocks the stream holds. */
Sint32 MPVCDEC_NintraBlocks(Decoder *mpv)
{
    BlockParams *block;
    DctParams *dct;
    Uint8 *last;
    Sint32 pattern;
    Sint32 i;

    dct = &mpv->dct;
    last = dct->last;
    block = &mpv->block;
    block->quantizer = mpv->quantizer;
    block->matrix = mpv->nonintra_matrix;
    block->level_add = 1;
    pattern = mpv->pattern << PATTERN_SHIFT;
    dct->pattern = pattern;
    for (i = 0; i < BLOCKS; i++) {
        if (pattern < 0) {
            block->coef = mpv->coef[i];
            last[i] = MPVABDEC_NintraBlock(mpv, block);
        }
        pattern <<= 1;
    }
    DCT_FzTransCbp(dct);
    return 0;
}
