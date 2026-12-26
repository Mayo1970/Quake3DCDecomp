/* CRI MPV: color macroblock output, the part of mpv_cmc.c that the library keeps in section PSGSFD00. */
#define BLOCKS 6
#define COEFS 64
#define CONDITIONS 8
#define BLOCK_SIDE 8
#define MACROBLOCK_BYTES (BLOCKS * COEFS)
#define ALL_INTERRUPTS 15
#define QUEUE_CONTROL_0 (*(volatile Uint32 *)0xff000038)
#define QUEUE_CONTROL_1 (*(volatile Uint32 *)0xff00003c)
#define QUEUE_AREA 0xe0000000
#define QUEUE_OFFSET 0x03ffffff
#define TOP_BITS 24
#define AREA_BITS 0x1c

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef long Sint32;
typedef unsigned long Uint32;

enum { COND_HALF_PEL_2 = 3 };
enum { X, Y, HALF_X, HALF_Y, PARTS };
enum { ROW, COLUMN };

/* How the block copy routines read the reference picture. */
typedef struct {
    void *copy[4];
    Sint32 unknown1;
    Uint8 *out;
    Uint8 *block;
    Sint32 skip_pitch;
    Sint32 pitch;
    const Uint8 *src;
    const Uint8 *src2;
    Sint32 unknown2[2];
} MotionCopy;

typedef struct {
    const Uint8 *clip;
    Sint16 *blocks;
    Uint8 *prediction;
    Uint8 *backward_prediction;
} Macroblock;

typedef struct {
    Uint8 *start;
    Sint32 pitch;
} OutBlock;

/* luma_from is the number of blocks left when the luma offset starts; -1 turns the offset off. */
typedef struct {
    Sint32 luma_from;
    OutBlock blocks[BLOCKS];
} Output;

typedef struct {
    Uint8 *chroma_b;
    Uint8 *chroma_r;
    Uint8 *luma;
    Sint16 chroma_pitch;
    Sint16 luma_pitch;
} Frame;

typedef struct {
    Frame first;
    Frame second;
    Uint8 *output;
    void *picture;
    Sint32 errors[2];
} Request;

typedef struct {
    Sint32 full_pel;
    Sint32 size;
    Sint32 shift;
    Sint32 scale;
    Sint32 predict_x;
    Sint32 predict_y;
    Sint32 x;
    Sint32 y;
    Sint32 unknown;
} Motion;

typedef struct Decoder Decoder;
typedef void (*MakeFunc)(Decoder *mpv);

struct Decoder {
    Uint8 head[56];
    const Uint8 *clip;
    Uint8 params[136];
    MotionCopy motion;
    Macroblock macroblock;
    Output reference_output;
    Output texture_output;
    Sint32 state[2];
    Sint32 cond[CONDITIONS];
    Uint8 picture[84];
    Request request;
    Uint8 stream[44];
    MakeFunc intra_maker;
    MakeFunc makers[4];
    Sint32 quantizer;
    Motion forward;
    Motion backward;
    Sint32 index;
    Sint32 last_index;
    Sint32 type;
    Sint32 pattern;
    Uint8 predictors[40];
    Sint16 blocks[BLOCKS][COEFS];
    float coef[BLOCKS][COEFS];
    Uint8 matrices[128];
    Uint8 work[1536];
    Sint8 positions[1200][2];
};

typedef struct {
    Sint32 chroma;
    Sint32 luma;
} Offset;

typedef void (*PredictFunc)(MotionCopy *motion);

/* A store queue writes to the area that its control register holds. Both queues get the same area. */
#define USE_QUEUE(out, address) \
    do { \
        Uint32 area = ((Uint32)(address) >> TOP_BITS) & AREA_BITS; \
        QUEUE_CONTROL_0 = area; \
        QUEUE_CONTROL_1 = area; \
        (out) = (Uint8 *)(((Uint32)(address) & QUEUE_OFFSET) | QUEUE_AREA); \
    } while (0)

