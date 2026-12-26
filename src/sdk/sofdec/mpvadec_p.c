/* CRI MPV: the macroblocks of a P picture. The library keeps this code in section PSGSFD02. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define COEFS 64
#define CONDITIONS 8
#define AHEAD 8
#define ADDRESS_LENGTH 15
#define TYPE_SHIFT 10
#define STUFFING 34
#define ESCAPE 35
#define INVALID 36
#define ESCAPE_STEP 33
#define NO_STEP (-2)
#define CODE_ZEROS 23
#define QUANTIZER_BITS 5

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

/* Macroblock type flags, as in mpv_vlc.c. TYPED marks an address code that holds the type too. */
enum { INTRA = 1, PATTERN = 2, BACKWARD = 4, FORWARD = 8, QUANT = 16, TYPED = 32 };
enum { MAKE_FORWARD = 2 };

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
    void *func;
    void *obj;
    Sint32 code;
    Sint32 missed;
    Sint32 recovered;
} ErrorInfo;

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
typedef Sint32 (*DecodeFunc)(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed);
typedef void (*SkipFunc)(Decoder *mpv, Sint32 count);
typedef Sint32 (*BlockFunc)(Decoder *mpv);
typedef void (*MakeFunc)(Decoder *mpv);

struct Decoder {
    Uint32 bits;
    Uint32 next;
    Sint32 used;
    Uint8 *cursor;
    Uint8 tables[360];
    Sint32 cond[CONDITIONS];
    Picture picture;
    ErrorInfo errors;
    Uint8 request[60];
    Sint32 aspect_ratio;
    Sint32 bit_rate;
    Sint32 buffer_size;
    Sint32 constrained;
    Sint32 closed_group;
    Sint32 broken_link;
    Sint32 buffer_delay;
    DecodeFunc decode_mb;
    SkipFunc skip;
    BlockFunc intra_blocks;
    BlockFunc nonintra_blocks;
    MakeFunc intra_maker;
    MakeFunc makers[4];
    Sint32 quantizer;
    Motion forward;
    Motion backward;
    Sint32 index;
    Sint32 last_index;
    Sint32 type;
    Sint32 pattern;
    Sint32 predict_y;
    Sint32 predict_cb;
    Sint32 predict_cr;
    Uint8 blocks[2332];
    Uint8 intra_matrix[COEFS];
    Uint8 nonintra_matrix[COEFS];
    Uint8 work[1536];
    Sint8 positions[1200][2];
};

/* The reader takes fields from bits, high bit first. next is the word after it, and cursor is past next. */
#define READ_WORD(word) \
    { \
        (word) = (Sint8)*cursor; \
        cursor = cursor + 1; \
        (word) <<= 8; \
        (word) |= *cursor; \
        cursor = cursor + 1; \
        (word) <<= 8; \
        (word) |= *cursor; \
        cursor = cursor + 1; \
        (word) <<= 8; \
        (word) |= *cursor; \
        cursor = cursor + 1; \
    }

#define TAKE(width, value) \
    { \
        if (used >= 32 - (width)) { \
            used -= 32 - (width); \
            if (used != 0) { \
                bits |= next >> ((width) - used); \
                (value) = bits >> (32 - (width)); \
                bits = next << used; \
            } else { \
                (value) = bits >> (32 - (width)); \
                bits = next; \
            } \
            READ_WORD(next); \
        } else { \
            used += (width); \
            (value) = bits >> (32 - (width)); \
            bits <<= (width); \
        } \
    }

#define SKIP(width) \
    { \
        used += (width); \
        if (used >= 32) { \
            used -= 32; \
            bits = next << used; \
            READ_WORD(next); \
        } else { \
            bits <<= (width); \
        } \
    }

#define PEEK(width, value) \
    { \
        (value) = bits >> (32 - (width)); \
        if (used > 32 - (width)) \
            (value) |= next >> (64 - (width) - used); \
    }

#define LOAD_READER() \
    { \
        bits = mpv->bits; \
        next = mpv->next; \
        used = mpv->used; \
        cursor = mpv->cursor; \
    }

#define SAVE_READER() \
    { \
        mpv->bits = bits; \
        mpv->next = next; \
        mpv->used = used; \
        mpv->cursor = cursor; \
    }

