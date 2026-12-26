/* CRI MPV: search for MPEG video start codes. */
#define NULL 0
#define CODE_BYTES 4

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;

enum { SLICE = 1, FIRST_SLICE = 2, PICTURE = 4, GROUP = 8, EXTENSION = 16, USER_DATA = 32, SEQUENCE = 64, END = 128 };

Sint32 MPV_CheckDelim(const Uint8 *data)
{
    const Uint8 *p = data;
    Sint32 code;
    Sint32 kind;

    code = *p++;
    code <<= 8;
    code |= *p++;
    code <<= 8;
    code |= *p++;
    code = (Uint32)code << 8;
    code |= *p;
    if (code == 0x100) {
        kind = PICTURE;
    } else if (code == 0x101) {
        kind = SLICE | FIRST_SLICE;
    } else if (code > 0x101 && code <= 0x1af) {
        kind = SLICE;
    } else if (code == 0x1b2) {
        kind = USER_DATA;
    } else if (code == 0x1b3) {
        kind = SEQUENCE;
    } else if (code == 0x1b5) {
        kind = EXTENSION;
    } else if (code == 0x1b7) {
        kind = END;
    } else if (code == 0x1b8) {
        kind = GROUP;
    } else {
        kind = 0;
    }
    return kind;
}

/* Searches the size bytes before p, backwards, for the bytes x 1 0 0. */
Uint8 *MPV_BsearchDelim(Uint8 *p, Sint32 size, Sint32 mask)
{
    Uint8 *begin;
    register int matched;
    Sint8 byte;

    matched = 0;
    begin = p - size;
    while (begin < p) {
        p--;
        byte = *p;
        switch (matched) {
        case 0:
            matched = 1;
            break;
        case 1:
            if (byte == 1) {
                matched = 2;
            }
            break;
        case 2:
            if (byte == 0) {
                matched = 3;
            } else if (byte != 1) {
                matched = 1;
            }
            break;
        case 3:
            if (byte == 0) {
                if (MPV_CheckDelim(p) & mask) {
                    return p;
                }
                matched = 0;
            } else if (byte != 1) {
                matched = 1;
            } else {
                matched = 2;
            }
            break;
        }
    }
    return NULL;
}

Uint8 *MPV_SearchDelim(Uint8 *p, Sint32 size, Sint32 mask)
{
    Uint8 *end;
    Uint8 *start;
    register int matched;
    register Sint8 byte;

    matched = 0;
    end = p + size;
    while (p < end) {
        byte = *p++;
        switch (matched) {
        case 0:
            if (byte == 0) {
                matched = 1;
            }
            break;
        case 1:
            if (byte == 0) {
                matched = 2;
            } else {
                matched = 0;
            }
            break;
        case 2:
            if (byte == 1) {
                matched = 3;
            } else if (byte != 0) {
                matched = 0;
            }
            break;
        case 3:
            start = p - CODE_BYTES;
            if (MPV_CheckDelim(start) & mask) {
                return start;
            }
            matched = 0;
            break;
        }
    }
    return NULL;
}

/* Copies up to and including the start code, and gives the source address after it. */
Uint8 *MPV_CopyStm(Uint8 *dst, Uint8 *src, Sint32 size, Sint32 mask)
{
    Uint8 *end;
    register int matched;
    register Sint8 byte;

    matched = 0;
    end = src + size;
    while (src < end) {
        byte = *src++;
        *dst++ = byte;
        switch (matched) {
        case 0:
            if (byte == 0) {
                matched = 1;
            }
            break;
        case 1:
            if (byte == 0) {
                matched = 2;
            } else {
                matched = 0;
            }
            break;
        case 2:
            if (byte == 1) {
                matched = 3;
            } else if (byte != 0) {
                matched = 0;
            }
            break;
        case 3:
            if (MPV_CheckDelim(src - CODE_BYTES) & mask) {
                return src;
            }
            matched = 0;
            break;
        }
    }
    return src;
}