void MPVAMC_OneRef1(MotionCopy *motion);
void MPVAMC_OneRefH2(MotionCopy *motion);
void MPVAMC_OneRefV2(MotionCopy *motion);
void MPVAMC_OneRef4(MotionCopy *motion);
void MPVACMC_OutputIntra6blk(const Sint16 *samples, Uint8 *out, const Output *output, const Uint8 *clip);
void MPVACMC_OutputMbRfb(const Uint8 *blocks, const Offset *offset, const Frame *frame);
void MPVACMC_OneMakeMbTaSub(Uint8 *out, const Macroblock *macroblock, Uint32 pattern);
void MPVACMC_BiMakeMbTaSub(Uint8 *out, const Macroblock *macroblock, Uint32 pattern);
Uint8 *MPVACMC_PpicSkipBlk(MotionCopy *motion, Uint8 *block);

void mpvcmc_OneReadMb(Decoder *mpv, Uint8 *block, Offset *offset, Frame *frame, const Motion *vector);
void mpvcmc_OneMakeMbTa(Decoder *mpv, const Macroblock *macroblock);
void mpvcmc_BiMakeMbTa(Decoder *mpv, const Macroblock *macroblock);
void mpvcmc_CalcOfs(Decoder *mpv, Sint32 index, Offset *offset, const Frame *frame);
void mpvcmc_CalcMv(Sint32 x, Sint32 y, Sint32 *parts);

/* Indexed by the half-pixel bits, Y above X. The second row averages two pixels where four are due. */
static const PredictFunc predictors[2][4] = {
    { MPVAMC_OneRef1, MPVAMC_OneRefH2, MPVAMC_OneRefV2, MPVAMC_OneRef4 },
    { MPVAMC_OneRef1, MPVAMC_OneRefH2, MPVAMC_OneRefV2, MPVAMC_OneRefV2 },
};

void MPVCMC_IntraRt(Decoder *mpv)
{
    Sint32 mask = _builtin_get_imask();
    Uint8 *address;
    Uint8 *write;
    Request *request;
    Frame *frame;
    Offset offset;
    Output *output;
    OutBlock *block;
    Sint32 pitch;

    (void)&write;
    _builtin_set_imask(ALL_INTERRUPTS);
    request = &mpv->request;
    frame = &request->second;
    output = &mpv->reference_output;
    block = output->blocks;
    address = request->output;
    request->output = address + MACROBLOCK_BYTES;
    USE_QUEUE(write, address);
    mpvcmc_CalcOfs(mpv, mpv->index, &offset, frame);
    pitch = frame->luma_pitch;
    block[0].start = frame->chroma_b + offset.chroma;
    block[1].start = frame->chroma_r + offset.chroma;
    block[2].start = frame->luma + offset.luma;
    block[3].start = block[2].start + BLOCK_SIDE;
    block[4].start = block[2].start + BLOCK_SIDE * pitch;
    block[5].start = block[4].start + BLOCK_SIDE;
    MPVACMC_OutputIntra6blk(mpv->blocks[0], write, output, mpv->clip);
    _builtin_set_imask(mask);
}

void MPVCMC_IntraTa(Decoder *mpv)
{
    Sint32 mask = _builtin_get_imask();
    Uint8 *address;
    Uint8 *write;
    Request *request;

    (void)&write;
    _builtin_set_imask(ALL_INTERRUPTS);
    request = &mpv->request;
    address = request->output;
    request->output = address + MACROBLOCK_BYTES;
    USE_QUEUE(write, address);
    MPVACMC_OutputIntra6blk(mpv->blocks[0], write, &mpv->texture_output, mpv->clip);
    _builtin_set_imask(mask);
}

void MPVCMC_ForwardRt(Decoder *mpv)
{
    Offset offset;
    Macroblock *macroblock = &mpv->macroblock;
    Request *request = &mpv->request;

    mpvcmc_OneReadMb(mpv, macroblock->prediction, &offset, &request->first, &mpv->forward);
    mpvcmc_OneMakeMbTa(mpv, macroblock);
    MPVACMC_OutputMbRfb(macroblock->prediction, &offset, &request->second);
}

void MPVCMC_ForwardTa(Decoder *mpv)
{
    Offset offset;
    Macroblock *macroblock = &mpv->macroblock;
    Request *request = &mpv->request;

    mpvcmc_OneReadMb(mpv, macroblock->prediction, &offset, &request->first, &mpv->forward);
    mpvcmc_OneMakeMbTa(mpv, macroblock);
}

