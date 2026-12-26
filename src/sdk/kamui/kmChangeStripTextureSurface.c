/* Kamui2 kmChangeStripTextureSurface (0xa7b60): writes the surface's flags, format and address into pass idx's
   TSP word and the texture control word after it. */
typedef struct {
    unsigned long w[6];
} KmHead;

typedef struct {
    unsigned long a0;
    unsigned long a4;
    unsigned long fmt;
    unsigned long a12;
    unsigned long a16;
    unsigned long a20;
    unsigned long flags;
    unsigned long addr;
} KmSurface;

int kmChangeStripTextureSurface(KmHead *h, int idx, KmSurface *s)
{
    if ((h->w[1] & 0x179f8) == 0 || ((h->w[1] & 0x101f8) != 0 && idx == 1)) {
        return 10;
    }
    h->w[idx * 2 + 2] = (h->w[idx * 2 + 2] & ~63) | (s->flags & 63);
    h->w[idx * 2 + 3] = ((s->flags | s->fmt) & 0xffe00000) | ((s->addr >> 3) & 0x1fffff);
    return 0;
}
