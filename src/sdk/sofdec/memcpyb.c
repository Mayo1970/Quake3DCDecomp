/* CRI utility: byte copy, 32 bytes per block after the odd bytes. */
typedef signed char Sint8;
typedef unsigned long Uint32;

#define COPY4(at) \
    a = *src++; \
    b = *src++; \
    c = *src++; \
    d = *src++; \
    dst[(at)] = a; \
    dst[(at) + 1] = b; \
    dst[(at) + 2] = c; \
    dst[(at) + 3] = d

void UTY_MemcpyByte(Sint8 *dst, const Sint8 *src, Uint32 size)
{
    Uint32 left;
    Uint32 blocks;
    register Sint8 a, b, c, d;

    left = (size & 31) + 1;
    while (--left) {
        *dst++ = *src++;
    }
    blocks = (size >> 5) + 1;
    while (--blocks) {
        COPY4(0);
        COPY4(4);
        COPY4(8);
        COPY4(12);
        dst += 16;
        COPY4(0);
        COPY4(4);
        COPY4(8);
        COPY4(12);
        dst += 16;
    }
}