void MPVCMC_Backward(Decoder *mpv)
{
    Offset offset;
    Macroblock *macroblock = &mpv->macroblock;
    Request *request = &mpv->request;

    mpvcmc_OneReadMb(mpv, macroblock->prediction, &offset, &request->second, &mpv->backward);
    mpvcmc_OneMakeMbTa(mpv, macroblock);
}

void MPVCMC_BiDirect(Decoder *mpv)
{
    Offset offset;
    Macroblock *macroblock = &mpv->macroblock;
    Request *request = &mpv->request;

    mpvcmc_OneReadMb(mpv, macroblock->prediction, &offset, &request->first, &mpv->forward);
    mpvcmc_OneReadMb(mpv, macroblock->backward_prediction, &offset, &request->second, &mpv->backward);
    mpvcmc_BiMakeMbTa(mpv, macroblock);
}

/* Reads one macroblock of a reference picture at a motion vector. Chroma uses half the vector. */
void mpvcmc_OneReadMb(Decoder *mpv, Uint8 *block, Offset *offset, Frame *frame, const Motion *vector)
{
    Sint32 two_pixels = mpv->cond[COND_HALF_PEL_2];
    Sint32 luma_pitch = frame->luma_pitch;
    Sint32 chroma_pitch = frame->chroma_pitch;
    Sint32 x;
    Sint32 y;
    Sint32 chroma_at;
    Sint32 luma_at;
    Sint32 chroma[PARTS];
    Sint32 luma[PARTS];
    PredictFunc predict_chroma;
    PredictFunc predict_luma;
    MotionCopy *motion;
    const Uint8 *source;

    mpvcmc_CalcOfs(mpv, mpv->index, offset, frame);
    x = vector->x;
    y = vector->y;
    mpvcmc_CalcMv(x / 2, y / 2, chroma);
    chroma_at = offset->chroma + chroma[X] + chroma[Y] * chroma_pitch;
    mpvcmc_CalcMv(x, y, luma);
    luma_at = offset->luma + luma[X] + luma[Y] * luma_pitch;
    predict_chroma = predictors[two_pixels][chroma[HALF_X] + 2 * chroma[HALF_Y]];
    predict_luma = predictors[two_pixels][luma[HALF_X] + 2 * luma[HALF_Y]];
    motion = &mpv->motion;
    motion->pitch = chroma_pitch;
    motion->block = block;
    source = frame->chroma_b + chroma_at;
    motion->src = source;
    source += (two_pixels ? chroma[HALF_X] : 0) + chroma_pitch;
    motion->src2 = source;
    predict_chroma(motion);
    motion->block = block + COEFS;
    source = frame->chroma_r + chroma_at;
    motion->src = source;
    source += (two_pixels ? chroma[HALF_X] : 0) + chroma_pitch;
    motion->src2 = source;
    predict_chroma(motion);
    motion->pitch = luma_pitch;
    motion->block = block + 2 * COEFS;
    source = frame->luma + luma_at;
    motion->src = source;
    source += (two_pixels ? luma[HALF_X] : 0) + luma_pitch;
    motion->src2 = source;
    predict_luma(motion);
    motion->block = block + 3 * COEFS;
    motion->src += BLOCK_SIDE;
    motion->src2 += BLOCK_SIDE;
    predict_luma(motion);
    motion->block = block + 4 * COEFS;
    motion->src += (luma_pitch - 1) * BLOCK_SIDE;
    motion->src2 += (luma_pitch - 1) * BLOCK_SIDE;
    predict_luma(motion);
    motion->block = block + 5 * COEFS;
    motion->src += BLOCK_SIDE;
    motion->src2 += BLOCK_SIDE;
    predict_luma(motion);
}

void mpvcmc_OneMakeMbTa(Decoder *mpv, const Macroblock *macroblock)
{
    Sint32 mask = _builtin_get_imask();
    Uint8 *address;
    Uint8 *write;
    Request *request;

    (void)&write;
    _builtin_set_imask(ALL_INTERRUPTS);
    request = &mpv->request;
    address = request->output;
    request->output = address + MACROBLOCK_BYTES;
    USE_QUEUE(write, address);
    MPVACMC_OneMakeMbTaSub(write, macroblock, mpv->pattern);
    _builtin_set_imask(mask);
}

