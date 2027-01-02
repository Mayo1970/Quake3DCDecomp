/* Kamui2 (0xcb474): fills a DMA handle for a kind 8 transfer into the 0x11000000 area. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD id;
    KMDWORD kind;
    KMDWORD mode;
    KMDWORD size;
    KMDWORD src;
    KMDWORD dst;
    KMDWORD pad24;
    unsigned short flags;
    unsigned short pad30;
    KMDWORD type;
    KMDWORD pad36;
    KMDWORD busy;
    KMDWORD pad44;
    KMDWORD next;
} KmyDMAHandle;

int kmySetTextureDMA(void *h, KMDWORD dst, KMDWORD src, KMDWORD size)
{
    KmyDMAHandle *d;
    register KMDWORD z;

    d = (KmyDMAHandle *)h;
    d->src = src;
    d->dst = dst | 0x11000000;
    z = 0;
    d->size = size;
    d->mode = z;
    d->kind = 8;
    d->flags = 0x8000;
    d->pad30 = z;
    return z;
}
