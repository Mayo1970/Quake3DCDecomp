/* CRI utility: longword copy, 16 longwords per block after the odd ones. */
typedef long Sint32;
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

void _builtin_prefetch(void *p);

void UTY_MemcpyDword(Sint32 *dst, const Sint32 *src, Uint32 count)
{
    Uint32 left;
    Uint32 blocks;
    register Sint32 a, b, c, d;

    left = (count & 15) + 1;
    while (--left) {
        *dst++ = *src++;
    }
    blocks = (count >> 4) + 1;
    while (--blocks) {
        COPY4(0);
        COPY4(4);
        _builtin_prefetch((void *)(src + 8));
        COPY4(8);
        COPY4(12);
        dst += 16;
    }
}
