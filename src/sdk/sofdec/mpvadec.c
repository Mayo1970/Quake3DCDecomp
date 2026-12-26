/* CRI MPV: the MPEG-1 video layers, sequence, group, picture and slice. mpvadec_i.c, _p.c and _b.c hold
 * the macroblock decoders (section PSGSFD02), and _d.c the code that comes after them. */
#define NULL 0
#define TRUE 1
#define COEFS 64
#define CONDITIONS 8
#define AHEAD 8
#define CODE_BYTES 4
#define NO_LAYER (-1)
#define ERR_NO_DELIMITER (-2)
#define ERR_END (-3)
#define ERR_PICTURE ((Sint32)0xff03020c)
#define ANY (-1)
#define MB_SHIFT 4
#define MB_SIDE 16
#define EXTRA_BITS 9
#define QUANTIZER_BITS 5
#define MOTION_BITS 5
#define FLAT_16 0x10101010
#define FIELD(width) ((1 << (width)) - 1)

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef long Sint32;
typedef unsigned long Uint32;

enum { SEQUENCE = 64, GROUP = 8, PICTURE = 4, SLICE = 1, FIRST_SLICE = 2, EXTENSION = 16, USER_DATA = 32 };
enum { NONE, I, P, B, D, TYPES };
enum { COND_RECOVER = 1, COND_COLOR, COND_TEXTURE_ONLY = 4 };
enum { ROW, COLUMN };
enum { MAKE_BACKWARD = 1, MAKE_FORWARD, MAKE_BOTH };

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

typedef struct {
    Uint8 *data;
    Sint32 size;
} Input;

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

