/* Kamui2 (0xa8860): copies a surface back from video memory; 0xa88fe copies the two parts of a type-3 surface. */
typedef struct {
    unsigned long type;
    unsigned long depth;
    unsigned long format;
    unsigned long width;
    unsigned long height;
    unsigned long size;
    unsigned long flags;
    unsigned long addr;
} KmSurface;

extern const unsigned long kmtex_CodebookSize[7];
extern const unsigned long kmtex_CodebookSizeMM[7];
extern const unsigned long kmtex_MapSize2[11];
extern const unsigned long kmtex_VQsize[11];
extern const unsigned long kmtex_VQMMsize[11];

int kmtex_GetTextureLevel(int a, int b);
int kmyCopyFromFrameBuffer(char *dst, unsigned long src, unsigned long n);
int kmyCopyFromTexture(char *dst, unsigned long src, unsigned long n);
int kmyCopySmallVQFromTexture(char *dst, unsigned long src, unsigned long width, unsigned long flags);

int kmGetTexture(char *dst, KmSurface *s)
{
    int k;
    const unsigned long *t;

    if ((s->type & 3) == 1) {
        kmyCopyFromFrameBuffer(dst, s->addr, s->size);
    } else if ((unsigned short)s->type == 3) {
        kmyCopySmallVQFromTexture(dst, s->addr, s->width, s->flags);
    } else if ((s->flags & 0x4000000) == 0 && (s->flags & 0x80000000) != 0
               && (s->flags & 0x40000000) == 0 && (s->flags & 0x8000) == 0) {
        k = kmtex_GetTextureLevel(s->width, s->width);
        t = &kmtex_MapSize2[k];
        if (s->flags & 0x100) {
            kmyCopyFromTexture(dst, s->addr, *t + 4);
        } else {
            kmyCopyFromTexture(dst, s->addr + 4, *t + 4);
        }
    } else {
        kmyCopyFromTexture(dst, s->addr, s->size);
    }
    return 0;
}

int kmyCopySmallVQFromTexture(register char *dst, register unsigned long src, unsigned long width, unsigned long flags)
{
    int k;
    register unsigned long n1;
    unsigned long n2;

    k = kmtex_GetTextureLevel(width, width);
    if (flags & 0x80000000) {
        n1 = kmtex_CodebookSizeMM[k];
        n2 = kmtex_VQMMsize[k] + 10;
    } else {
        n1 = kmtex_CodebookSize[k];
        n2 = kmtex_VQsize[k];
    }
    kmyCopyFromTexture(dst, src, n1);
    dst += n1;
    src += 0x800;
    return kmyCopyFromTexture(dst, src, n2);
}
