/* Kamui2 kmySetYUVDMA (INTRO.BIN 0x11c64): fills a DMA handle for a transfer to the YUV converter. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD id;
    KMDWORD kind;
    KMDWORD mode;
    KMDWORD size;
    void *source;
    KMDWORD target;
    KMDWORD pad24;
    unsigned short flags;
    unsigned short pad30;
    KMDWORD pad32[4];
    KMDWORD yuv_base;
    KMDWORD yuv_control;
} KmyDMAHandle;

int kmySetYUVDMA(void *h, KMDWORD base, void *source, KMDWORD size, KMDWORD mode, KMDWORD columns, KMDWORD rows)
{
    KmyDMAHandle *d;

    d = (KmyDMAHandle *)h;
    d->yuv_control = (((rows - 1) & 63) << 8) | ((columns - 1) & 63) | mode;
    d->yuv_base = base;
    d->source = source;
    d->target = 0x10800000;
    d->size = size;
    d->mode = 3;
    d->kind = 9;
    d->flags = 0x8100;
    /* Reusing h for the zero moves d out of r4, as on the disc (compare fn_8c0db448.c). */
    h = 0;
    d->pad30 = (unsigned short)(KMDWORD)h;
    return (int)(KMDWORD)h;
}
