/* Kamui2 (0xa8764, 156 bytes, speed): allocates a texture's VRAM area (small VQ for type 3) and runs callback 3 on status 3.
   The dead blocks set SHC's register choice. */
typedef struct {
    unsigned long type;
    unsigned long depth;
    unsigned long format;
    unsigned long width;
    unsigned long height;
    unsigned long size;
    unsigned long flags;
    unsigned long addr;
} KmTexture;

extern unsigned long kmyTextureAllocFlag;

int kmtex_CheckTextureFormat(KmTexture *p, unsigned long w, unsigned long h, unsigned long type);
void *kmtex_ConfirmSmallVQ(KmTexture *p);
int kmyAllocateSmallVQArea(int flag, void *a, unsigned long *addr);
int kmyAllocateArea(int flag, unsigned long a, unsigned long *addr);
int kmyRequestCallback(int n);

int kmCreateTextureSurface(KmTexture *p, unsigned long w, unsigned long h, unsigned long type)
{
    int r;

    if (0) { return kmtex_CheckTextureFormat(p, w, h, type); }
    r = kmtex_CheckTextureFormat(p, w, h, type);
    if (0) { kmyRequestCallback(3); }
    if (r == 0) {
        if ((p->type & 0xffff) == 3) {
            if (kmyTextureAllocFlag) { r = kmyAllocateSmallVQArea(1, kmtex_ConfirmSmallVQ(p),
                &p->addr); } else { r = kmyAllocateSmallVQArea(0, kmtex_ConfirmSmallVQ(p), &p->addr); }
        } else {
            if (kmyTextureAllocFlag) { r = kmyAllocateArea(1, p->size, &p->addr); } else { r = kmyAllocateArea(0,
                p->size, &p->addr); }
        }
        if (r == 3) {
            kmyRequestCallback(3);
        }
    }
    return r;
}
