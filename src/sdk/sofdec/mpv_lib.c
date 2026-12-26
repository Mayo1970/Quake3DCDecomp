/* CRI MPV: decoder handles, shared tables and default conditions. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define CONDITIONS 8
#define GUARD 0x5a5a5a5a
#define BLOCK_ALIGN 32
#define DECODER_SHIFT 13
#define EXTRA_BYTES 0x1560
#define MACROBLOCK_BYTES 384
#define CACHE_CONTROL (*(volatile Uint32 *)0xff00001c)
#define CODE_INDEX_BIT 0x8000
#define DATA_INDEX_BIT 0x80
#define CACHE_HALF 0x02000000

#define ERR_DESTROY ((Sint32)0xff030201)
#define ERR_SET_COND ((Sint32)0xff030202)
#define ERR_ALIGNMENT ((Sint32)0xff03ff01)
#define ERR_GUARD ((Sint32)0xff03ff02)
#define ERR_VLC_SIZE ((Sint32)0xff03ff03)
#define ERR_SECTION_SIZE ((Sint32)0xff03ff04)
#define ERR_SECTION_ORDER ((Sint32)0xff03ff05)

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef float Float;
typedef Sint32 Bool;

enum { FREE = 1, IN_USE };

/* Tables that the decoder reads through one base address. */
typedef struct {
    Uint16 mask[16];
    Sint8 zigzag[64];
    Uint8 dct[144];
    Uint8 vlc[1456];
    Uint8 clip[1024];
} FastTables;

typedef struct {
    Uint8 last[8];
    void *decode[2];
    Uint32 first_bit;
    Uint32 first_keep;
    Sint32 count[2];
    Float round;
    Sint32 coef_stride;
    Sint32 pattern;
    Float *coef;
    Sint16 **blocks;
    Sint16 **next_block;
    Sint32 bias;
    Sint32 unknown;
    Float *matrix[2];
    Float *work;
    Sint32 left;
    Float *work_pos;
} DctParams;

typedef struct {
    Uint8 *clip;
    Sint16 *blocks;
    Uint8 *prediction;
    Uint8 *backward_prediction;
} Macroblock;

typedef struct {
    Sint32 width;
    Sint32 height;
    Sint32 mb_width;
    Sint32 mb_height;
    Sint32 frame_rate;
    Sint32 temporal_reference;
    Sint32 coding_type;
    Sint32 drop_frame;
    Sint32 hours;
    Sint32 minutes;
    Sint32 seconds;
    Sint32 pictures;
    Sint32 group;
} Picture;

typedef struct {
    Sint32 words[5];
} ErrorInfo;

typedef struct {
    Uint32 bit_state[4];
    Uint32 *run_level_8;
    Uint16 *run_level_4;
    Uint16 *run_level_2;
    Uint16 *run_level_1;
    Uint16 *run_level_0a;
    Uint16 *run_level_0b;
    Uint16 *run_level_0c;
    Sint8 *zigzag;
    FastTables *tables;
    Uint8 *dct_table;
    Uint8 *clip;
    Uint8 block_params[0x34];
    DctParams dct;
    Uint8 motion_copy[0x34];
    Macroblock macroblock;
    Uint8 outputs[0x68];
    Sint32 state;
    Sint32 busy_count;
    Sint32 cond[CONDITIONS];
    Picture picture;
    ErrorInfo err;
    Uint8 stream_state[0xe4];
    Sint16 *block_ptr[6];
    Uint8 unknown1[4];
    Sint16 blocks[6][64];
    Float coef[6][64];
    Uint8 matrices[128];
    Uint8 mb_work[1536];
    Sint8 mb_pos[1200][2];
    Uint8 unknown2[1088];
} Decoder;

typedef struct {
    char version[32];
    char copyright[32];
    Sint32 cond[CONDITIONS];
    Bool code_index;
    Bool data_index;
    Uint8 *extra;
    FastTables *tables;
    Sint32 count;
    Decoder *decoders;
} Library;

static const Sint32 first_cond[CONDITIONS + 1] = { 0, 1, 1, 0, 0, 1, 0, 0, GUARD };
const Sint32 mpvlib_siz_mpvwork = sizeof(Library);
const Sint32 mpvlib_siz_mpvobj = sizeof(Decoder);
const Sint32 mpvlib_siz_mpvobj_mbpos = sizeof(((Decoder *)0)->mb_pos);
const Sint32 mpvlib_siz_mpvobj_dmy1 = sizeof(((Decoder *)0)->unknown2);
const Sint32 mpvlib_siz_mpvixa = sizeof(FastTables);
static Library library;
Bool mpvlib_iix;
Bool mpvlib_oix;
static Decoder *last_checked;

