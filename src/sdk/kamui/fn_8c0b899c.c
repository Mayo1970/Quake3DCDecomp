/* Kamui2 (0xa899c): copies a texture to video memory; 0xa8a2e copies the two parts of a type-3 surface.
   int arguments for fn_8c0cde4a and register on dst, src and n1 are needed to match. */
typedef struct {
    unsigned long type;
    unsigned long x04;
    unsigned long x08;
    unsigned long width;
    unsigned long x10;
    unsigned long size;
    unsigned long flags;
    unsigned long addr;
} KmSurface;

extern const unsigned long kmtex_CodebookSize[7];
extern const unsigned long kmtex_CodebookSizeMM[7];
extern const unsigned long kmtex_MapSize2[11];
extern const unsigned long kmtex_VQsize[11];
extern const unsigned long kmtex_VQMMsize[11];

int fn_8c0cde4a(int a, int b);
int kmyCopyToTexture(unsigned long dst, char *src, unsigned long n, int mode);
int fn_8c0b8a2e(unsigned long dst, char *src, unsigned long width, unsigned long flags);

int fn_8c0b899c(KmSurface *s, char *src)
{
    int k;
    const unsigned long *t;

    if ((unsigned short)s->type == 3) {
        fn_8c0b8a2e(s->addr, src, s->width, s->flags);
    } else if ((s->flags & 0x4000000) == 0 && (s->flags & 0x80000000) != 0
               && (s->flags & 0x40000000) == 0 && (s->flags & 0x8000) == 0) {
        k = fn_8c0cde4a(s->width, s->width);
        t = &kmtex_MapSize2[k];
        if (s->flags & 0x100) {
            kmyCopyToTexture(s->addr, src, *t + 4, 0);
        } else {
            kmyCopyToTexture(s->addr + 4, src, *t + 4, 0);
        }
    } else {
        kmyCopyToTexture(s->addr, src, s->size, 0);
    }
    return 0;
}

int fn_8c0b8a2e(register unsigned long dst, register char *src, unsigned long width, unsigned long flags)
{
    int k;
    register unsigned long n1;
    unsigned long n2;

    k = fn_8c0cde4a(width, width);
    if (flags & 0x80000000) {
        n1 = kmtex_CodebookSizeMM[k];
        n2 = kmtex_VQMMsize[k] + 10;
    } else {
        n1 = kmtex_CodebookSize[k];
        n2 = kmtex_VQsize[k];
    }
    kmyCopyToTexture(dst, src, n1, 0);
    dst += 0x800;
    src += n1;
    return kmyCopyToTexture(dst, src, n2, 0);
}
