/* CRI MPS: kind of the MPEG system start code at data. */
typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;

enum { NONE = 0, PACK = 0x10000, SYSTEM = 0x20000, PACKET = 0x40000, END = 0x80000 };

Sint32 MPSDEL_CheckDelim(const Uint8 *data)
{
    const Uint8 *p = data;
    Uint32 code;
    Sint32 kind;

    code = *p++;
    code <<= 8;
    code |= *p++;
    code <<= 8;
    code |= *p++;
    code <<= 8;
    code |= *p;
    switch (code) {
    case 0x1ba:
        kind = PACK;
        break;
    case 0x1bb:
        kind = SYSTEM;
        break;
    case 0x1b9:
        kind = END;
        break;
    case 0x1bd:  /* Private stream 1. */
    case 0x1bf:  /* Private stream 2. */
    case 0x1be:  /* Padding stream. */
        kind = PACKET;
        break;
    default:
        /* Audio streams 0xc0 to 0xdf, video streams 0xe0 to 0xef. */
        if ((Sint32)code >= 0x1c0 && (Sint32)code <= 0x1ef) {
            kind = PACKET;
        } else {
            kind = NONE;
        }
        break;
    }
    return kind;
}