extern Uint32 *mpvvlc_run_level_8;
extern Uint16 *mpvvlc_run_level_4;
extern Uint16 *mpvvlc_run_level_2;
extern Uint16 *mpvvlc_run_level_1;
extern Uint16 *mpvvlc_run_level_0a;
extern Uint16 *mpvvlc_run_level_0b;
extern Uint16 *mpvvlc_run_level_0c;
extern Uint8 *mpv_clip_0_255_base;

void UTY_MemsetDword(Uint32 *dst, Uint32 value, Uint32 count);
void UTY_MemcpyDword(Uint32 *dst, const Uint32 *src, Uint32 count);
void MPVERR_Init(void);
void MPVERR_InitErrInf(ErrorInfo *err);
Sint32 MPVERR_SetCode(Decoder *mpv, Sint32 code);
void MPVFRM_Init(void);
void MPVVLC_Init(Uint8 *table);
Bool MPVVLC_IsVlcSizErr(void);
void MPVBDEC_Init(FastTables *tables);
void MPVCMC_Init(Uint8 *clip);
void MPVCMC_InitObj(Decoder *mpv);
Sint32 MPVASEC_CheckSectionSiz(void);
Sint32 MPVASEC_CheckSectionSeq(void);
void DCT_FzInit(Uint8 *table);
void DCT_FzInitPa(DctParams *params);
Uint32 MPVLIB_ConvOix(Uint32 address);
Sint32 MPVLIB_CheckHn(Decoder *mpv);
static Sint32 find_fatal(void);
static void read_cache_mode(void);
static void init_decoders(void);
static void init_decoder(Decoder *mpv);
static void init_library(Sint32 count, void *work);
static void init_dct(Decoder *mpv);
static void init_picture(Picture *picture);
static void set_all(Sint32 cond, Sint32 value);

Sint32 MPV_Init(Sint32 count, void *work)
{
    Sint32 err;
    FastTables *tables;
    Uint32 address = (Uint32)work;

    if ((err = find_fatal()) != 0) {
        if (err == ERR_SECTION_ORDER) {
            return err;
        }
        for (;;) {
        }
    }
    read_cache_mode();
    init_library(count, (void *)MPVLIB_ConvOix(address));
    tables = library.tables;
    MPVERR_Init();
    MPVFRM_Init();
    MPVVLC_Init(tables->vlc);
    MPVBDEC_Init(tables);
    MPVCMC_Init(tables->clip);
    init_decoders();
    DCT_FzInit(tables->dct);
    return 0;
}

static Sint32 find_fatal(void)
{
    Sint32 offset = (Sint32)((Decoder *)0)->blocks;

    if ((offset & (BLOCK_ALIGN - 1)) != 0) {
        return MPVERR_SetCode(NULL, ERR_ALIGNMENT);
    }
    if (first_cond[CONDITIONS] != GUARD) {
        return MPVERR_SetCode(NULL, ERR_GUARD);
    }
    if (MPVVLC_IsVlcSizErr()) {
        return MPVERR_SetCode(NULL, ERR_VLC_SIZE);
    }
    if (MPVASEC_CheckSectionSiz() != 0) {
        return MPVERR_SetCode(NULL, ERR_SECTION_SIZE);
    }
    if (MPVASEC_CheckSectionSeq() != 0) {
        return MPVERR_SetCode(NULL, ERR_SECTION_ORDER);
    }
    return 0;
}

/* In index mode, address bit 25 selects the half of the cache. */
static void read_cache_mode(void)
{
    Uint32 control;

    library.code_index = FALSE;
    library.data_index = FALSE;
    control = CACHE_CONTROL;
    if (control & CODE_INDEX_BIT) {
        library.code_index = TRUE;
    }
    if (control & DATA_INDEX_BIT) {
        library.data_index = TRUE;
    }
}

Uint32 MPVLIB_ConvIix(Uint32 address)
{
    if (library.code_index) {
        address |= CACHE_HALF;
    }
    return address;
}

Uint32 MPVLIB_ConvOix(Uint32 address)
{
    if (library.data_index) {
        address |= CACHE_HALF;
    }
    return address;
}

static void init_decoders(void)
{
    Sint32 count = library.count;
    Decoder *mpv = library.decoders;
    Sint32 i;

    for (i = 0; i < count; i++) {
        init_decoder(mpv++);
    }
}

