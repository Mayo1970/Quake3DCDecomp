/* CRI MPS: decodes the pack, system and packet headers of an MPEG-1 system stream. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define CODE_SIZE 4
#define PREFIX_SIZE 3
#define PACK_SIZE 12
#define NO_STAMP (-1)
#define STUFFING 0xff
#define SHORT_LENGTH 2

#define ERR_DECODE ((Sint32)0xff020301UL)
#define ERR_LENGTH ((Sint32)0xff020302UL)

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

enum { AUDIO, VIDEO, OTHER, SYSTEMS };
enum { KIND_AUDIO, KIND_VIDEO, KIND_PRIVATE, KIND_PADDING, KIND_OTHER };
enum { FOUND_NONE = 0, FOUND_PACK = 0x10000, FOUND_SYSTEM = 0x20000, FOUND_PACKET = 0x40000, FOUND_END = 0x80000 };
enum {
    ID_PRIVATE_1 = 0xbd, ID_PADDING, ID_PRIVATE_2, ID_AUDIO_FIRST, ID_AUDIO_LAST = 0xdf,
    ID_VIDEO_FIRST, ID_VIDEO_LAST = 0xef
};
enum { FIELD_BUFFER = 1, FIELD_PTS = 2, FIELD_PTS_DTS = 3 };

typedef struct {
    Bool mpeg1;
    Sint32 clock;
    Sint32 mux_rate;
} PackHeader;

typedef struct {
    Sint32 length;
    Sint32 rate_bound;
    Sint32 audio_bound;
    Sint32 video_bound;
    Bool fixed_rate;
    Bool constrained;
    Bool audio_lock;
    Bool video_lock;
} SystemHeader;

typedef struct {
    Sint32 stream_id;
    Sint32 kind;
    Sint32 channel;
    Sint32 length;
    Sint32 buffer_size;
    Sint32 pts;
    Sint32 dts;
    Sint32 payload;
} PacketHeader;

typedef struct {
    Sint32 state[4];
    Sint32 length_size;
    PackHeader pack;
    SystemHeader last_system;
    SystemHeader systems[SYSTEMS];
    PacketHeader packet;
} Mps;

/* The bit reader: cur holds the next bits, ahead the 32 bits after them, and bit counts the used bits of cur. */
#define LOAD(word) { \
    (word) = (Uint32)(Sint8)*next; \
    next++; \
    (word) <<= 8; \
    (word) |= *next; \
    next++; \
    (word) <<= 8; \
    (word) |= *next; \
    next++; \
    (word) <<= 8; \
    (word) |= *next; \
    next++; \
}

#define TAKE_BLOCK(count, out) { \
    if (bit >= 32 - (count)) { \
        bit -= 32 - (count); \
        if (bit != 0) { \
            cur |= ahead >> ((count) - bit); \
            (out) = cur >> (32 - (count)); \
            cur = ahead << bit; \
        } else { \
            (out) = cur >> (32 - (count)); \
            cur = ahead; \
        } \
        LOAD(ahead); \
    } else { \
        bit += (count); \
        (out) = cur >> (32 - (count)); \
        cur <<= (count); \
    } \
}

#define TAKE(count, out) do TAKE_BLOCK(count, out) while (0)

/* TAKE for two bits, with the shift in a second step. */
#define TAKE_2(out) do { \
    if (bit >= 30) { \
        bit -= 30; \
        if (bit != 0) { \
            cur |= ahead >> 1; \
            (out) = cur; \
            (out) >>= 30; \
            cur = ahead << 1; \
        } else { \
            (out) = cur; \
            (out) >>= 30; \
            cur = ahead; \
        } \
        LOAD(ahead); \
    } else { \
        bit += 2; \
        (out) = cur; \
        (out) >>= 30; \
        cur <<= 2; \
    } \
} while (0)

#define SKIP(count, width) do { \
    bit += (count); \
    if (bit >= (width)) { \
        bit -= (width); \
        cur = ahead << bit; \
        LOAD(ahead); \
    } else { \
        cur <<= (count); \
    } \
} while (0)

#define TAKE_FLAG(out) do { \
    (out) = (Sint32)cur < 0; \
    if (bit == 31) { \
        bit = 0; \
        cur = ahead; \
        LOAD(ahead); \
    } else { \
        bit++; \
        cur <<= 1; \
    } \
} while (0)

#define PEEK(count, out) do { \
    (out) = cur >> (32 - (count)); \
    if (bit > 32 - (count)) { \
        (out) |= ahead >> (64 - (count) - bit); \
    } \
} while (0)

