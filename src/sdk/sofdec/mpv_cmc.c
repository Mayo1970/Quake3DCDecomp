/* CRI MPV: setup of the color macroblock output; mpv_cmc_mb.c holds the part that runs for each block. */
#define NULL 0
#define BLOCKS 6
#define COEFS 64
#define CONDITIONS 8
#define MARGIN 384
#define LEVELS 256
#define BLOCK_SIDE 8
#define LUMA_BLOCKS 4
#define NO_BLOCKS (-1)

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef long Sint32;
typedef unsigned long Uint32;

enum { COND_LUMA_OFFSET = 5 };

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

#define LUMA_FROM(mpv) ((mpv)->cond[COND_LUMA_OFFSET] == 0 ? NO_BLOCKS : LUMA_BLOCKS)

void UTY_MemcpyDword(Uint32 *dst, const Uint32 *src, Uint32 count);
void MPVMC_Init(MotionCopy *motion);
void mpvcmc_InitClip0255(void);
void mpvcmc_InitMcOiTa(Decoder *mpv);

const Uint8 *mpv_clip_0_255_base;
static Uint8 clip_table[MARGIN + LEVELS + MARGIN];

void MPVCMC_Init(Uint8 *clip)
{
    mpvcmc_InitClip0255();
    if (clip != NULL) {
        UTY_MemcpyDword((Uint32 *)clip, (const Uint32 *)clip_table, sizeof(clip_table) / 4);
        mpv_clip_0_255_base = clip + MARGIN;
    }
}

void mpvcmc_InitClip0255(void)
{
    Uint8 *entry = clip_table;
    Sint32 i;

    for (i = 0; i < MARGIN; i++)
        *entry++ = 0;
    for (i = 0; i < LEVELS; i++)
        *entry++ = i;
    for (i = 0; i < MARGIN; i++)
        *entry++ = LEVELS - 1;
    mpv_clip_0_255_base = clip_table + MARGIN;
}

void MPVCMC_InitObj(Decoder *mpv)
{
    MPVMC_Init(&mpv->motion);
    mpvcmc_InitMcOiTa(mpv);
    return;
}

/* Texture output writes each block into the work area, 8 bytes a row. */
void mpvcmc_InitMcOiTa(Decoder *mpv)
{
    Output *output = &mpv->texture_output;
    OutBlock *block = output->blocks;
    Uint8 *work = mpv->work;

    output->luma_from = LUMA_FROM(mpv);
    block[0].start = work;
    block[1].start = work;
    block[2].start = work;
    block[3].start = work;
    block[4].start = work;
    block[5].start = work;
    block[0].pitch = BLOCK_SIDE;
    block[1].pitch = BLOCK_SIDE;
    block[2].pitch = BLOCK_SIDE;
    block[3].pitch = BLOCK_SIDE;
    block[4].pitch = BLOCK_SIDE;
    block[5].pitch = BLOCK_SIDE;
}

void MPVCMC_InitMcOiRt(Decoder *mpv)
{
    Output *output = &mpv->reference_output;
    OutBlock *block = output->blocks;
    Request *request = &mpv->request;
    Frame *frame = &request->second;
    Sint32 pitch;

    output->luma_from = LUMA_FROM(mpv);
    pitch = frame->chroma_pitch;
    block[0].pitch = pitch;
    block[1].pitch = pitch;
    pitch = frame->luma_pitch;
    block[2].pitch = pitch;
    block[3].pitch = pitch;
    block[4].pitch = pitch;
    block[5].pitch = pitch;
}

void MPVCMC_SetCcnt(Decoder *mpv)
{
    Output *texture = &mpv->texture_output;
    Output *reference = &mpv->reference_output;
    Sint32 from = LUMA_FROM(mpv);

    texture->luma_from = from;
    reference->luma_from = from;
}
