/* Kamui2 (0xcb448): fills a DMA handle for a kind 9 transfer. */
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

int kmySetTADMA(void *h, KMDWORD next, KMDWORD src, KMDWORD size, KMDWORD mode, unsigned short flags)
{
    KmyDMAHandle *d;

    d = (KmyDMAHandle *)h;
    d->next = next;
    d->src = src;
    d->dst = 0x10000000;
    d->size = size;
    d->mode = mode;
    d->kind = 9;
    d->flags = flags | 0x8000;
    /* Reusing h for the zero moves d out of r4, as on the disc. */
    h = 0;
    d->pad30 = (unsigned short)(KMDWORD)h;
    return (int)(KMDWORD)h;
}