/* The 33-bit time stamps lose their top bit, and count at 22.5 kHz in place of 90 kHz. */
#define STAMP(high, middle, low) (((high) << 28) | ((middle) << 13) | ((low) >> 2))

#define TAKE_STAMP(out) { \
    SKIP(4, 32); \
    TAKE(3, high); \
    SKIP(1, 32); \
    TAKE(15, middle); \
    SKIP(1, 32); \
    TAKE(15, low); \
    SKIP(1, 32); \
    (out) = STAMP(high, middle, low); \
}

Sint32 MPSLIB_CheckHn(Mps *mps);
Sint32 MPSLIB_SetErr(Mps *mps, Sint32 code);
Sint32 MPSDEL_CheckDelim(const Uint8 *data);
static Bool decode_header(Mps *mps, const Uint8 *data, Sint32 size, Sint32 *used, Sint32 *found);
static void decode_pack(PackHeader *out, const Uint8 *data, Sint32 *used);
static void decode_system(SystemHeader *out, const Uint8 *data, Sint32 *used);
static void decode_packet(PacketHeader *out, const Uint8 *data, Sint32 *used, Sint32 length_size);

void MPSDEC_Init(void)
{
}

void MPSDEC_Finish(void)
{
}

Sint32 MPS_SetPketLenField(Mps *mps, Sint32 size)
{
    if (MPSLIB_CheckHn(mps) != 0) {
        return MPSLIB_SetErr(NULL, ERR_LENGTH);
    }
    mps->length_size = size;
    return 0;
}

/* Decodes headers up to the first packet, and tells which kinds it found. */
Sint32 MPS_DecHd(Mps *mps, const Uint8 *data, Sint32 size, Sint32 *used, Sint32 *found)
{
    Sint32 step;
    Sint32 kind;
    Bool more;
    Sint32 index;

    *used = 0;
    *found = FOUND_NONE;
    if (MPSLIB_CheckHn(mps) != 0) {
        return MPSLIB_SetErr(NULL, ERR_DECODE);
    }
    while (size >= CODE_SIZE) {
        more = decode_header(mps, data, size, &step, &kind);
        *found |= kind;
        data += step;
        size -= step;
        *used += step;
        if (!more) {
            break;
        }
    }
    if (*found & FOUND_SYSTEM) {
        SystemHeader *system = &mps->last_system;

        if (system->audio_bound != 0) {
            index = AUDIO;
        } else if (system->video_bound != 0) {
            index = VIDEO;
        } else {
            index = OTHER;
        }
        mps->systems[index] = mps->last_system;
    }
    return 0;
}

static Bool decode_header(Mps *mps, const Uint8 *data, Sint32 size, Sint32 *used, Sint32 *found)
{
    Bool more = FALSE;

    (void)size;
    *used = 0;
    *found = MPSDEL_CheckDelim(data);
    switch (*found) {
    case FOUND_END:
        break;
    case FOUND_PACK:
        decode_pack(&mps->pack, data, used);
        more = TRUE;
        break;
    case FOUND_SYSTEM:
        decode_system(&mps->last_system, data, used);
        more = TRUE;
        break;
    case FOUND_PACKET:
        decode_packet(&mps->packet, data, used, mps->length_size);
        break;
    }
    return more;
}

static void decode_pack(PackHeader *out, const Uint8 *data, Sint32 *used)
{
    Uint32 mark;
    Uint32 rate;
    Sint32 high;
    Sint32 middle;
    Sint32 low;
    register const Uint8 *next;
    register Sint32 bit;
    Uint32 cur;
    register Uint32 ahead;
    Sint32 width;

    bit = (Sint32)data;
    width = 32;
    next = (const Uint8 *)((Uint32)(bit + CODE_SIZE) & ~3UL);
    bit += CODE_SIZE;
    bit -= (Sint32)next;
    bit *= 8;
    LOAD(cur);
    LOAD(ahead);
    cur <<= bit;
    TAKE_2(mark);
    SKIP(2, width);
    TAKE(3, high);
    SKIP(1, width);
    TAKE(15, middle);
    SKIP(1, width);
    TAKE(15, low);
    SKIP(1, width);
    SKIP(1, width);
    TAKE(22, rate);
    SKIP(1, width);
    if (0) {
        if (high) {
        }
    }
    out->mpeg1 = mark ? FALSE : TRUE;
    out->clock = STAMP(high, middle, low);
    out->mux_rate = rate;
    *used = PACK_SIZE;
}

