/* CRI MPV: test for a B picture with no changes: one slice, first and last macroblock without data, the rest skipped. */
#define FALSE 0
#define TRUE 1
#define FIRST_SLICE_CODE 0x101
#define QUANTIZER_BITS 5
#define ESCAPE_CODE 8
#define ESCAPE_BITS 11
#define ESCAPE_COUNT 33
/* Macroblock type and a zero motion vector, in 6 bits. The backward form has 5 bits. */
#define BACKWARD_ZERO 22
#define BACKWARD_BITS 5
#define FORWARD_ZERO 11
#define FORWARD_BITS 6
#define CODE(code, bits) (((code) << 8) | (bits))

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

/* The reader keeps 64 bits: now has the next ones on top, later the word after it. pos counts the used bits of now. */
#define LOAD(word) { \
    (word) = (Uint32)(Sint8)*p; \
    p++; \
    (word) <<= 8; \
    (word) |= *p; \
    p++; \
    (word) <<= 8; \
    (word) |= *p; \
    p++; \
    (word) <<= 8; \
    (word) |= *p; \
    p++; \
}
#define TAKE(n, out) { \
    if (pos >= 32 - (n)) { \
        pos -= 32 - (n); \
        if (pos != 0) { \
            now |= later >> ((n) - pos); \
            (out) = now >> (32 - (n)); \
            now = later << pos; \
        } else { \
            (out) = now >> (32 - (n)); \
            now = later; \
        } \
        LOAD(later); \
    } else { \
        pos += (n); \
        (out) = now >> (32 - (n)); \
        now <<= (n); \
    } \
}
#define SKIP(n) do { \
    pos += (n); \
    if (pos >= 32) { \
        pos -= 32; \
        now = later << pos; \
        LOAD(later); \
    } else { \
        now <<= (n); \
    } \
} while (0)
#define TAKE_FLAG(out) do { \
    (out) = (Sint32)now < 0; \
    if (pos == 31) { \
        pos = 0; \
        now = later; \
        LOAD(later); \
    } else { \
        pos++; \
        now <<= 1; \
    } \
} while (0)
#define PEEK(n, out) do { \
    (out) = now >> (32 - (n)); \
    if (pos > 32 - (n)) { \
        (out) |= later >> (64 - (n) - pos); \
    } \
} while (0)

/* The codes of macroblock address increments 1 to 33 start at index 1. */
static Sint16 increments[] = {
    CODE(0x00, 0), CODE(0x01, 1), CODE(0x03, 3), CODE(0x02, 3), CODE(0x03, 4), CODE(0x02, 4),
    CODE(0x03, 5), CODE(0x02, 5), CODE(0x07, 7), CODE(0x06, 7), CODE(0x0b, 8), CODE(0x0a, 8),
    CODE(0x09, 8), CODE(0x08, 8), CODE(0x07, 8), CODE(0x06, 8), CODE(0x17, 10), CODE(0x16, 10),
    CODE(0x15, 10), CODE(0x14, 10), CODE(0x13, 10), CODE(0x12, 10), CODE(0x23, 11), CODE(0x22, 11),
    CODE(0x21, 11), CODE(0x20, 11), CODE(0x1f, 11), CODE(0x1e, 11), CODE(0x1d, 11), CODE(0x1c, 11),
    CODE(0x1b, 11), CODE(0x1a, 11), CODE(0x19, 11), CODE(0x18, 11), CODE(0x0f, 11), CODE(0x08, 11),
};

Bool MPV_IsEmptyBpic(const Uint8 *data, Sint32 size, Sint32 macroblocks)
{
    register const Uint8 *p;
    register Sint32 pos;
    register Uint32 now;
    register Uint32 later;
    register Uint32 code;
    Sint16 entry;
    Sint32 bits;
    Sint32 end;
    Sint32 used;

    p = (const Uint8 *)((Uint32)data & ~3UL);
    pos = (Sint32)data - (Sint32)p;
    pos *= 8;
    LOAD(now);
    now <<= pos;
    LOAD(later);
    if (pos != 0) {
        now |= later >> (32 - pos);
        code = now;
        now = later << pos;
    } else {
        code = now;
        now = later;
    }
    LOAD(later);
    if (code != FIRST_SLICE_CODE) {
        return FALSE;
    }
    TAKE(QUANTIZER_BITS, code);
    TAKE_FLAG(code);  /* Extra slice information. */
    if (code != 0) {
        return FALSE;
    } else {
    }
    TAKE_FLAG(code);  /* Address increment 1. */
    if (code == 0) {
        return FALSE;
    }
    PEEK(6, code);
    switch (code) {
    case BACKWARD_ZERO:
    case BACKWARD_ZERO + 1:
        pos += BACKWARD_BITS;
        if (pos >= 32) {
            now = later;
            pos -= 32;
            later = (Sint8)*p;
            p++;
            later <<= 8;
            later |= *p;
            p++;
            later <<= 8;
            later |= *p;
            p++;
            now <<= pos;
            later <<= 8;
            later |= *p++;
        } else {
            now <<= BACKWARD_BITS;
        }
        break;
    case FORWARD_ZERO:
        SKIP(FORWARD_BITS);
        break;
    default:
        return FALSE;
    }
    macroblocks--;
    do {
        PEEK(ESCAPE_BITS, code);
        if (code == ESCAPE_CODE) {
            SKIP(ESCAPE_BITS);
        } else {
            break;
        }
    } while ((macroblocks -= ESCAPE_COUNT) > ESCAPE_COUNT);
    goto check;
check:
    if (macroblocks <= 0 || macroblocks > ESCAPE_COUNT) {
        return FALSE;
    }
    entry = increments[macroblocks];
    bits = entry & 0xff;
    TAKE(bits, code);
    if (code != (Uint32)entry >> 8) {
        return FALSE;
    }
    PEEK(6, code);
    switch (code) {
    case BACKWARD_ZERO:
    case BACKWARD_ZERO + 1:
        SKIP(BACKWARD_BITS);
        break;
    case FORWARD_ZERO:
        pos += FORWARD_BITS;
        if (pos >= 32) {
            pos -= 32;
            now = later << pos;
            later = (Sint8)p[0];
            later = (later << 8) | p[1];
            later = (later << 8) | p[2];
            later = (later << 8) | p[3];
            p += 4;
        } else {
            now <<= FORWARD_BITS;
        }
        break;
    default:
        return FALSE;
    }
    end = (pos + 7) >> 3;
    p -= 8;  /* Two words are read ahead. */
    end += (Sint32)p;
    used = end - (Sint32)data;
    return used > size ? FALSE : TRUE;
}
