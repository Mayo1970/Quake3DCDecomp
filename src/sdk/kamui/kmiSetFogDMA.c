/* Kamui2 (0xcb370, 52 bytes, speed): fills a DMA handle for a register-area transfer (kind 1, mode 7). */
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

int kmiSetFogDMA(void *h, KMDWORD reg, KMDWORD src, KMDWORD size)
{
    KmyDMAHandle *d;
    register KMDWORD z;

    d = (KmyDMAHandle *)h;
    z = 0;
    d->next = z;
    d->src = src;
    d->dst = (reg & 0x1e0) + 0x5f8200;
    d->size = size;
    d->mode = 7;
    d->kind = 1;
    d->flags = 0x4000;
    d->pad30 = z;
    return z;
}