/* Reads the step to the next macroblock into entry. The if (0) never runs; the disc's registers need it. */
#define READ_STEP(long_codes, short_codes) \
    { \
        start = mpv->index; \
    read_step: \
        PEEK(11, code); \
        if ((code >> 7) == 0) \
            entry = (long_codes)[code]; \
        else \
            entry = (short_codes)[code >> 6]; \
        length = entry & ADDRESS_LENGTH; \
        SKIP(length); \
        if (0) \
            goto picture_done; \
        step = (Uint8)(entry >> 2) >> 2; \
        if (step == STUFFING) \
            goto read_step; \
        if (step == ESCAPE) { \
            mpv->index += ESCAPE_STEP; \
            goto read_step; \
        } \
        if (step == INVALID) \
            goto bad_step; \
        mpv->index += step; \
        entry >>= TYPE_SHIFT; \
        mpv->type = entry; \
        if (mpv->index <= mpv->last_index) \
            goto good_step; \
    bad_step: \
        entry = (Uint32)NO_STEP; \
        goto end_step; \
    good_step: \
        entry = mpv->index - start; \
    end_step: \
        if (entry == (Uint32)NO_STEP) \
            goto picture_done; \
    }

/* A pattern entry holds the length of its code in the low byte and the pattern above it. */
#define READ_PATTERN() \
    { \
        if (mpv->type & PATTERN) { \
            PEEK(9, code); \
            packed = mpvvlc_cbp[code]; \
            mpv->pattern = (packed & ~15UL) << (24 - 8); \
            length = packed & 0xff; \
            SKIP(length); \
        } else { \
            mpv->pattern = 0; \
        } \
    }

extern const Sint16 *mpvvlc_mbai_p_0;
extern const Sint16 *mpvvlc_mbai_p_1;
extern const Sint16 *mpvvlc_p_mbtype;
extern const Sint16 *mpvvlc_cbp;

Sint32 mpvdec_GoNextDelim(Uint8 **data, Sint32 *size, Sint32 *consumed);
void mpvdec_ResetMv(Motion *motion);
void mpvdec_ResetDc(Decoder *mpv);
Sint32 mpvdec_MotionSub(Decoder *mpv, Motion *motion, Sint32 *vector, Sint32 *predictor);

Sint32 mpvdec_DecPpicMb(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed)
{
    register Uint8 *cursor;
    register Sint32 used;
    register Uint32 bits;
    register Uint32 next;
    Uint32 code;
    Uint32 packed;
    register Uint32 entry;
    register Sint32 length;
    Sint32 step;
    register Sint32 start;
    register Bool first;
    Uint32 end;
    Uint32 span;
    Sint32 count;

    first = TRUE;
    LOAD_READER();

next_macroblock:
    PEEK(CODE_ZEROS, entry);
    if (entry == 0)
        goto picture_done;
    READ_STEP(mpvvlc_mbai_p_0, mpvvlc_mbai_p_1);
    if (!first && entry > 1) {
        mpv->skip(mpv, entry);
        mpvdec_ResetMv(&mpv->forward);
        mpvdec_ResetDc(mpv);
    }
    if (!(mpv->type & TYPED)) {
        PEEK(5, code);
        packed = mpvvlc_p_mbtype[code];
        mpv->type = packed >> 8;
        length = packed & 0xff;
        SKIP(length);
    }
    if (mpv->type & QUANT)
        TAKE(QUANTIZER_BITS, mpv->quantizer);
    if (mpv->type & FORWARD) {
        SAVE_READER();
        entry = mpvdec_MotionSub(mpv, &mpv->forward, &mpv->forward.x, &mpv->forward.predict_x);
        code = mpvdec_MotionSub(mpv, &mpv->forward, &mpv->forward.y, &mpv->forward.predict_y);
        bits = mpv->bits;
        next = mpv->next;
        used = mpv->used;
        entry |= code;
        cursor = mpv->cursor;
        if (entry != 0)
            goto picture_done;
    } else {
        mpvdec_ResetMv(&mpv->forward);
    }
    READ_PATTERN();
    SAVE_READER();
    if (mpv->type & INTRA) {
        mpv->intra_blocks(mpv);
        mpv->intra_maker(mpv);
    } else {
        if (mpv->pattern != 0)
            mpv->nonintra_blocks(mpv);
        mpv->makers[MAKE_FORWARD](mpv);
        mpvdec_ResetDc(mpv);
    }
    LOAD_READER();
    first = FALSE;
    goto next_macroblock;

picture_done:
    end = (used + 7) >> 3;
    cursor -= AHEAD;
    end += (Uint32)cursor;
    span = end - (Uint32)*data;
    count = span;
    *consumed += count;
    *size -= count;
    *data = (Uint8 *)end;
    mpvdec_GoNextDelim(data, size, consumed);
    if (0)
        return entry;
    return 0;
}