void mpvcmc_BiMakeMbTa(Decoder *mpv, const Macroblock *macroblock)
{
    Sint32 mask = _builtin_get_imask();
    Uint8 *address;
    Uint8 *write;
    Request *request;

    (void)&write;
    _builtin_set_imask(ALL_INTERRUPTS);
    request = &mpv->request;
    address = request->output;
    request->output = address + MACROBLOCK_BYTES;
    USE_QUEUE(write, address);
    MPVACMC_BiMakeMbTaSub(write, macroblock, mpv->pattern);
    _builtin_set_imask(mask);
}

/* A skipped macroblock of a P picture is a copy of the same place in the reference picture. */
void MPVCMC_PpicSkipped(Decoder *mpv, Sint32 count)
{
    Uint8 *block = mpv->work;
    Request *request = &mpv->request;
    Frame *frame = &request->first;
    Frame *output = &request->second;
    MotionCopy *motion = &mpv->motion;
    Sint32 luma_pitch = frame->luma_pitch;
    Sint32 chroma_pitch = frame->chroma_pitch;
    Uint8 *write = request->output;
    Offset offset;

    request->output = write + count * MACROBLOCK_BYTES - MACROBLOCK_BYTES;
    while (--count) {
        mpvcmc_CalcOfs(mpv, mpv->index - count, &offset, frame);
        motion->skip_pitch = chroma_pitch;
        motion->out = write;
        motion->src = frame->chroma_b + offset.chroma;
        write = MPVACMC_PpicSkipBlk(motion, block);
        block += COEFS;
        motion->out = write;
        motion->src = frame->chroma_r + offset.chroma;
        write = MPVACMC_PpicSkipBlk(motion, block);
        block += COEFS;
        motion->skip_pitch = luma_pitch;
        motion->out = write;
        motion->src = frame->luma + offset.luma;
        write = MPVACMC_PpicSkipBlk(motion, block);
        block += COEFS;
        motion->out = write;
        motion->src += BLOCK_SIDE;
        write = MPVACMC_PpicSkipBlk(motion, block);
        block += COEFS;
        motion->out = write;
        motion->src += (luma_pitch - 1) * BLOCK_SIDE;
        write = MPVACMC_PpicSkipBlk(motion, block);
        block += COEFS;
        motion->out = write;
        motion->src += BLOCK_SIDE;
        write = MPVACMC_PpicSkipBlk(motion, block);
        block = mpv->work;
        MPVACMC_OutputMbRfb(block, &offset, output);
    }
}

/* A skipped macroblock of a B picture repeats the last prediction, and it has no coefficients. */
void MPVCMC_BpicSkipped(Decoder *mpv, Sint32 count)
{
    Sint32 end = mpv->index;
    Sint32 index;
    MakeFunc make;

    mpv->pattern = 0;
    make = mpv->makers[0];
    index = end - count + 1;
    while (index < end) {
        mpv->index = index;
        make(mpv);
        index++;
    }
    mpv->index = end;
}

void mpvcmc_CalcOfs(Decoder *mpv, Sint32 index, Offset *offset, const Frame *frame)
{
    Sint32 row;
    Sint32 column;
    const Sint8 *position = mpv->positions[index];
    Sint32 chroma_pitch = frame->chroma_pitch;
    Sint32 luma_pitch = frame->luma_pitch;

    row = position[ROW] * BLOCK_SIDE;
    column = position[COLUMN] * BLOCK_SIDE;
    offset->chroma = row * chroma_pitch + column;
    row = (Uint32)row << 1;
    column = (Uint32)column << 1;
    offset->luma = row * luma_pitch + column;
}

void mpvcmc_CalcMv(Sint32 x, Sint32 y, Sint32 *parts)
{
    parts[X] = x >> 1;
    parts[Y] = y >> 1;
    parts[HALF_X] = x & 1;
    parts[HALF_Y] = y & 1;
}