/* The lookup of some tables starts at entry 8 or 16, so their pointers start before the data. */
static void init_decoder(Decoder *mpv)
{
    FastTables *tables;
    Macroblock *macroblock;

    mpv->state = FREE;
    tables = library.tables;
    mpv->run_level_8 = mpvvlc_run_level_8;
    mpv->run_level_4 = mpvvlc_run_level_4 - 8;
    mpv->run_level_2 = mpvvlc_run_level_2 - 16;
    mpv->run_level_1 = mpvvlc_run_level_1 - 16;
    mpv->run_level_0a = mpvvlc_run_level_0a;
    mpv->run_level_0b = mpvvlc_run_level_0b;
    mpv->run_level_0c = mpvvlc_run_level_0c;
    mpv->zigzag = tables->zigzag;
    mpv->tables = tables;
    mpv->dct_table = mpv->tables->dct;
    macroblock = &mpv->macroblock;
    mpv->clip = mpv_clip_0_255_base;
    macroblock->clip = mpv->clip;
    macroblock->blocks = mpv->blocks[0];
    macroblock->prediction = mpv->mb_work;
    macroblock->backward_prediction = macroblock->prediction + MACROBLOCK_BYTES;
    /* Coded order is Y0 to Y3, Cb, Cr. The memory has the chroma blocks first. */
    mpv->block_ptr[0] = mpv->blocks[2];
    mpv->block_ptr[1] = mpv->blocks[3];
    mpv->block_ptr[2] = mpv->blocks[4];
    mpv->block_ptr[3] = mpv->blocks[5];
    mpv->block_ptr[4] = mpv->blocks[0];
    mpv->block_ptr[5] = mpv->blocks[1];
}

void mpvlib_InitUseLib(FastTables *tables)
{
    DCT_FzInit(tables->dct);
    return;  /* Keeps SHC from making the call a jump. */
}

static void init_library(Sint32 count, void *work)
{
    Decoder *decoders;
    Uint8 *extra;
    FastTables *tables;

    UTY_MemsetDword(work, 0, ((count * sizeof(Decoder)) + sizeof(Decoder) + EXTRA_BYTES + sizeof(FastTables)) / 4);
    work = (void *)((((Uint32)work + sizeof(Decoder) - 1) >> DECODER_SHIFT) << DECODER_SHIFT);
    decoders = work;
    extra = (Uint8 *)(decoders + count);
    tables = (FastTables *)(extra + EXTRA_BYTES);
    _builtin_strcpy(library.version, "MPV Version 1.31 1999-11-26");
    _builtin_strcpy(library.copyright, "Copyright (c) 1997,1999 CRI");
    UTY_MemcpyDword((Uint32 *)library.cond, (const Uint32 *)first_cond, CONDITIONS);
    library.extra = extra;
    library.tables = tables;
    library.count = count;
    library.decoders = decoders;
}

static void init_picture(Picture *picture)
{
    picture->width = 0;
    picture->height = 0;
    picture->mb_width = 0;
    picture->mb_height = 0;
    picture->frame_rate = 0;
    picture->temporal_reference = 0;
    picture->coding_type = 0;
    picture->drop_frame = 0;
    picture->hours = 0;
    picture->minutes = 0;
    picture->seconds = 0;
    picture->pictures = 0;
    picture->group = 0;
}

void MPV_Finish(void)
{
}

Decoder *MPV_Create(void)
{
    Sint32 count = library.count;
    Decoder *mpv = library.decoders;
    Sint32 i;

    for (i = 0; i < count; i++, mpv++) {
        if (mpv->state == FREE) {
            mpv->state = IN_USE;
            mpv->busy_count = 0;
            UTY_MemcpyDword((Uint32 *)mpv->cond, (const Uint32 *)library.cond, CONDITIONS);
            MPVERR_InitErrInf(&mpv->err);
            MPVCMC_InitObj(mpv);
            init_dct(mpv);
            init_picture(&mpv->picture);
            return mpv;
        }
    }
    return NULL;
}

static void init_dct(Decoder *mpv)
{
    DctParams *params = &mpv->dct;

    DCT_FzInitPa(params);
    params->work = (Float *)mpv->mb_work;
    params->coef = mpv->coef[0];
    params->blocks = mpv->block_ptr;
}

void MPV_GetDctCnt(Decoder *mpv, Sint32 *intra, Sint32 *inter)
{
    DctParams *params = &mpv->dct;

    *intra = params->count[0];
    *inter = params->count[1];
}

Sint32 MPV_Destroy(Decoder *handle)
{
    Decoder *mpv = handle;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(NULL, ERR_DESTROY);
    }
    mpv->state = FREE;
    return 0;
}

Sint32 MPV_SetCond(Decoder *handle, Sint32 cond, Sint32 value)
{
    Decoder *mpv = handle;
    Sint32 *conditions;

    if (mpv == NULL) {
        set_all(cond, value);
        conditions = library.cond;
    } else {
        if (MPVLIB_CheckHn(mpv) != 0) {
            return MPVERR_SetCode(NULL, ERR_SET_COND);
        }
        conditions = mpv->cond;
    }
    conditions[cond] = value;
    return 0;
}

static void set_all(Sint32 cond, Sint32 value)
{
    Sint32 count = library.count;
    Decoder *mpv = library.decoders;
    Sint32 i;

    for (i = 0; i < count; i++, mpv++) {
        if (mpv->state == IN_USE) {
            mpv->cond[cond] = value;
        }
    }
}

Sint32 MPVLIB_CheckHn(Decoder *mpv)
{
    last_checked = mpv;
    if (mpv == NULL || mpv->state != IN_USE) {
        return -1;
    }
    return 0;
}