static void decode_system(SystemHeader *out, const Uint8 *data, Sint32 *used)
{
    const Uint8 *end;
    const Uint8 *next;
    Sint32 bit;
    Bool more;
    Uint32 cur;
    Uint32 ahead;

    next = (const Uint8 *)((Uint32)(data + CODE_SIZE) & ~3UL);
    bit = (Sint32)data;
    bit += CODE_SIZE;
    bit -= (Sint32)next;
    bit *= 8;
    LOAD(cur);
    LOAD(ahead);
    cur <<= bit;
    TAKE(16, out->length);
    SKIP(1, 32);
    TAKE(22, out->rate_bound);
    SKIP(1, 32);
    TAKE(6, out->audio_bound);
    TAKE_FLAG(out->fixed_rate);
    TAKE_FLAG(out->constrained);
    TAKE_FLAG(out->audio_lock);
    TAKE_FLAG(out->video_lock);
    SKIP(1, 32);
    TAKE(5, out->video_bound);
    SKIP(8, 32);
    /* The list of stream buffer sizes. Each entry starts with a set bit. */
    for (;;) {
        more = (Sint32)cur < 0;
        if (!more) {
            break;
        }
        SKIP(24, 32);
    }
    bit += 7;
    bit >>= 3;
    next -= 8;
    end = next + bit;
    *used = end - data;
    /* Some files have one more byte before the next packet. */
    if (MPSDEL_CheckDelim(end) == FOUND_NONE) {
        if (MPSDEL_CheckDelim(end + 1) == FOUND_PACKET) {
            ++*used;
        }
    }
}

static void decode_packet(PacketHeader *out, const Uint8 *data, Sint32 *used, Sint32 length_size)
{
    Sint32 field;
    Sint32 id;
    Sint32 kind;
    Sint32 channel;
    Sint32 scale;
    Sint32 buffer_size;
    Sint32 high;
    Sint32 middle;
    Sint32 low;
    Sint32 length_end;
    const Uint8 *end;
    register Sint32 bit;
    register Uint32 cur;
    register Uint32 ahead;
    register const Uint8 *next;

    next = (const Uint8 *)((Uint32)(data + PREFIX_SIZE) & ~3UL);
    bit = (Sint32)data;
    bit += PREFIX_SIZE;
    bit -= (Sint32)next;
    bit *= 8;
    LOAD(cur);
    LOAD(ahead);
    cur <<= bit;
    TAKE_BLOCK(8, id);
    out->stream_id = id;
    if (id >= ID_VIDEO_FIRST && id <= ID_VIDEO_LAST) {
        kind = KIND_VIDEO;
        channel = id - ID_VIDEO_FIRST;
    } else if (id >= ID_AUDIO_FIRST && id <= ID_AUDIO_LAST) {
        kind = KIND_AUDIO;
        channel = id - ID_AUDIO_FIRST;
    } else if (id == ID_PRIVATE_1) {
        kind = KIND_PRIVATE;
        channel = 1;
    } else if (id == ID_PRIVATE_2) {
        kind = KIND_PRIVATE;
        channel = 2;
    } else if (id == ID_PADDING) {
        kind = KIND_PADDING;
        channel = 0;
    } else {
        kind = KIND_OTHER;
        channel = 0;
    }
    out->kind = kind;
    out->channel = channel;
    if (length_size == SHORT_LENGTH) {
        TAKE(16, out->length);
        length_end = CODE_SIZE + SHORT_LENGTH;
    } else {
        if (bit != 0) {
            out->length = cur | (ahead >> (32 - bit));
            cur = ahead << bit;
        } else {
            out->length = cur;
            cur = ahead;
        }
        LOAD(ahead);
        length_end = CODE_SIZE + 4;
    }
    if (id == ID_PRIVATE_2 || id == ID_PADDING) {
        *used = length_end;
        out->payload = out->length;
        return;
    }
    for (;;) {
        PEEK(8, field);
        if (field != STUFFING) {
            break;
        }
        SKIP(8, 32);
    }
    PEEK(2, field);
    if (field == FIELD_BUFFER) {
        SKIP(2, 32);
        TAKE_FLAG(scale);
        TAKE(13, buffer_size);
        buffer_size <<= 7;
        if (scale) {
            buffer_size <<= 3;
        }
        out->buffer_size = buffer_size;
    }
    PEEK(4, field);
    if (field == FIELD_PTS) {
        TAKE_STAMP(out->pts);
        out->dts = NO_STAMP;
    } else if (field == FIELD_PTS_DTS) {
        TAKE_STAMP(out->pts);
        TAKE_STAMP(out->dts);
    } else {
        SKIP(8, 32);
        out->pts = NO_STAMP;
        out->dts = NO_STAMP;
    }
    end = (const Uint8 *)((Sint32)(next - 8) + ((bit + 7) >> 3));
    *used = end - data;
    out->payload = out->length + length_end - *used;
}
