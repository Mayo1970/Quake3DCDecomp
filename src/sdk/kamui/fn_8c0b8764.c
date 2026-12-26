/* Kamui2 (0xa8764, 156 bytes, speed): allocates a texture's VRAM area (small VQ for type 3) and runs callback 3 on status 3.
   The dead blocks set SHC's register choice. */
typedef struct {
    unsigned long type;
    unsigned long a4;
    unsigned long a8;
    unsigned long a12;
    unsigned long a16;
    unsigned long a20;
    unsigned long a24;
    unsigned long addr;
} KmTexture;

extern unsigned long g_8c527fa4;

int fn_8c0cdb64(KmTexture *p, unsigned long w, unsigned long h, unsigned long type);
void *fn_8c0cded8(KmTexture *p);
int kmyAllocateSmallVQArea(int flag, void *a, unsigned long *addr);
int kmyAllocateArea(int flag, unsigned long a, unsigned long *addr);
int fn_8c0ca1c4(int n);

int fn_8c0b8764(KmTexture *p, unsigned long w, unsigned long h, unsigned long type)
{
    int r;

    if (0) { return fn_8c0cdb64(p, w, h, type); }
    r = fn_8c0cdb64(p, w, h, type);
    if (0) { fn_8c0ca1c4(3); }
    if (r == 0) {
        if ((p->type & 0xffff) == 3) {
            if (g_8c527fa4) { r = kmyAllocateSmallVQArea(1, fn_8c0cded8(p), &p->addr); } else { r = kmyAllocateSmallVQArea(0, fn_8c0cded8(p), &p->addr); }
        } else {
            if (g_8c527fa4) { r = kmyAllocateArea(1, p->a20, &p->addr); } else { r = kmyAllocateArea(0, p->a20, &p->addr); }
        }
        if (r == 3) {
            fn_8c0ca1c4(3);
        }
    }
    return r;
}