/* Starts after the 4-byte start code at *data. */
#define START_HEADER(data) \
    { \
        cursor = (Uint8 *)(((Uint32)*(data) + 4) & ~3UL); \
        used = *(const Sint32 *)(data) + 4; \
        used -= (Sint32)cursor; \
        used *= 8; \
        READ_WORD(bits); \
        bits <<= used; \
        READ_WORD(next); \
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

#define TAKE_FLAG(value) \
    { \
        (value) = (Sint32)bits < 0; \
        if (used == 31) { \
            used = 0; \
            bits = next; \
            READ_WORD(next); \
        } else { \
            used++; \
            bits = bits << 1; \
        } \
    }

#define SAVE_READER() \
    { \
        mpv->bits = bits; \
        mpv->next = next; \
        mpv->used = used; \
        mpv->cursor = cursor; \
    }

extern const Sint8 mpvbdec_zigzag[COEFS];
extern const Uint8 mpvbdec_dfl_iqm[COEFS];

void UTY_MemcpyDword(Uint32 *dst, const Uint32 *src, Uint32 count);
void UTY_MemsetDword(Uint32 *dst, Uint32 value, Uint32 count);
Sint32 MPVLIB_CheckHn(Decoder *mpv);
Sint32 MPVERR_SetCode(Decoder *mpv, Sint32 code);
Sint32 MPV_CheckDelim(Uint8 *data);
Uint8 *MPV_SearchDelim(Uint8 *data, Sint32 size, Sint32 mask);

Sint32 MPVMDEC_IntraBlocks(Decoder *mpv);
Sint32 MPVMDEC_NintraBlocks(Decoder *mpv);
Sint32 MPVCDEC_IntraBlocks(Decoder *mpv);
Sint32 MPVCDEC_NintraBlocks(Decoder *mpv);
void MPVMMC_PpicSkipped(Decoder *mpv, Sint32 count);
void MPVMMC_BpicSkipped(Decoder *mpv, Sint32 count);
void MPVCMC_PpicSkipped(Decoder *mpv, Sint32 count);
void MPVCMC_BpicSkipped(Decoder *mpv, Sint32 count);
void MPVCMC_IntraRt(Decoder *mpv);
void MPVCMC_IntraTa(Decoder *mpv);
void MPVCMC_ForwardRt(Decoder *mpv);
void MPVCMC_ForwardTa(Decoder *mpv);
void MPVCMC_Backward(Decoder *mpv);
void MPVCMC_BiDirect(Decoder *mpv);

Sint32 mpvdec_DecShc(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed);
void mpvdec_InitIqm(Decoder *mpv);
void mpvdec_InitNqm(Decoder *mpv);
void mpvdec_InitMbAdr2Pos(Decoder *mpv);
Sint32 mpvdec_DecGsc(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed);
Sint32 mpvdec_DecPsc(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed);
Sint32 mpvdec_GoNextLayer(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed, Sint32 mask);
Sint32 mpvdec_GoNextDelim(Uint8 **data, Sint32 *size, Sint32 *consumed);
Sint32 mpvdec_Recover(Decoder *mpv, Sint32 mask, Uint8 **data, Sint32 *size, Sint32 *consumed);
Sint32 mpvdec_DecSlice(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed);
Sint32 mpvdec_DecIpicMb(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed);
Sint32 mpvdec_DecPpicMb(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed);
Sint32 mpvdec_DecBpicMb(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed);
Sint32 mpvdec_DecDpicMb(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed);
void mpvdec_ResetMv(Motion *motion);
void mpvdec_ResetDc(Decoder *mpv);

/* Each table is indexed by color output, then by picture type. */
static const DecodeFunc decode_mb[TYPES] = {
    NULL, mpvdec_DecIpicMb, mpvdec_DecPpicMb, mpvdec_DecBpicMb, mpvdec_DecDpicMb,
};
static const SkipFunc skip_mb[2][TYPES] = {
    { NULL, NULL, MPVMMC_PpicSkipped, MPVMMC_BpicSkipped, NULL },
    { NULL, NULL, MPVCMC_PpicSkipped, MPVCMC_BpicSkipped, NULL },
};
static const BlockFunc decode_intra[2] = { MPVMDEC_IntraBlocks, MPVCDEC_IntraBlocks };
static const BlockFunc decode_nonintra[2] = { MPVMDEC_NintraBlocks, MPVCDEC_NintraBlocks };
static const MakeFunc make_intra[2][2][TYPES] = {
    {
        { NULL, NULL, NULL, NULL, NULL },
        { NULL, MPVCMC_IntraRt, MPVCMC_IntraRt, MPVCMC_IntraTa, NULL },
    },
    {
        { NULL, NULL, NULL, NULL, NULL },
        { NULL, MPVCMC_IntraTa, MPVCMC_IntraTa, MPVCMC_IntraTa, NULL },
    },
};
static const MakeFunc make_forward[2][TYPES] = {
    { NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, MPVCMC_ForwardRt, MPVCMC_ForwardTa, NULL },
};
static const MakeFunc make_backward[2][TYPES] = {
    { NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, MPVCMC_Backward, NULL },
};
static const MakeFunc make_both[2][TYPES] = {
    { NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, MPVCMC_BiDirect, NULL },
};

#pragma inline(mpvdec_InitIqm, mpvdec_InitNqm)

/* Reads the headers up to the first slice of the next picture. */
Sint32 MPV_DecodePicAtr(Decoder *handle, Input *input, Sint32 *consumed)
{
    Decoder *mpv = handle;
    Uint8 *data;
    Sint32 size;
    Sint32 status;
    Sint32 delimiter;

    if (MPVLIB_CheckHn(mpv) != 0)
        return MPVERR_SetCode(NULL, ERR_PICTURE);
    data = input->data;
    size = input->size;
    *consumed = 0;
    for (;;) {
        status = mpvdec_Recover(mpv, SEQUENCE | GROUP | PICTURE, &data, &size, consumed);
        if (status != 0)
            return MPVERR_SetCode(mpv, status);
        delimiter = MPV_CheckDelim(data);
        switch (delimiter) {
        case SEQUENCE:
            status = mpvdec_DecShc(mpv, &data, &size, consumed);
            if (status == NO_LAYER)
                continue;
            if (status != 0)
                goto done;
        case GROUP:
            status = mpvdec_DecGsc(mpv, &data, &size, consumed);
            if (status != 0)
                continue;
        case PICTURE:
            status = mpvdec_DecPsc(mpv, &data, &size, consumed);
            if (status != 0)
                continue;
            goto done;
        }
    }
done:
    return status;
}

/* The sequence header. A matrix in the stream comes in zigzag order. */
Sint32 mpvdec_DecShc(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed)
{
    Picture *picture;
    register Uint8 *cursor;
    register Sint32 used;
    register Uint32 next;
    register Uint32 bits;
    register Sint32 present;
    Sint32 i;
    register Uint32 weight;
    Uint32 end;
    Sint32 bytes;

    picture = &mpv->picture;
    START_HEADER(data);
    TAKE(12, picture->width);
    TAKE(12, picture->height);
    TAKE(4, mpv->aspect_ratio);
    TAKE(4, picture->frame_rate);
    TAKE(18, mpv->bit_rate);
    SKIP(1);
    TAKE(10, mpv->buffer_size);
    TAKE_FLAG(mpv->constrained);
    TAKE_FLAG(present);
    if (present) {
        for (i = 0; i < COEFS; i++) {
            TAKE(8, weight);
            mpv->intra_matrix[mpvbdec_zigzag[i]] = weight;
        }
    } else {
        mpvdec_InitIqm(mpv);
    }
    TAKE_FLAG(present);
    if (present) {
        for (i = 0; i < COEFS; i++) {
            TAKE(8, weight);
            mpv->nonintra_matrix[mpvbdec_zigzag[i]] = weight;
        }
    } else {
        mpvdec_InitNqm(mpv);
    }
    picture->mb_width = (picture->width + MB_SIDE - 1) >> MB_SHIFT;
    picture->mb_height = (picture->height + MB_SIDE - 1) >> MB_SHIFT;
    mpv->last_index = picture->mb_height * picture->mb_width - 1;
    mpvdec_InitMbAdr2Pos(mpv);
    end = (used + 7) >> 3;
    cursor -= AHEAD;
    end += (Uint32)cursor;
    bytes = end - (Uint32)*data;
    *consumed += bytes;
    *size -= bytes;
    *data = (Uint8 *)end;
    return mpvdec_GoNextLayer(mpv, data, size, consumed, GROUP);
}

void mpvdec_InitIqm(Decoder *mpv)
{
    UTY_MemcpyDword((Uint32 *)mpv->intra_matrix, (const Uint32 *)mpvbdec_dfl_iqm, COEFS / 4);
    return;
}

void mpvdec_InitNqm(Decoder *mpv)
{
    UTY_MemsetDword((Uint32 *)mpv->nonintra_matrix, FLAT_16, COEFS / 4);
    return;
}

void mpvdec_InitMbAdr2Pos(Decoder *mpv)
{
    Sint32 row;
    Sint32 column;
    Sint32 width;
    Sint8 *position;
    Sint8 *end;

    width = mpv->picture.mb_width;
    row = 0;
    column = 0;
    position = (Sint8 *)&mpv->positions;
    end = position + sizeof(mpv->positions);
    for (; position < end; position += 2, column++) {
        if (column >= width) {
            row++;
            column = 0;
        }
        position[ROW] = row;
        position[COLUMN] = column;
    }
}

/* The group header holds a time code. The bit between minutes and seconds is a marker. */
Sint32 mpvdec_DecGsc(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed)
{
    Picture *picture;
    Uint8 *cursor;
    Sint32 used;
    Uint32 next;
    Uint32 bits;
    Uint32 time;
    Sint32 end;
    Sint32 bytes;

    picture = &mpv->picture;
    picture->group++;
    START_HEADER(data);
    TAKE(25, time);
    picture->pictures = time & FIELD(6);
    time >>= 6;
    picture->seconds = time & FIELD(6);
    time >>= 7;
    picture->minutes = time & FIELD(6);
    time >>= 6;
    picture->hours = time & FIELD(5);
    time >>= 5;
    picture->drop_frame = time;
    TAKE_FLAG(mpv->closed_group);
    TAKE_FLAG(mpv->broken_link);
    end = (Sint32)(cursor - AHEAD) + ((used + 7) >> 3);
    bytes = end - (Sint32)*data;
    *consumed += bytes;
    *size -= bytes;
    *data = (Uint8 *)end;
    return mpvdec_GoNextLayer(mpv, data, size, consumed, PICTURE);
}

/* The picture header. It also selects the macroblock functions for the picture type. */
Sint32 mpvdec_DecPsc(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed)
{
    Picture *picture;
    Motion *motion;
    register Uint8 *cursor;
    register Sint32 used;
    register Uint32 next;
    register Uint32 bits;
    Sint32 type;
    register Sint32 code;
    Sint32 color;
    Sint32 extra;
    Sint32 end;
    register Sint32 bytes;

    picture = &mpv->picture;
    START_HEADER(data);
    TAKE(10, picture->temporal_reference);
    TAKE(3, picture->coding_type);
    TAKE(16, mpv->buffer_delay);
    type = picture->coding_type;
    if (type == P || type == B) {
        motion = &mpv->forward;
        TAKE_FLAG(motion->full_pel);
        TAKE(3, code);
        motion->size = --code;
        motion->shift = 32 - MOTION_BITS - code;
        motion->scale = 1 << code;
        if (type == B) {
            motion = &mpv->backward;
            TAKE_FLAG(motion->full_pel);
            {
                Uint32 peek = bits >> 29;

                if (used >= 29) {
                    used -= 29;
                    if (used != 0) {
                        bits |= next >> (3 - used);
                        code = bits >> 29;
                        bits = next << used;
                    } else {
                        code = peek;
                        bits = next;
                    }
                    READ_WORD(next);
                } else {
                    used += 3;
                    code = peek;
                    bits <<= 3;
                }
            }
            motion->size = --code;
            motion->shift = 32 - MOTION_BITS - code;
            motion->scale = 1 << code;
        }
    }
    color = mpv->cond[COND_COLOR];
    mpv->decode_mb = decode_mb[type];
    mpv->skip = skip_mb[color][type];
    mpv->intra_blocks = decode_intra[color];
    mpv->nonintra_blocks = decode_nonintra[color];
    mpv->intra_maker = make_intra[mpv->cond[COND_TEXTURE_ONLY]][color][type];
    mpv->makers[MAKE_BACKWARD] = make_backward[color][type];
    mpv->makers[MAKE_FORWARD] = make_forward[color][type];
    mpv->makers[MAKE_BOTH] = make_both[color][type];
    for (;;) {
        extra = (Sint32)bits < 0;
        if (extra == 0) {
            used++;
            if (used >= 32) {
                used -= 32;
                cursor += 4;
            }
            break;
        }
        used += EXTRA_BITS;
        if (used >= 32) {
            used -= 32;
            bits = next << used;
            next = (Sint8)*cursor++;
            next <<= 8;
            next |= *cursor;
            cursor = cursor + 1;
            next <<= 8;
            next |= *cursor;
            cursor = cursor + 1;
            next <<= 8;
            next |= *cursor;
            cursor = cursor + 1;
        } else {
            bits <<= EXTRA_BITS;
        }
        bytes = ((used + 7) >> 3) + (Sint32)(cursor - AHEAD);
        bytes -= (Sint32)*data;
        if (*size <= bytes) {
            *consumed += *size;
            *data += *size;
            *size = 0;
            return ERR_END;
        }
    }
    end = (used + 7) >> 3;
    cursor -= AHEAD;
    end += (Sint32)cursor;
    bytes = end - (Sint32)*data;
    *consumed += bytes;
    *size -= bytes;
    *data = (Uint8 *)end;
    return mpvdec_GoNextLayer(mpv, data, size, consumed, FIRST_SLICE);
}

/* Goes past one extension and one user data block to the next header, which must be one that mask allows. */
Sint32 mpvdec_GoNextLayer(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed, Sint32 mask)
{
    Sint32 kind = mpvdec_GoNextDelim(data, size, consumed);

    (void)mpv;
    if (kind == 0)
        return NO_LAYER;
    if (kind == EXTENSION) {
        *data += CODE_BYTES;
        *size -= CODE_BYTES;
        *consumed += CODE_BYTES;
        kind = mpvdec_GoNextDelim(data, size, consumed);
        if (kind == 0)
            return NO_LAYER;
    }
    if (kind == USER_DATA) {
        *data += CODE_BYTES;
        *size -= CODE_BYTES;
        *consumed += CODE_BYTES;
        kind = mpvdec_GoNextDelim(data, size, consumed);
        if (kind == 0)
            return NO_LAYER;
    }
    if (!(kind & mask))
        return NO_LAYER;
    return 0;
}

Sint32 mpvdec_GoNextDelim(Uint8 **data, Sint32 *size, Sint32 *consumed)
{
    Uint8 *delimiter;
    Sint32 kind;
    Sint32 bytes;

    delimiter = MPV_SearchDelim(*data, *size, ANY);
    if (delimiter == NULL) {
        kind = 0;
        bytes = *size;
    } else {
        kind = MPV_CheckDelim(delimiter);
        bytes = delimiter - *data;
    }
    *data += bytes;
    *size -= bytes;
    *consumed += bytes;
    return kind;
}

/* Decodes slices until another kind of start code comes. */
Sint32 MPVDEC_DecPicture(Decoder *mpv, Uint8 *data, Sint32 size, Sint32 *consumed)
{
    Sint32 status;
    Sint32 kind;

    *consumed = 0;
    for (;;) {
        status = mpvdec_Recover(mpv, ANY, &data, &size, consumed);
        if (status != 0)
            return MPVERR_SetCode(mpv, status);
        kind = MPV_CheckDelim(data);
        if (!(kind & SLICE))
            break;
        mpvdec_DecSlice(mpv, &data, &size, consumed);
    }
    return 0;
}

/* Goes to the next start code that mask allows when the data does not begin with one. */
Sint32 mpvdec_Recover(Decoder *mpv, Sint32 mask, Uint8 **data, Sint32 *size, Sint32 *consumed)
{
    ErrorInfo *errors;
    Uint8 *delimiter;

    if (!(MPV_CheckDelim(*data) & mask)) {
        errors = &mpv->errors;
        errors->missed++;
        if (mpv->cond[COND_RECOVER] == 0) {
            return ERR_NO_DELIMITER;
        } else {
            delimiter = MPV_SearchDelim(*data, *size, mask);
            if (delimiter == NULL) {
                *consumed += *size;
                *data += *size;
                *size = 0;
                return ERR_END;
            } else {
                *consumed += delimiter - *data;
                *size -= delimiter - *data;
                *data = delimiter;
                errors->recovered++;
            }
        }
    }
    return 0;
}

/* The low byte of a slice's start code is its macroblock row, from 1. */
Sint32 mpvdec_DecSlice(Decoder *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed)
{
    Uint8 *cursor;
    Sint32 used;
    register Uint32 next;
    register Uint32 bits;
    Uint32 start_code;
    register Sint32 extra;
    Sint32 bytes;

    cursor = (Uint8 *)((Uint32)*data & ~3UL);
    used = *(const Sint32 *)data - (Sint32)cursor;
    used *= 8;
    READ_WORD(bits);
    bits <<= used;
    READ_WORD(next);
    if (used != 0) {
        bits |= next >> (32 - used);
        start_code = bits;
        bits = next << used;
    } else {
        start_code = bits;
        bits = next;
    }
    READ_WORD(next);
    mpv->index = ((start_code & 0xff) - 1) * mpv->picture.mb_width - 1;
    TAKE(QUANTIZER_BITS, mpv->quantizer);
    mpvdec_ResetMv(&mpv->forward);
    mpvdec_ResetMv(&mpv->backward);
    mpvdec_ResetDc(mpv);
    for (;;) {
        extra = (Sint32)bits < 0;
        if (extra == 0) {
            SKIP(1);
            break;
        } else {
            SKIP(EXTRA_BITS);
            bytes = (used + 7) >> 3;
            bytes += (Uint32)(cursor - AHEAD);
            bytes -= (Uint32)*data;
            if (*size <= bytes) {
                *consumed += *size;
                *data += *size;
                *size = 0;
                return ERR_END;
            }
        }
    }
    SAVE_READER();
    return mpv->decode_mb(mpv, data, size, consumed);
}
