/* CRI MPV: the macroblocks of an I picture. The library keeps this code in section PSGSFD02. */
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

/* The macroblock type flag for a new quantizer, as in mpv_vlc.c. */
enum { QUANT = 16 };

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

extern const Sint16 *mpvvlc_mbai_i_0;
extern const Sint16 *mpvvlc_mbai_i_1;

Sint32 mpvdec_GoNextDelim(Uint8 **data, Sint32 *size, Sint32 *consumed);

/* Decodes macroblocks up to the next start code, or up to a code that is not valid. */
Sint32 mpvdec_DecIpicMb(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed)
{
    register Uint8 *cursor;
    register Sint32 used;
    register Uint32 bits;
    register Uint32 next;
    Uint32 code;
    register Uint32 entry;
    Sint32 length;
    Sint32 step;
    Sint32 start;
    Sint32 total;
    Uint8 *end;
    Sint32 count;

    LOAD_READER();
    /* This never runs. It keeps data in its register, as in the disc's code. */
    if (0)
        return data != NULL;
    for (;;) {
        PEEK(CODE_ZEROS, code);
        if (code == 0)
            break;
        start = mpv->index;
        for (;;) {
            PEEK(12, code);
            if ((code >> 8) == 0)
                entry = mpvvlc_mbai_i_0[code];
            else
                entry = mpvvlc_mbai_i_1[code >> 6];
            length = entry & ADDRESS_LENGTH;
            SKIP(length);
            step = (Uint8)(entry >> 2) >> 2;
            if (step == STUFFING)
                continue;
            if (step == ESCAPE) {
                mpv->index += ESCAPE_STEP;
                continue;
            }
            if (step == INVALID) {
                total = NO_STEP;
            } else {
                mpv->index += step;
                mpv->type = entry >> TYPE_SHIFT;
                if (mpv->index > mpv->last_index)
                    total = NO_STEP;
                else
                    total = mpv->index - start;
            }
            if (total == NO_STEP)
                goto finish;
            break;
        }
        if (mpv->type & QUANT)
            TAKE(QUANTIZER_BITS, mpv->quantizer);
        SAVE_READER();
        mpv->intra_blocks(mpv);
        mpv->intra_maker(mpv);
        LOAD_READER();
    }
finish:
    {
        Sint32 bytes = (used + 7) >> 3;

        cursor -= AHEAD;
        end = cursor + bytes;
    }
    count = end - *data;
    *consumed += count;
    *size -= count;
    *data = end;
    mpvdec_GoNextDelim(data, size, consumed);
    return 0;
}
